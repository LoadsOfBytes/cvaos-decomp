/*
 * Waiter Skeleton: tray, throw, walk and hits, and its thrown tray.
 */
#include "waiter_skeleton.h"
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "gameplay.h"
#include "structs/entity_render_flags.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "skull_archer.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void WaiterSkeletonThrownTray_DamagePlayerOnContact(struct Entity *);
void WaiterSkeletonThrownTray_OnHit(struct Entity *);
void WaiterSkeleton_OnHit(struct Entity *, s32, u16 *);

/* States of WaiterSkeleton (entity->state), named after the update function the dispatcher calls. */
enum {
    WAITER_SKELETON_STATE_WAIT_FOR_TARGET = 0,
    WAITER_SKELETON_STATE_THROW = 1,
    WAITER_SKELETON_STATE_WALK = 2,
    WAITER_SKELETON_STATE_DEATH = 3,
    WAITER_SKELETON_STATE_ANIM_ONLY = 4,
};

/* States of WaiterSkeletonThrownTray (entity->state). */
enum {
    WAITER_SKELETON_THROWN_TRAY_STATE_INIT = 0,
    WAITER_SKELETON_THROWN_TRAY_STATE_HELD = 1,
    WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED = 2,
    WAITER_SKELETON_THROWN_TRAY_STATE_DROP = 3,
    WAITER_SKELETON_THROWN_TRAY_STATE_FLY = 4,
    WAITER_SKELETON_THROWN_TRAY_STATE_BURST = 5,
};

/* entity->subState of WaiterSkeleton_UpdateThrow */
enum {
    WAITER_SKELETON_THROW_CHOOSE = 0,
    WAITER_SKELETON_THROW_THROW_TRAY = 1,
    WAITER_SKELETON_THROW_TRAY_END = 2,
    WAITER_SKELETON_THROW_THROW_PLATE = 3,
    WAITER_SKELETON_THROW_PLATE_END = 4,
};

/* entity->subState of WaiterSkeleton_UpdateWalk */
enum {
    WAITER_SKELETON_WALK_WALK = 0,
    WAITER_SKELETON_WALK_APPROACH = 1,
    WAITER_SKELETON_WALK_STRIKE = 2,
    WAITER_SKELETON_WALK_ADVANCE = 3,
    WAITER_SKELETON_WALK_BACK_OFF = 4,
    WAITER_SKELETON_WALK_RETREAT = 5,
};

/* Steps of WaiterSkeletonTray_Update. */
enum {
    WAITER_SKELETON_TRAY_STATE_INIT = 0,
    WAITER_SKELETON_TRAY_STATE_HELD = 1,
    WAITER_SKELETON_TRAY_STATE_IDLE = 2,
};

/* Attached animated effect: follows a sprite part while its owner's flag 2
 * is set. */
void WaiterSkeletonTray_Update(struct Entity *entity)
{
    u16 offset[2];
    struct Entity *parent = entity->ext.waiterTray.owner;
    if (parent->state == WAITER_SKELETON_STATE_DEATH || !(parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM))
    {
        entity->deleteRequested = 1;
        return;
    }
    switch (entity->state)
    {
    case WAITER_SKELETON_TRAY_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->scrollWithBg = 1;
        entity->spriteLayer = parent->spriteLayer;
        Anim_StartIndexed(entity, 17, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        entity->state++;
        break;
    case WAITER_SKELETON_TRAY_STATE_HELD:
    {
        u16 *partOffset = offset;
        Sprite_GetPartCornerOffset(parent, 0, partOffset);
        entity->flipX = parent->flipX;
        entity->posX.split.pixel = parent->posX.split.pixel + offset[0];
        entity->posY.split.pixel = parent->posY.split.pixel + partOffset[1];
        if ((parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_HIT) && entity->animScriptIndex != 8)
            Anim_StartIndexed(entity, 8, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        break;
    }
    case WAITER_SKELETON_TRAY_STATE_IDLE:
        break;
    }
    entity->palette = parent->palette;
    Anim_Update(entity);
}

/* Parent-linked affine entity part: attachment, release, motion and deletion. */

static inline void BoxA(struct Entity *e, s32 box)
{
    HitBox_SetAttackRaw(e, box);
}
static inline void BoxB(struct Entity *e, s32 box)
{
    HitBox_SetBodyRaw(e, box);
}

void WaiterSkeletonThrownTray_Update(struct Entity *entity)
{
    struct Entity *parent = entity->ext.waiterTray.owner;
    struct HitResult result;
    s16 offset[2];
    if (entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST && (s16)entity->hp <= 0)
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
    if (entity->state <= WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED && ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent) || parent->state == WAITER_SKELETON_THROWN_TRAY_STATE_BURST))
    {
        entity->hidden = 0;
        entity->spriteLayer = 19;
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_DROP;
        Hit_Enable(entity, 10, WaiterSkeletonThrownTray_DamagePlayerOnContact, WaiterSkeletonThrownTray_OnHit);
        BoxA(entity, HITBOX(-4, -4, 8, 8));
        BoxB(entity, HITBOX(-4, -4, 8, 8));
        entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
    }
    if (gEwramData->gameState.timeStopTimer && entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case WAITER_SKELETON_THROWN_TRAY_STATE_INIT:
    {
        s16 slot;
        if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if (slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->scrollWithBg = 1;
        entity->spriteLayer = parent->spriteLayer;
        Anim_StartIndexed(entity, entity->ext.waiterTray.anim, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        entity->flipX = parent->flipX;
        entity->accelX.part16.integer = 10;
        if (entity->flipX)
            entity->accelX.part16.integer = -entity->accelX.part16.integer;

        entity->posX.split.pixel = parent->posX.split.pixel + entity->accelX.part16.integer;

        entity->posY.split.pixel = parent->posY.split.pixel - 16;
        if (parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_THROWN)
        {
            entity->hidden = 1;
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED;
            break;
        }
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_HELD;
    }
    case WAITER_SKELETON_THROWN_TRAY_STATE_HELD:
        if ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent))
        {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
            break;
        }
        if (parent->animScriptIndex >= 2 && parent->animScriptIndex <= 6)
        {
            const struct PartOffset *point = &sWaiterSkeletonTrayOffsets[parent->animScriptIndex];
            Sprite_GetPartCornerOffset(parent, point->index, offset);
            entity->flipX = parent->flipX;

            entity->posX.split.pixel = parent->posX.split.pixel + offset[0];

            entity->posY.split.pixel = offset[1] + parent->posY.split.pixel;
            if (entity->flipX)
                entity->posX.split.pixel -= point->x;
            else
                entity->posX.split.pixel += point->x;
            entity->posY.split.pixel += point->y;
            if (parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_WALK_STEP)
            {
                s32 vx;
                entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_FLY;
                PlaySong(SE_THROW);
                Hit_Enable(entity, 10, WaiterSkeletonThrownTray_DamagePlayerOnContact, WaiterSkeletonThrownTray_OnHit);
                BoxA(entity, HITBOX(-4, -4, 8, 8));
                BoxB(entity, HITBOX(-4, -4, 8, 8));
                entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                if (Target_GetX(entity) - entity->posX.whole < 0)
                    vx = -0x14000 - ((entity->posX.whole - Target_GetX(entity)) >> 6);
                else
                    vx = -0x14000 - ((Target_GetX(entity) - entity->posX.whole) >> 6);
                entity->velX.whole = vx;
                entity->accelY.whole = Q16(0.125);
                if (entity->flipX)
                    entity->velX.whole = -vx;
                entity->velY.whole = -Q16(2);
            }
        }
        break;
    case WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED:
        if ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent))
        {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
            break;
        }
        if (parent->state == WAITER_SKELETON_STATE_DEATH)
        {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_DROP;
            break;
        }
        switch (parent->animStep)
        {
        case 1:
            entity->hidden = 0;
            entity->spriteLayer = parent->spriteLayer + 1;
            break;
        case 3:
            entity->spriteLayer = parent->spriteLayer;
            entity->flipX = parent->flipX;
            entity->accelX.part16.integer = -10;
            if (entity->flipX)
                entity->accelX.part16.integer = 10;
            entity->posX.split.pixel = parent->posX.split.pixel + entity->accelX.part16.integer;
            entity->posY.split.pixel = parent->posY.split.pixel - 16;
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_HELD;
            break;
        }
        break;
    case WAITER_SKELETON_THROWN_TRAY_STATE_DROP:
        entity->velX.whole = Q16(0.5);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(2.5);
        entity->accelY.whole = Q16(0.125);
        PlaySong(SE_THROW);
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_FLY;
    case WAITER_SKELETON_THROWN_TRAY_STATE_FLY:
        entity->ext.waiterTray.angle += entity->velX.whole / 64;
        EntityDampVelocityX(entity, 60);
        EntityAccelerateY(entity, 0x80000);
        EntityMoveX(entity);
        EntityMoveY(entity);
        if (!EntityIsOutsideScreen(entity, 4))
            break;
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    case WAITER_SKELETON_THROWN_TRAY_STATE_BURST:
        Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0xC0000, 0xC0000, entity->spriteLayer - 1);
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(entity->ext.waiterTray.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    if (entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST)
        Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/* Waiter Skeleton: choose and create a thrown object, then resume its walk. */
void WaiterSkeleton_UpdateThrow(struct Entity *entity)
{
    switch (entity->subState)
    {
    case WAITER_SKELETON_THROW_CHOOSE:
        if ((entity->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM) && RandomNumberGenerator() % 4 == 0)
            entity->subState = WAITER_SKELETON_THROW_THROW_TRAY;
        else
            entity->subState = WAITER_SKELETON_THROW_THROW_PLATE;
        break;
    case WAITER_SKELETON_THROW_THROW_TRAY:
    {
        struct Entity *child = Entity_CreateObject(WaiterSkeletonThrownTray_Update);
        if (child != NULL)
        {
            child->ext.waiterTray.owner = entity;
            ENTITY_INDEX(child) = ENTITY_INDEX(entity);
            child->attack = entity->attack;
            child->hp = entity->hp;
            child->ext.waiterTray.anim = 17;
        }
        Anim_StartIndexed(entity, 6, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        entity->subState = WAITER_SKELETON_THROW_TRAY_END;
    }
    break;
    case WAITER_SKELETON_THROW_TRAY_END:
        entity->ext.waiterSkeleton.flags &= ~WAITER_SKELETON_FLAG_TRAY_ITEM;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 3, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            entity->state = WAITER_SKELETON_STATE_WALK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case WAITER_SKELETON_THROW_THROW_PLATE:
    {
        struct Entity *child = Entity_CreateObject(WaiterSkeletonThrownTray_Update);
        if (child != NULL)
        {
            child->ext.waiterTray.owner = entity;
            ENTITY_INDEX(child) = ENTITY_INDEX(entity);
            child->attack = entity->attack;
            child->hp = entity->hp;
            entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_THROWN;
            child->ext.waiterTray.anim = 9;
        }
        Anim_StartIndexed(entity, 7, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        entity->subState = WAITER_SKELETON_THROW_PLATE_END;
    }
    break;
    case WAITER_SKELETON_THROW_PLATE_END:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 3, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            entity->state = WAITER_SKELETON_STATE_WALK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Waiter Skeleton walking/approach states and breakup animation. */
void WaiterSkeleton_UpdateWalk(struct Entity *entity)
{
    s32 speed = 0x8000;
    switch (entity->subState)
    {
    case WAITER_SKELETON_WALK_WALK:
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (Target_IsInRect((s16)(entity->posX.split.pixel - 100), (s16)(entity->posY.split.pixel - 40), 200, 80))
        {
            Anim_StartIndexed(entity, 4, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            if ((RandomNumberGenerator() & 3) != 0)
                entity->subState = WAITER_SKELETON_WALK_APPROACH;
            else
            {
                entity->subState = WAITER_SKELETON_WALK_ADVANCE;
                entity->timer = 20;
                Anim_StartIndexed(entity, 4, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            }
        }
        break;
    case WAITER_SKELETON_WALK_APPROACH:
        speed = 0x10000;
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (Target_IsInRect((s16)(entity->posX.split.pixel - 80), (s16)(entity->posY.split.pixel - 40), 160, 80))
        {
            Anim_StartIndexed(entity, 5, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
            entity->subState = WAITER_SKELETON_WALK_STRIKE;
        }
        break;
    case WAITER_SKELETON_WALK_STRIKE:
        if (entity->animStep == 2)
            entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_WALK_STEP;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->ext.waiterSkeleton.flags &= ~(WAITER_SKELETON_FLAG_TRAY_THROWN | WAITER_SKELETON_FLAG_WALK_STEP);
            entity->subState = WAITER_SKELETON_WALK_RETREAT;
            Anim_StartIndexed(entity, 1, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            entity->timer = (RandomNumberGenerator() & 15) + 60;
        }
        break;
    case WAITER_SKELETON_WALK_ADVANCE:
        speed = 0x10000;
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->subState = WAITER_SKELETON_WALK_BACK_OFF;
            entity->timer = 50;
            Anim_StartIndexed(entity, 3, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        }
        break;
    case WAITER_SKELETON_WALK_BACK_OFF:
        Entity_Walk(entity, -speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
            entity->subState = WAITER_SKELETON_WALK_WALK;
        break;
    case WAITER_SKELETON_WALK_RETREAT:
        Entity_Walk(entity, -speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->state = WAITER_SKELETON_STATE_WAIT_FOR_TARGET;
            entity->stage = 0;
            entity->subState = 0;
            Anim_StartIndexed(entity, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        }
        break;
    }
}

/* Spawn fragments using frames 10..16 (or 11..16 without flag 2). */
s32 WaiterSkeleton_SpawnDeathPieces(struct Entity *entity)
{
    switch (entity->subState)
    {
    case STEP_START:
    {
        s32 frame;
        PlaySong(0x6B);
        frame = 10;
        if (!(entity->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM))
            frame = 11;
        for (; frame <= 16; frame++)
        {
            struct Entity *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateSpriteDebris);
            if (part != NULL)
            {
                s32 tiles;
                part->posX.whole = entity->posX.whole;
                part->posY.whole = entity->posY.whole;
                part->velX.whole = ((RandomNumberGenerator() & 15) - 8) << 14;
                part->velY.whole = (((RandomNumberGenerator() & 15) - 8) << 12) - 0x28000;
                part->accelY.whole = Q16(0.125);
                part->spriteLayer = entity->spriteLayer;
                tiles = ObjGfx_Find(sWaiterSkeletonGfx);
                Sprite_Attach(part, sWaiterSkeletonSpriteSheet, tiles, entity->basePalette);
                part->flipX = entity->flipX;
                part->drawFunc = Sprite_DrawEntity;
                part->scrollWithBg = 1;
                part->timer = (RandomNumberGenerator() & 15) + 40;
                part->subState = 1;
                Anim_StartIndexed(part, (u16)frame, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
                Anim_Update(part);
            }
        }
        entity->hidden = 1;
        entity->subState = STEP_RUN;
    }
    break;
    case STEP_RUN:
        return 1;
    }
    return 0;
}

/* In the bestiary the enemy only plays its animation. */
static inline s32 WaiterSkeleton_StartPreview(struct Entity *entity)
{
    if (!gEwramData->gameState.bestiaryPreview)
        return FALSE;
    entity->state = WAITER_SKELETON_STATE_ANIM_ONLY;
    return TRUE;
}

/* Waiter Skeleton creation and attached sprite setup. */
void EnemyWaiterSkeletonCreate(struct Entity *entity)
{
    struct Entity *effect;

    if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_ITEM;
    effect = Entity_CreateObject(WaiterSkeletonTray_Update);
    if (effect == NULL)
    {
        EntityDelete(entity);
        return;
    }
    effect->ext.waiterTray.owner = entity;
    ENTITY_INDEX(effect) = ENTITY_INDEX(entity);
    effect->attack = entity->attack;
    effect->hp = entity->hp;
    Anim_StartIndexed(entity, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
    Anim_Update(entity);
    if (WaiterSkeleton_StartPreview(entity))
        return;
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 19;
    Entity_EnableBoxes(entity, Enemy_OnContact, WaiterSkeleton_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->posY.split.pixel++;
    entity->scrollWithBg = 1;
    entity->state = WAITER_SKELETON_STATE_WAIT_FOR_TARGET;
}

void EnemyWaiterSkeletonUpdate(struct Entity *entity)
{
    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
    case WAITER_SKELETON_STATE_WAIT_FOR_TARGET:
        Entity_FaceTarget(entity);
        if (entity->subState == 0
            && Target_IsInRect((s16)(entity->posX.split.pixel - 0xA0),
                (s16)(entity->posY.split.pixel - 0x28), 0x140, 0x50))
        {
            entity->state = WAITER_SKELETON_STATE_THROW;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case WAITER_SKELETON_STATE_THROW:
        WaiterSkeleton_UpdateThrow(entity);
        break;
    case WAITER_SKELETON_STATE_WALK:
        WaiterSkeleton_UpdateWalk(entity);
        break;
    case WAITER_SKELETON_STATE_DEATH:
        if (WaiterSkeleton_SpawnDeathPieces(entity))
            EntityDelete(entity);
        return;
    case WAITER_SKELETON_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
    Entity_AnimateWithBoxes(entity);
}

/* Enemy helpers decompiled from assembly. */

void WaiterSkeleton_OnHit(struct Entity *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = WAITER_SKELETON_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/* Notify the parent when its ENTITY_INDEX still matches the child's. */
void WaiterSkeletonThrownTray_DamagePlayerOnContact(struct Entity *entity)
{
    struct PlayerContactDamage effect;
    struct Entity *parent = entity->ext.waiterTray.owner;
    effect.attributes = 0;
    effect.unused = 0;
    effect.attack = entity->attack;
    effect.reaction = HIT_REACTION_FLINCH;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
    if (ENTITY_INDEX(parent) == ENTITY_INDEX(entity))
        parent->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_HIT;
}

void WaiterSkeletonThrownTray_OnHit(struct Entity *entity)
{
    entity->hp = 0;
}
