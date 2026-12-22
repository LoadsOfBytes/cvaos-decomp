/*
 * Ghost Dancer: create, graphics, update, unused state, movement, death, hits and bestiary preview.
 */
#include "graphics.h"
#include "structs/ewram.h"
#include "core.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "skeleton.h"
#include "data/graphics.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "bg_and_collision.h"

u8 GhostDancer_LoadGraphics(struct EwramData_EntityData *);
void GhostDancer_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void GhostDancer_OnHit(struct EwramData_EntityData *entity, s32 hit, u16 *info);
void GhostDancer_UpdateBestiaryPreview(struct EwramData_EntityData *);
void GhostDancer_UpdateMovement(struct EwramData_EntityData *);
void GhostDancer_UpdateDeath(struct EwramData_EntityData *);

/* States of GhostDancer (entity->state), named after the update function the dispatcher calls. */
enum {
    GHOST_DANCER_STATE_START = 1,
    GHOST_DANCER_STATE_MOVEMENT = 2,
    GHOST_DANCER_STATE_DEATH = 3,
    GHOST_DANCER_STATE_PREVIEW = 5,
};

void EnemyGhostDancerCreate(struct EwramData_EntityData *input)
{
    register struct EwramData_EntityData *entity asm("r4") = input; /* FAKEMATCH: pinned register (without it r4 and r5 swap in the whole function) */
    if (GhostDancer_LoadGraphics(entity))
    {
        entity->spriteLayer = 3;
        Enemy_ResetFromTemplate(entity);
        entity->state = GHOST_DANCER_STATE_START;
        entity->stage = 0;
        entity->subState = 0;
        /* The byte temporary also provides the zero written below when this
         * test is false. */
        if (gEwramData->gameState.bestiaryPreview)
            entity->state = GHOST_DANCER_STATE_PREVIEW;
        else
        {
            entity->ext.ghostDancer.phase = 0;
            entity->ext.ghostDancer.cycles = 0;
            entity->ext.ghostDancer.side = 1;
            entity->objMode = 1;
            entity->ext.ghostDancer.mode = 0;
            entity->ext.ghostDancer.timer = 0;
            Entity_EnableBoxes(entity, GhostDancer_DamagePlayerOnContact, GhostDancer_OnHit);
        }
    }
}

/**
 * @brief Find or load graphics and the selected palette variant, attach
 * the sprite and start animation 0. Delete and return 0 on failure;
 * return 1 on success.
 */
u8 GhostDancer_LoadGraphics(struct EwramData_EntityData *entity)
{
    u8 *palette = sGhostDancerPalette;
    u8 *animation = sGhostDancerSpriteSheet;
    u8 *graphics = sGhostDancerGfx;
    s32 slot = ObjGfx_Find(graphics);
    if (slot < 0)
    {
        slot = ObjGfx_LoadResource(graphics, 0);
        if (slot < 0)
        {
            EntityDelete(entity);
            return 0;
        }
    }
    entity->basePalette = ObjPalette_FindOrLoadVariant(palette, (u8)entity->spawnParam0);
    if (entity->basePalette == 255)
    {
        EntityDelete(entity);
        return 0;
    }
    if (!Sprite_Attach(entity, animation, slot, entity->basePalette))
    {
        EntityDelete(entity);
        return 0;
    }
    if (!Anim_StartIndexed(entity, 0, 0, 1))
    {
        EntityDelete(entity);
        return 0;
    }
    Anim_Update(entity);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
    EntityDelete(entity);
    return 0;
}

/* Visibility flashes alternate around movement, damage and death processing. */
void EnemyGhostDancerUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state == GHOST_DANCER_STATE_PREVIEW)
    {
        GhostDancer_UpdateBestiaryPreview(entity);
        return;
    }
    entity->hidden = EntityIsOutsideScreen(entity, 4);
    if (entity->state != GHOST_DANCER_STATE_DEATH)
    {
        s32 mode = entity->ext.ghostDancer.mode;
        switch (mode)
        {
        case 0:
            entity->objMode = 0;
            break;
        case 1:
            if (mode &= entity->ext.ghostDancer.timer)
                entity->objMode = 0;
            else
                entity->objMode = 1;
            if ((s8)entity->ext.ghostDancer.timer++ > 32)
            {
                entity->ext.ghostDancer.mode++;
                entity->ext.ghostDancer.timer = 0;
            }
            break;
        case 2:
            entity->objMode = 1;
            break;
        case 3:
            if (entity->ext.ghostDancer.timer & 1)
                entity->objMode = 1;
            else
                entity->objMode = 0;
            if ((s8)entity->ext.ghostDancer.timer++ > 32)
            {
                entity->ext.ghostDancer.mode = 0;
                entity->ext.ghostDancer.timer = 0;
            }
            break;
        }
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != GHOST_DANCER_STATE_DEATH)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case GHOST_DANCER_STATE_START:
    case GHOST_DANCER_STATE_MOVEMENT:
        GhostDancer_UpdateMovement(entity);
        break;
    case GHOST_DANCER_STATE_DEATH:
        GhostDancer_UpdateDeath(entity);
        break;
    }
    Entity_AnimateWithBoxes(entity);
    if (entity->state != GHOST_DANCER_STATE_DEATH)
        Hit_CheckWithPlayer(&result, entity);
}

/* Alternate movement helper reacts to the player's distance and random pauses. */
static inline s32 HorizontalDistance(struct EwramData_EntityData *entity)
{
    s32 value = Entity_GetTargetDistanceX(entity);
    if (value < 0)
        value = -value;
    return value;
}
/* Steps of GhostDancer_UpdateUnusedState. */
enum {
    GHOST_DANCER_UNUSED_START = 0,
    GHOST_DANCER_UNUSED_MOVE = 1,
    GHOST_DANCER_UNUSED_TURN = 2,
};

/**
 * @brief Unreferenced movement state between the Ghost Dancer functions:
 * reverse the velocity, then react when the target is above within 160
 * px and horizontally close.
 */
void GhostDancer_UpdateUnusedState(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case GHOST_DANCER_UNUSED_START:
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->velX.whole = -entity->velX.whole;
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
        break;
    case GHOST_DANCER_UNUSED_MOVE:
    {
        u8 *animation;
        if (Entity_GetTargetDistanceY(entity) < 0 && Entity_GetTargetDistanceY(entity) > -160 && HorizontalDistance(entity) <= 127)
        {
            u32 frame = entity->animScriptIndex;
            animation = &entity->animScriptIndex;
            if (frame != 1)
                Anim_StartIndexed(entity, 1, 0, 1);
        }
        else
        {
            u32 frame = entity->animScriptIndex;
            animation = &entity->animScriptIndex;
            if (frame != 0)
                Anim_StartIndexed(entity, 0, 0, 1);
        }
        if (Entity_GetTargetDistanceY(entity) < 0 && Entity_GetTargetDistanceY(entity) > -160 && HorizontalDistance(entity) <= 95)
        {
            entity->state = GHOST_DANCER_STATE_MOVEMENT;
            entity->subState = 0;
            break;
        }
        if (!(RandomNumberGenerator() & 127) && *animation == 0)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState++;
        }
        break;
    }
    case GHOST_DANCER_UNUSED_TURN:
        if (entity->animScriptIndex == 1 && entity->animStep == 0 && entity->animTimer == 0)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState--;
        }
        break;
    }
}

/**
 * @brief Alive states (1/2): move with horizontal and vertical sine phases,
 * swap animations at horizontal turning points and advance visibility
 * modes at half-period boundaries.
 */
void GhostDancer_UpdateMovement(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    s32 phase;
    s32 period;
    switch (state)
    {
    case STEP_START:
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->velX.whole = state;
        entity->velY.whole = state;
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->flipX = 0;
        else
            entity->flipX = 1;
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->ext.ghostDancer.phase = 0;
        entity->ext.ghostDancer.cycles = 0;
        entity->timer = 0;
        entity->subState++;
        break;
    case STEP_RUN:
        entity->velX.whole = (u32)Cos(entity->ext.ghostDancer.phase) << 1;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole + Sin(entity->ext.ghostDancer.phase * 4);
        entity->ext.ghostDancer.phase += 128;
        if (!entity->ext.ghostDancer.phase)
            entity->ext.ghostDancer.cycles++;
        if (!entity->velX.whole)
            Anim_StartIndexed(entity, (u16)(1 - entity->animScriptIndex), 0, 1);

        phase = entity->ext.ghostDancer.phase;
        period = 0x8000;
        if (phase % period == 0)
        {
            u32 mode = (u8)entity->ext.ghostDancer.mode;
            if (!(state &= mode))
            {
                entity->ext.ghostDancer.side = 1 - entity->ext.ghostDancer.side;
                entity->ext.ghostDancer.mode = mode + 1;
                entity->ext.ghostDancer.timer = 0;
            }
        }
        break;
    }
}

/**
 * @brief Death state (3): play animation 2 with the restored palette and
 * request deletion when the animation is done.
 */
void GhostDancer_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case STEP_START:
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->palette = entity->basePalette;
        entity->objMode = 1;
        entity->state = GHOST_DANCER_STATE_DEATH;
        entity->subState++;
        entity->objMode = 1;
    case STEP_RUN:
        if (entity->animDone)
            entity->deleteRequested = 1;
        break;
    }
}

/**
 * @brief Resolve and display damage with hit flash; on defeat drop rewards,
 * restore the palette, play the death sound and start death state GHOST_DANCER_STATE_DEATH.
 */
void GhostDancer_OnHit(struct EwramData_EntityData *entity, s32 hit, u16 *info)
{
    s32 damage = Hit_ResolveDamage(entity, (struct EwramData_EntityData *)hit, info, Player_CalculateAttackPower(info[2]));
    u16 hp;
    entity->hitFlashTimer = 8;

    hp = entity->hp;
    damage = (u32)damage << 16;
    damage >>= 16;
    entity->hp = hp - damage;

    Entity_ShowDamage(entity, damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = GHOST_DANCER_STATE_DEATH;
        entity->subState = 0;
        PlaySong(0x6D);
        GhostDancer_UpdateDeath(entity);
    }
}

/**
 * @brief Bestiary state (5): start animation 0 once, then update it. Same as
 * Imp_UpdateBestiaryPreview.
 */
void GhostDancer_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case STEP_START:
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
    case STEP_RUN:
        Anim_Update(entity);
        break;
    }
}

/**
 * @brief Apply stored contact damage with zero effect type and flags at
 * the entity position.
 */
void GhostDancer_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
