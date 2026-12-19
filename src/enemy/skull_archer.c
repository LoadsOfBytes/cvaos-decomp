/*
 * Skull Archer: arrows, idle / shoot / patrol states, death pieces, create, hits and update.
 */
#include "skull_archer.h"
#include "structs/ewram.h"
#include "graphics.h"
#include "core.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "waiter_skeleton.h"
#include "data/graphics.h"
#include "player_core.h"
#include "hitbox.h"
#include "data/enemy_data.h"
#include "entity_hit.h"
#include "constants/songs.h"

void SkullArcher_UpdatePatrol(struct EwramData_EntityData *entity);
void SkullArcher_UpdateShoot(struct EwramData_EntityData *entity);
void SkullArcher_OnHit(struct EwramData_EntityData *, struct EwramData_EntityData *, u16 *);

/* Enemy helpers decompiled from assembly. */

/* States of SkullArcher (entity->state), named after the update function the dispatcher calls. */
enum {
    SKULL_ARCHER_STATE_IDLE = 0,
    SKULL_ARCHER_STATE_SHOOT = 1,
    SKULL_ARCHER_STATE_PATROL = 2,
    SKULL_ARCHER_STATE_SPAWN_DEATH_PIECES = 3,
    SKULL_ARCHER_STATE_ANIM_ONLY = 4,
};

/* States of SkullArcherArrow (entity->state). */
enum {
    SKULL_ARCHER_ARROW_STATE_FLY = 0,
    SKULL_ARCHER_ARROW_STATE_STUCK = 1,
    SKULL_ARCHER_ARROW_STATE_BREAK = 2,
};

/* entity->subState of SkullArcher_UpdateShoot */
enum {
    SKULL_ARCHER_SHOOT_DRAW = 0,
    SKULL_ARCHER_SHOOT_COOLDOWN = 1,
};

/* entity->subState of SkullArcher_UpdatePatrol */
enum {
    SKULL_ARCHER_PATROL_WALK = 0,
    SKULL_ARCHER_PATROL_RETREAT = 1,
};

/* Record the parent and initial relative position for the child effect. */
void SkullArcherArrow_DamagePlayerOnContact(struct EwramData_EntityData *entity, struct EwramData_EntityData *parent)
{
    struct PlayerContactDamage effect;
    effect.attributes = 0;
    effect.unused = 0;
    effect.attack = entity->attack;
    effect.reaction = 1;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
    entity->hit.flags |= HIT_NO_ATTACK;
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->ext.skullArcherArrow.owner = parent;
    entity->accelX.whole = entity->posX.whole - parent->posX.whole;
    entity->accelY.whole = entity->posY.whole - parent->posY.whole;
    entity->state = SKULL_ARCHER_ARROW_STATE_STUCK;
    entity->timer = 0x1E;
}

/* Projectile: move or follow its parent, then expire or break on impact. */
void SkullArcherArrow_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.skullArcherArrow.owner;
    struct HitResult result;
    if (entity->state != SKULL_ARCHER_ARROW_STATE_BREAK && (s16)entity->hp <= 0)
        entity->state = SKULL_ARCHER_ARROW_STATE_BREAK;
    if (gEwramData->gameState.timeStopTimer != 0 && entity->state != SKULL_ARCHER_ARROW_STATE_BREAK)
        {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4))
    {
        EntityDelete(entity);
        return;
    }
    switch (entity->state)
    {
        case SKULL_ARCHER_ARROW_STATE_FLY:
            Entity_SetVelocityXFromFacing(entity, 0x30000);
            EntityMoveX(entity);
            Hit_CheckWithPlayer(&result, entity);
            break;
        case SKULL_ARCHER_ARROW_STATE_STUCK:
            entity->posX.whole = parent->posX.whole + entity->accelX.whole;
            entity->posY.whole = parent->posY.whole + entity->accelY.whole;
            if (entity->timer != 0)
            {
                if (--entity->timer == 10)
                    entity->drawSkip = 1;
            }
            else
                entity->deleteRequested = 1;
            break;
        case SKULL_ARCHER_ARROW_STATE_BREAK:
            Effect_SpawnRandom(entity->posX.whole + (entity->velX.whole << 3),
                         entity->posY.whole - 0x160000, 0x40000, 0x40000,
                         entity->spriteLayer - 1);
            EntityDelete(entity);
            break;
    }
}

void SkullArcher_UpdateIdle(struct EwramData_EntityData *entity)
{
    Entity_FaceTarget(entity);
    if (entity->subState == 0 && Target_IsNearEntity(entity, 240, 35))
    {
        s32 index = entity->ext.skullArcher.patternStep / 2;
        if (++entity->ext.skullArcher.patternStep > 4)
            entity->ext.skullArcher.patternStep = 0;
        entity->state = SKULL_ARCHER_STATE_SHOOT;
        entity->stage = 0;
        entity->subState = 0;
        entity->ext.skullArcher.pattern = (s32)sSkullArcherPatterns[index];
        Anim_StartIndexed(entity, index + 2, 0, 0);
    }
}

/* Emit an arrow when the next four-byte pattern entry matches the
 * animation frame; after the animation, wait before the next state. */
void SkullArcher_UpdateShoot(struct EwramData_EntityData *entity)
{
    s8 *pattern = (s8 *)entity->ext.skullArcher.pattern;
    switch (entity->subState)
    {
        case SKULL_ARCHER_SHOOT_DRAW:
            if (pattern[0] == entity->animStep && entity->animTimer == 0)
            {
                struct EwramData_EntityData *arrow = Entity_CreateObject(SkullArcherArrow_Update);
                if (arrow != NULL)
                {
                    s32 graphics;
                    PlaySong(SE_SWING);
                    graphics = ObjGfx_Find(sSkullArcherGfx);
                    Sprite_Attach(arrow, sSkullArcherSpriteSheet, graphics, entity->basePalette);
                    arrow->animFrame = 0x19;
                    arrow->flipX = entity->flipX;
                    arrow->drawFunc = Sprite_DrawEntity;
                    arrow->spriteLayer = entity->spriteLayer;
                    arrow->posX.part16.integer = entity->posX.part16.integer;
                    arrow->posY.part16.integer = pattern[1] + entity->posY.part16.integer;
                    arrow->scrollWithBg = 1;
                    arrow->attack = entity->attack;
                    arrow->hp = 1;
                    Hit_Enable(arrow, 10, SkullArcherArrow_DamagePlayerOnContact, SkullArcherArrow_OnHit);
                    HitBox_SetAttackRaw(arrow, HITBOX(-18, -24, 2, 2));
                    HitBox_SetBodyRaw(arrow, HITBOX(-18, -24, 2, 2));
                    arrow->hit.flags &= ~HIT_NO_DAMAGE;
                }
                pattern += 4;
                entity->ext.skullArcher.pattern = (s32)pattern;
            }
            if (entity->animFlags & ANIM_FLAG_FINISHED)
            {
                entity->subState = SKULL_ARCHER_SHOOT_COOLDOWN;
                entity->timer = 0x20;
            }
            break;
        case SKULL_ARCHER_SHOOT_COOLDOWN:
            if (entity->timer != 0)
                entity->timer--;
            else if (entity->spawnParam0 == 0)
            {
                entity->state = SKULL_ARCHER_STATE_IDLE;
                entity->stage = 0;
                entity->subState = 0;
                Anim_StartIndexed(entity, 0, 0, 1);
            }
            else
            {
                entity->state = SKULL_ARCHER_STATE_PATROL;
                entity->stage = 0;
                entity->subState = 0;
                Anim_StartIndexed(entity, 1, 0, 1);
            }
            break;
    }
}

/**
 * @brief AFA9C | Skull Archer patrol: substate 0 walks (Entity_Walk,
 * turning every 128 frames) until the target is in front (Entity_GetTargetDirection
 * 1 when facing right, -1 when facing left) and closer than 80 pixels;
 * substate 1 backs off until 100 pixels away and then shoots (SKULL_ARCHER_STATE_SHOOT,
 * one of the patterns in sSkullArcherPatterns, sprite 2 + pattern). */
void SkullArcher_UpdatePatrol(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case SKULL_ARCHER_PATROL_WALK:
            if (entity->timer++ > 128)
            {
                entity->timer = 0;
                entity->flipX ^= 1;
            }
            Entity_Walk(entity, 0x4000, sSkullArcherWalkProfile, 12);
            if (!entity->flipX || (s8)Entity_GetTargetDirection(entity) != 1) {
                if (entity->flipX || (s8)Entity_GetTargetDirection(entity) != -1)
                    break;
            }
            if (Entity_GetTargetDistance(entity) <= 79)
                entity->subState = SKULL_ARCHER_PATROL_RETREAT;
            break;
        case SKULL_ARCHER_PATROL_RETREAT:
            Entity_Walk(entity, -0xC000, sSkullArcherWalkProfile, 13);
            if (Entity_GetTargetDistance(entity) > 99)
            {
                s32 index = entity->ext.skullArcher.patternStep / 2;
                if (++entity->ext.skullArcher.patternStep > 4)
                    entity->ext.skullArcher.patternStep = 0;
                entity->state = SKULL_ARCHER_STATE_SHOOT;
                entity->stage = 0;
                entity->subState = 0;
                entity->ext.skullArcher.pattern = (s32)sSkullArcherPatterns[index];
                Anim_StartIndexed(entity, index + 2, 0, 0);
            }
            break;
    }
}

/* Seven animated fragments when the archer dies. */
void SkullArcher_SpawnDeathPieces(struct EwramData_EntityData *entity)
{
    s32 i;
    PlaySong(0x6B);
    for (i = 5; i <= 11; i++)
    {
        struct EwramData_EntityData *fragment = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateSpriteDebris);
        if (fragment != NULL)
        {
            s32 graphics;
            fragment->posX.whole = entity->posX.whole;
            fragment->posY.whole = entity->posY.whole;
            fragment->velX.whole = entity->ext.skullArcher.hitSide * (((RandomNumberGenerator() & 15) << 13) + 0x8000);
            fragment->velY.whole = ((RandomNumberGenerator() & 31) << 12) - 0x38000;
            fragment->accelY.whole = Q16(0.125);
            fragment->spriteLayer = entity->spriteLayer;
            graphics = ObjGfx_Find(sSkullArcherGfx);
            Sprite_Attach(fragment, sSkullArcherSpriteSheet, graphics, entity->basePalette);
            fragment->flipX = entity->flipX;
            fragment->drawFunc = Sprite_DrawEntity;
            fragment->scrollWithBg = 1;
            fragment->timer = (RandomNumberGenerator() & 15) + 40;
            Anim_StartIndexed(fragment, i, 0, 1);
            Anim_Update(fragment);
        }
    }
}

void EnemySkullArcherCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sSkullArcherGfx, sSkullArcherPalette, 0, sSkullArcherSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = SKULL_ARCHER_STATE_ANIM_ONLY;
        return;
    }
    Enemy_ResetFromTemplate(entity);
    Entity_EnableBoxes(entity, Enemy_OnContact, SkullArcher_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->posY.part16.integer++;
    entity->scrollWithBg = 1;
    if (entity->spawnParam0 == 0)
        entity->state = SKULL_ARCHER_STATE_IDLE;
    else
    {
        entity->state = SKULL_ARCHER_STATE_PATROL;
        entity->stage = 0;
        entity->subState = 0;
        Anim_StartIndexed(entity, 1, 0, 1);
    }
}

/**
 * @brief AFD3C | Hit by attacker: when killed (Enemy_TakeDamage), hitSide is
 * the direction away from attacker (1 / -1), set palette,
 * state SKULL_ARCHER_STATE_SPAWN_DEATH_PIECES.
 */
void SkullArcher_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, (s32)attacker, hit))
    {
        Enemy_DropRewards(entity);
        {

            entity->ext.skullArcher.hitSide = 1;
            if (entity->posX.whole < attacker->posX.whole)
                entity->ext.skullArcher.hitSide = -entity->ext.skullArcher.hitSide;
        }
        entity->palette = entity->basePalette;
        entity->state = SKULL_ARCHER_STATE_SPAWN_DEATH_PIECES;
        entity->stage = 0;
        entity->subState = 0;
    }
}

void SkullArcherArrow_OnHit(struct EwramData_EntityData *entity)
{
    entity->hp = 0;
}

void EnemySkullArcherUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity)) return;
    switch (entity->state)
    {
    case SKULL_ARCHER_STATE_IDLE: SkullArcher_UpdateIdle(entity); break;
    case SKULL_ARCHER_STATE_SHOOT: SkullArcher_UpdateShoot(entity); break;
    case SKULL_ARCHER_STATE_PATROL: SkullArcher_UpdatePatrol(entity); break;
    case SKULL_ARCHER_STATE_SPAWN_DEATH_PIECES: SkullArcher_SpawnDeathPieces(entity); EntityDelete(entity); return;
    case SKULL_ARCHER_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    Enemy_CheckHitPlayer(entity);
    Entity_AnimateWithBoxes(entity);
}
