/*
 * Gargoyle.
 */
#include "gargoyle.h"
#include "core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "triton.h"
#include "data/graphics.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/songs.h"
#include "math_inline.h"

u8 Gargoyle_LoadGraphics(struct Entity *entity);
void Gargoyle_DamagePlayerOnContact(struct Entity *entity);
void Gargoyle_OnHit(struct Entity *entity, s32 attacker, u16 *hit);

/* States of Gargoyle (entity->state). */
enum {
    GARGOYLE_STATE_FLY = 0,
    GARGOYLE_STATE_DEATH = 1,
    GARGOYLE_STATE_PREVIEW = 2,
};

/* entity->subState of Gargoyle_UpdateFly */
enum {
    GARGOYLE_FLY_START = 0,
    GARGOYLE_FLY_APPROACH = 1,
    GARGOYLE_FLY_BRAKE = 2,
    GARGOYLE_FLY_RISE = 3,
    GARGOYLE_FLY_LEVEL_OFF = 4,
    GARGOYLE_FLY_RETURN = 5,
};

/**
 * @brief Gargoyle create: like EnemyValkyrieCreate, but GARGOYLE_STATE_PREVIEW when
 * bestiaryPreview is set.
 */
void EnemyGargoyleCreate(struct Entity *entity)
{
    if (!Gargoyle_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = GARGOYLE_STATE_PREVIEW;
        return;
    }
    entity->spriteLayer = 3;
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Gargoyle_DamagePlayerOnContact, Gargoyle_OnHit);
    else
        Hit_Enable(entity, 8, Gargoyle_DamagePlayerOnContact, Gargoyle_OnHit);
    Entity_UpdateBoxes(entity);
    entity->state = GARGOYLE_STATE_FLY;
}

/* Gargoyle: AI, hit reaction and graphics. */
#define ACCEL(e) ((e)->accelX.whole)
#define MAX_SPEED(e) ((e)->accelY.whole)
/* Gargoyle AI: fly towards a point 64 px above the target, swoop down,
 * glide along and climb back. */
void Gargoyle_UpdateFly(struct Entity *entity)
{
    s32 x, y;
    switch (entity->subState)
    {
    case GARGOYLE_FLY_START:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->velX.whole = entity->flipX ? Q16(0.5) : -Q16(0.5);
        entity->velY.whole = 0;
        ACCEL(entity) = 0x1000;
        MAX_SPEED(entity) = 0x10000;
        entity->timer = 0;
        entity->subState++;
    case GARGOYLE_FLY_APPROACH:
        x = Target_GetX(entity) - entity->posX.whole;
        {
            s32 target = Target_GetY(entity);
            s32 base = entity->posY.whole + 0x400000;
            y = target - base;
        }
        if (x < -0x80000)
        {
            entity->velX.whole -= ACCEL(entity);
            if (entity->velX.whole <= -MAX_SPEED(entity))
                entity->velX.whole = -MAX_SPEED(entity);
        }
        else if (x > 0x80000)
        {
            entity->velX.whole += ACCEL(entity);
            if (entity->velX.whole >= MAX_SPEED(entity))
                entity->velX.whole = MAX_SPEED(entity);
        }
        if (y < -0x80000)
        {
            entity->velY.whole -= ACCEL(entity);
            if (entity->velY.whole <= -MAX_SPEED(entity))
                entity->velY.whole = -MAX_SPEED(entity);
        }
        else if (y > 0x80000)
        {
            entity->velY.whole += ACCEL(entity);
            if (entity->velY.whole >= MAX_SPEED(entity))
                entity->velY.whole = MAX_SPEED(entity);
        }
        if (entity->velX.whole >= 0)
            entity->flipX = 1;
        else
            entity->flipX = 0;
        EntityMove(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 0;
            if (y > -0x80000 && y < 0x80000 && (x < 0 ? -x : x) < 0x600000)
            {
                entity->subState++;
                Anim_StartIndexed(entity, 3, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
            }
        }
        break;
    case GARGOYLE_FLY_BRAKE:
        entity->flipX = Entity_IsTargetRight(entity);
        EntityDampVelocityX(entity, 10);
        EntityDampVelocityY(entity, 10);
        EntityMove(entity);
        if (entity->timer++ > 19)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 1, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
            ACCEL(entity) = entity->flipX ? 0xC00 : -0xC00;
            MAX_SPEED(entity) = 0x1800;
            PlaySong(SE_DASH);
        }
        break;
    case GARGOYLE_FLY_RISE:
        if (RandomNumberGenerator() % 256 == 0)
            Anim_StartIndexed(entity, 2, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        EntityAccelerateAndMove(entity, 0x20000);
        if (entity->timer++ > 23)
        {
            entity->subState++;
            entity->timer = 0;
            ACCEL(entity) *= 2;
        }
        break;
    case GARGOYLE_FLY_LEVEL_OFF:
        if (RandomNumberGenerator() % 256 == 0)
            Anim_StartIndexed(entity, 2, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        EntityAccelerateAndMoveX(entity, 0x20000);
        EntityDampVelocityY(entity, 0x10);
        EntityMoveY(entity);
        if (entity->timer++ > 59)
        {
            entity->subState++;
            entity->timer = 0;
            ACCEL(entity) = 0x1000;
            MAX_SPEED(entity) = 0x18000;
            Anim_StartIndexed(entity, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        }
        break;
    case GARGOYLE_FLY_RETURN:
        x = Target_GetX(entity) - entity->posX.whole;
        {
            s32 target = Target_GetY(entity);
            s32 base = entity->posY.whole + 0x400000;
            y = target - base;
        }
        if (x < -0x80000)
        {
            entity->velX.whole -= ACCEL(entity);
            if (entity->velX.whole <= -MAX_SPEED(entity))
                entity->velX.whole = -MAX_SPEED(entity);
        }
        else if (x > 0x80000)
        {
            entity->velX.whole += ACCEL(entity);
            if (entity->velX.whole >= MAX_SPEED(entity))
                entity->velX.whole = MAX_SPEED(entity);
        }
        if (y < 0)
        {
            entity->velY.whole -= ACCEL(entity);
            if (entity->velY.whole <= -MAX_SPEED(entity))
                entity->velY.whole = -MAX_SPEED(entity);
        }
        else
        {
            entity->subState = GARGOYLE_FLY_APPROACH;
            entity->timer = 20;
            ACCEL(entity) = 0x1000;
            MAX_SPEED(entity) = 0x10000;
        }
        if (entity->velX.whole >= 0)
            entity->flipX = 1;
        else
            entity->flipX = 0;
        EntityMove(entity);
        break;
    }
}

/* Gargoyle hit: flash, subtract HP; at 0 HP start falling (GARGOYLE_STATE_DEATH). */
void Gargoyle_OnHit(struct Entity *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, (struct Entity *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    entity->hp = Hp_Subtract(entity->hp, damage);
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = GARGOYLE_STATE_DEATH;
        entity->subState = 0;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0x1000;
    }
}
/* Load the Gargoyle graphics; palette 0 for entity type 0x57, else 1. */
u8 Gargoyle_LoadGraphics(struct Entity *entity)
{
    s32 graphics = ObjGfx_LoadResource(sGargoyleGfx, 0);

    if (graphics < 0)
        return 0;
    if (entity->enemyId == ENEMY_ID_GARGOYLE)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGargoylePalette, 0);
    else
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGargoylePalette, 1);
    Sprite_Attach(entity, sGargoyleSpriteSheet, graphics, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief Same as Enemy_DamagePlayerOnContact.
 */
void Gargoyle_DamagePlayerOnContact(struct Entity *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, HIT_REACTION_FLINCH);
}

/* Gargoyle: dispatch the AI state, a knocked-back state and the display
 * state. */
void EnemyGargoyleUpdate(struct Entity *entity)
{
    struct HitResult result;
    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
    case GARGOYLE_STATE_FLY:
        Gargoyle_UpdateFly(entity);
        break;
    case GARGOYLE_STATE_DEATH:
        EntityDampVelocityX(entity, 10);
        EntityAccelerateAndMove(entity, 0x30000);
        Enemy_UpdateFragmentDeath(entity);
        break;
    case GARGOYLE_STATE_PREVIEW:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}
