/*
 * Golem: body, segments, thrown debris and idle effect. The last part of the range also holds the entry points of Iron Golem, Wooden Golem and Flesh Golem.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "map_flags.h"
#include "syscalls.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "math_inline.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "entity_motion.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/joint_poses.h"
#include "macros.h"
#include <string.h>

void Golem_UpdateMovement(struct Entity *entity);
void Golem_UpdateAttack(struct Entity *entity);
void Golem_UpdateBestiaryPreview(struct Entity *entity);

u8 Golem_LoadGraphics(struct Entity *entity);
void GolemSegment_Update(struct Entity *entity);
void GolemSegment_DamagePlayerOnContact(struct Entity *entity);
void GolemSegment_OnHit(struct Entity *entity, s32 attacker, u16 *hit);
void Golem_DamagePlayerOnContact(struct Entity *entity);
void Golem_OnDamaged(struct Entity *entity, s32 attacker, u16 *hit);
void Golem_FaceTarget(struct Entity *entity);
void Golem_UpdateAllParts(struct Entity *entity);
void Golem_SpawnIdleEffect(struct Entity *, s32, s32);
void Golem_AttachPart(struct Entity *, s32, s32, s32, s32);
void Golem_UpdateParts(struct Entity *, s8 *);
void Golem_ResetPartAngles(struct Entity *, s32);
void Golem_ThrowDebris(struct Entity *, s32, s32, s32, s32);
void GolemDebris_DamagePlayerOnContact(struct Entity *);
void GolemDebris_OnKilled(struct Entity *, s32, u16 *);
void GolemDebris_Update(struct Entity *entity);
void GolemIdleEffect_Update(struct Entity *entity);

/* States of Golem (entity->state), named after the update function the dispatcher calls. */
enum {
    GOLEM_STATE_MOVEMENT = 0,
    GOLEM_STATE_ATTACK = 1,
    GOLEM_STATE_DEATH = 2,
    GOLEM_STATE_BESTIARY_PREVIEW = 3,
};

/* entity->subState of Golem_UpdateMovement */
enum {
    GOLEM_MOVEMENT_WAIT_FOR_TARGET = 0,
    GOLEM_MOVEMENT_HOP_RIGHT = 1,
    GOLEM_MOVEMENT_LAND_RIGHT = 2,
    GOLEM_MOVEMENT_PAUSE_RIGHT = 3,
    GOLEM_MOVEMENT_HOP_LEFT = 4,
    GOLEM_MOVEMENT_LAND_LEFT = 5,
    GOLEM_MOVEMENT_PAUSE_LEFT = 6,
    GOLEM_MOVEMENT_BACK_HOP_RIGHT = 7,
    GOLEM_MOVEMENT_BACK_LAND_RIGHT = 8,
    GOLEM_MOVEMENT_BACK_PAUSE_RIGHT = 9,
    GOLEM_MOVEMENT_BACK_HOP_LEFT = 10,
    GOLEM_MOVEMENT_BACK_LAND_LEFT = 11,
    GOLEM_MOVEMENT_BACK_PAUSE_LEFT = 12,
    GOLEM_MOVEMENT_STARTUP = 20,
    GOLEM_MOVEMENT_STARTUP_1 = 21,
    GOLEM_MOVEMENT_STARTUP_2 = 22,
    GOLEM_MOVEMENT_STARTUP_3 = 23,
    GOLEM_MOVEMENT_STARTUP_4 = 24,
    GOLEM_MOVEMENT_STARTUP_5 = 25,
    GOLEM_MOVEMENT_STARTUP_6 = 26,
    GOLEM_MOVEMENT_STARTUP_7 = 27,
    GOLEM_MOVEMENT_STARTUP_8 = 28,
    GOLEM_MOVEMENT_STARTUP_9 = 29,
    GOLEM_MOVEMENT_STARTUP_10 = 30,
    GOLEM_MOVEMENT_STARTUP_11 = 31,
    GOLEM_MOVEMENT_STARTUP_END = 32,
    GOLEM_MOVEMENT_IDLE = 40,
    GOLEM_MOVEMENT_IDLE_PAUSE = 41,
};

/* Steps of Golem_UpdateAttack. */
enum {
    GOLEM_ATTACK_OVERHEAD_START = 0,
    GOLEM_ATTACK_OVERHEAD_RIGHT_RAISE = 1,
    GOLEM_ATTACK_OVERHEAD_RIGHT_WIND_UP = 2,
    GOLEM_ATTACK_OVERHEAD_RIGHT_HOLD = 3,
    GOLEM_ATTACK_OVERHEAD_RIGHT_SWING = 4,
    GOLEM_ATTACK_OVERHEAD_RIGHT_SWING_2 = 5,
    GOLEM_ATTACK_OVERHEAD_RIGHT_IMPACT = 6,
    GOLEM_ATTACK_OVERHEAD_RIGHT_SHAKE = 7,
    GOLEM_ATTACK_OVERHEAD_RIGHT_RECOVER = 8,
    GOLEM_ATTACK_OVERHEAD_LEFT_RAISE = 10,
    GOLEM_ATTACK_OVERHEAD_LEFT_WIND_UP = 11,
    GOLEM_ATTACK_OVERHEAD_LEFT_HOLD = 12,
    GOLEM_ATTACK_OVERHEAD_LEFT_SWING = 13,
    GOLEM_ATTACK_OVERHEAD_LEFT_SWING_2 = 14,
    GOLEM_ATTACK_OVERHEAD_LEFT_IMPACT = 15,
    GOLEM_ATTACK_OVERHEAD_LEFT_SHAKE = 16,
    GOLEM_ATTACK_OVERHEAD_LEFT_RECOVER = 17,
    GOLEM_ATTACK_SMASH_START = 20,
    GOLEM_ATTACK_SMASH_LEFT_RAISE = 21,
    GOLEM_ATTACK_SMASH_LEFT_HOLD = 22,
    GOLEM_ATTACK_SMASH_LEFT_IMPACT = 23,
    GOLEM_ATTACK_SMASH_LEFT_SHAKE = 24,
    GOLEM_ATTACK_SMASH_LEFT_RECOVER = 25,
    GOLEM_ATTACK_SMASH_RIGHT_RAISE = 31,
    GOLEM_ATTACK_SMASH_RIGHT_HOLD = 32,
    GOLEM_ATTACK_SMASH_RIGHT_IMPACT = 33,
    GOLEM_ATTACK_SMASH_RIGHT_SHAKE = 34,
    GOLEM_ATTACK_SMASH_RIGHT_RECOVER = 35,
    GOLEM_ATTACK_JAB_START = 40,
    GOLEM_ATTACK_JAB_RIGHT_READY = 41,
    GOLEM_ATTACK_JAB_RIGHT_PUNCH = 42,
    GOLEM_ATTACK_JAB_RIGHT_LAST_PUNCH = 43,
    GOLEM_ATTACK_JAB_RIGHT_END = 44,
    GOLEM_ATTACK_JAB_RIGHT_HOLD = 45,
    GOLEM_ATTACK_JAB_RIGHT_RECOVER = 46,
    GOLEM_ATTACK_JAB_LEFT_READY = 51,
    GOLEM_ATTACK_JAB_LEFT_PUNCH = 52,
    GOLEM_ATTACK_JAB_LEFT_LAST_PUNCH = 53,
    GOLEM_ATTACK_JAB_LEFT_END = 54,
    GOLEM_ATTACK_JAB_LEFT_HOLD = 55,
    GOLEM_ATTACK_JAB_LEFT_RECOVER = 56,
};

/* entity->subState of Golem_UpdateBestiaryPreview */
enum {
    GOLEM_PREVIEW_WAIT = 0,
    GOLEM_PREVIEW_POSE_1 = 1,
    GOLEM_PREVIEW_POSE_2 = 2,
    GOLEM_PREVIEW_POSE_3 = 3,
    GOLEM_PREVIEW_POSE_4 = 4,
    GOLEM_PREVIEW_POSE_5 = 5,
    GOLEM_PREVIEW_POSE_6 = 6,
    GOLEM_PREVIEW_STARTUP = 20,
    GOLEM_PREVIEW_STARTUP_1 = 21,
    GOLEM_PREVIEW_STARTUP_2 = 22,
    GOLEM_PREVIEW_STARTUP_3 = 23,
    GOLEM_PREVIEW_STARTUP_4 = 24,
    GOLEM_PREVIEW_STARTUP_5 = 25,
    GOLEM_PREVIEW_STARTUP_6 = 26,
    GOLEM_PREVIEW_STARTUP_7 = 27,
    GOLEM_PREVIEW_STARTUP_8 = 28,
    GOLEM_PREVIEW_STARTUP_9 = 29,
    GOLEM_PREVIEW_STARTUP_10 = 30,
    GOLEM_PREVIEW_STARTUP_11 = 31,
    GOLEM_PREVIEW_STARTUP_END = 32,
    GOLEM_PREVIEW_IDLE = 40,
    GOLEM_PREVIEW_IDLE_PAUSE = 41,
};

/* States of GolemSegment (entity->state). */
enum {
    GOLEM_SEGMENT_STATE_ATTACHED = 0,
    GOLEM_SEGMENT_STATE_DEATH = 1,
};

/**
 * @brief Golem update (as EnemyGreatArmorUpdate): skipped off screen
 * unless dying; GOLEM_STATE_MOVEMENT / _ATTACK (Golem_UpdateMovement / Golem_UpdateAttack),
 * GOLEM_STATE_DEATH: dust every 4th frame within +-20 px (Effect_SpawnRisingParticle),
 * frees the parts (Heap_Free) when done, 3 Golem_UpdateBestiaryPreview; the 16
 * px hit box follows part 4 (mirrored by flipX).
 */
void EnemyGolemUpdate(struct Entity *entity)
{
    struct HitResult results[3];
    struct HitBoxBits box;
    s32 *parts; /* GolemPart viewed as 8 words (needed for the addressing) */

    if (entity->state != GOLEM_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 6))
            return;
        if (Entity_IsNearScreen(entity))
            Player_TrackEntity(entity);
        if (entity->state != GOLEM_STATE_DEATH)
            Enemy_UpdateHitFlash(entity);
    }
    if (!Entity_IsTimeStopped(entity) || entity->state == GOLEM_STATE_DEATH)
    {
        switch (entity->state)
        {
        case GOLEM_STATE_MOVEMENT:
            Golem_UpdateMovement(entity);
            break;
        case GOLEM_STATE_ATTACK:
            Golem_UpdateAttack(entity);
            break;
        case GOLEM_STATE_DEATH:
            if ((entity->timer & 3) == 0)
            {
                s32 x = RandomNumberGenerator() % 0x280000 - 0x140000;
                RandomNumberGenerator();
                Effect_SpawnRisingParticle(entity->posX.whole + x, entity->posY.whole, entity->spriteLayer - 1, 1);
            }
            if ((s8)--entity->timer <= 0)
                entity->deleteRequested = 1;
            if (entity->deleteRequested && entity->ext.golem.parts != NULL)
                Heap_Free(entity->ext.golem.parts);
            break;
        case GOLEM_STATE_BESTIARY_PREVIEW:
            Golem_UpdateBestiaryPreview(entity);
            return;
        }
    }
    parts = (s32 *)entity->ext.golem.parts;
    if (entity->flipX)
        box.x = -Q16_TO_INT(parts[4 * 8]) - 8;
    else
        box.x = Q16_TO_INT(parts[4 * 8]) - 8;
    box.y = Q16_TO_INT(parts[4 * 8 + 1]) - 8;
    box.w = 0x10;
    box.h = box.y < 0 ? -box.y : box.y;
    HitBox_SetAttack(entity, &box);
    HitBox_SetBody(entity, &box);
    Enemy_CheckHitPlayer(entity);
}

/* Golem create: allocates the 11-joint skeleton and one part entity per
 * joint. */

void EnemyGolemCreate(struct Entity *entity)
{
    u8 frames[11];
    u8 frames65[11];
    u8 frames22[11];
    u8 frames22Rare[11];
    u8 frames50[11];
    u8 anchors[11];
    s8 order[11];
    s8 order50[11];
    s32 i;
    s32 index;
    s32 kindIndex;
    struct Entity *part;
    s32 *parts;
    const u8 *pose;
    const s32 *angles;

    memcpy(frames, sGolemFrames, sizeof(frames));
    memcpy(frames65, sGolemFrames65, sizeof(frames65));
    memcpy(frames22, sGolemFrames22, sizeof(frames22));
    memcpy(frames22Rare, sGolemFrames22Rare, sizeof(frames22Rare));
    memcpy(frames50, sGolemFrames50, sizeof(frames50));
    memcpy(anchors, sGolemAnchors, sizeof(anchors));
    memcpy(order, sGolemOrder, sizeof(order));
    memcpy(order50, sGolemOrder50, sizeof(order50));

    if (!Golem_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.golem.parts = Heap_Alloc(0x58);
    if (entity->ext.golem.parts == NULL)
    {
        EntityDelete(entity);
        return;
    }
    entity->hidden = 1;
    entity->flipX = 0;
    if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
        entity->ext.joint.pose = GOLEM_POSE_STAND;
    else
        entity->ext.joint.pose = GOLEM_POSE_DORMANT;
    Enemy_ResetFromTemplate(entity);
    for (i = 0; i <= 10; i++)
    {
        s32 graphics;

        if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
            index = order50[i];
        else
            index = order[i];
        part = Entity_CreateObject(GolemSegment_Update);
        if (part != NULL)
        {
            part->spriteLayer = entity->spriteLayer;
            if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
                graphics = ObjGfx_LoadResource(sGolemGfxEnemy50, 0);
            else
                graphics = ObjGfx_LoadResource(sGolemGfx, 0);
            Sprite_Attach(part, sGolemSpriteSheet, graphics, entity->basePalette);
            part->enemyId = entity->enemyId;
            part->basePalette = entity->basePalette;
            part->scrollWithBg = 0;
            part->hidden = 0;
            part->attack = entity->attack;
            part->drawFunc = Sprite_DrawEntity;
            part->ext.jointPart.owner = entity;
            part->ext.jointPart.index = index;
            part->ext.jointPart.anchor = anchors[index];
            part->posX.whole = entity->posX.whole;
            part->posY.whole = entity->posY.whole;
            if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
                part->animFrame = frames50[index];
            else if (entity->enemyId == ENEMY_ID_IRON_GOLEM)
                part->animFrame = frames65[index];
            else if (entity->enemyId == ENEMY_ID_WOODEN_GOLEM)
            {
                if ((RandomNumberGenerator() & 0xF) == 0)
                    part->animFrame = frames22Rare[index];
                else
                    part->animFrame = frames22[index];
            }
            else
                part->animFrame = frames[index];
            if ((u32)index <= 5 || index == 7 || index == 8 || index == 9 || index == 10)
            {
                u16 affineSlot = ObjAffine_Alloc(1);
                if ((s16)affineSlot < 0)
                {
                    EntityDelete(part);
                    EntityDelete(entity);
                    return;
                }
                part->affineIndex = affineSlot;
                part->affine = 1;
                ObjAffine_Set(0, 0x10000, 0x10000, part->flipX, part->flipY, part->affineIndex);
            }
            if (!gEwramData->gameState.bestiaryPreview)
                Hit_Enable(part, 8, GolemSegment_DamagePlayerOnContact, GolemSegment_OnHit);
        }
        else
        {
            Heap_Free(entity->ext.golem.parts);
            EntityDelete(entity);
            return;
        }
    }
    parts = (s32 *)entity->ext.golem.parts;
    pose = sGolemPartPoses[entity->ext.joint.pose];
    angles = sGolemPartAngles[entity->ext.joint.pose];
    for (index = 0; index <= 10; index++)
    {
        parts[index * 8] = (s8)pose[index * 2] << 16;
        parts[index * 8 + 1] = (s8)pose[index * 2 + 1] << 16;
        if (index == 1)
            parts[1 * 8 + 2] = angles[0];
        else if (index == 3)
            parts[3 * 8 + 2] = angles[1];
        else if (index == 4)
            parts[4 * 8 + 2] = angles[2];
        else if (index == 5)
            parts[5 * 8 + 2] = angles[3];
        else if (index == 8)
            parts[index * 8 + 2] = angles[4];
        else if (index == 10)
            parts[index * 8 + 2] = angles[5];
    }
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = GOLEM_STATE_BESTIARY_PREVIEW;
        if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
            entity->subState = GOLEM_PREVIEW_IDLE;
        else
            entity->subState = GOLEM_PREVIEW_STARTUP;
        entity->timer = 0;
        return;
    }
    Hit_Enable(entity, 8, Golem_DamagePlayerOnContact, Golem_OnDamaged);
    Golem_FaceTarget(entity);
    Entity_SnapToGround(entity);
    entity->state = GOLEM_STATE_MOVEMENT;
    if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
        entity->subState = GOLEM_MOVEMENT_IDLE;
    else
        entity->subState = GOLEM_MOVEMENT_STARTUP;
    switch (entity->enemyId)
    {
    case ENEMY_ID_GOLEM:
        kindIndex = 0;
        break;
    case ENEMY_ID_IRON_GOLEM:
        kindIndex = 1;
        break;
    case ENEMY_ID_WOODEN_GOLEM:
        kindIndex = 2;
        break;
    case ENEMY_ID_FLESH_GOLEM:
        kindIndex = 3;
        break;
    default:
        return;
    }
    entity->ext.golem.variant = kindIndex;
}

/* Golem main state machine: hops towards the player (turning at walls), landing dust, attacks. */

#define GOLEM_HOP_SPEED(entity) \
    if ((entity)->flipX) \
        (entity)->velX.whole = 0x100000 / ((entity)->timer * 2); \
    else \
        (entity)->velX.whole = -0x100000 / ((entity)->timer * 2);

/* Vertical speed at the start of a hop; it also keeps the golem on the floor. */
static inline void Golem_StartHop(struct Entity *entity)
{
    entity->velY.whole = Q16(1);
    entity->accelY.whole = 0x2800;
}

/* Is there a solid tile dx pixels from the golem? */
static inline s32 Golem_IsBlocked(struct Entity *entity, struct BgLayerState *bg, s32 dx)
{
    return Tile_Classify(bg->xPos.split.pixel + entity->posX.split.pixel + dx,
        bg->yPos.split.pixel + entity->posY.split.pixel);
}

/* Attack when the player is close: overhead punches up close, a ground smash from farther away. */
static inline s32 Golem_TryStartAttack(struct Entity *entity)
{
    u32 r = RandomNumberGenerator() & 3;

    if (r <= 1 && Abs((s16)Target_GetPixelX(entity) - (s16)entity->posX.split.pixel) <= 0x3B)
    {
        entity->state = GOLEM_STATE_ATTACK;
        entity->subState = GOLEM_ATTACK_OVERHEAD_START;
        return 1;
    }
    if (r == 2 && Abs((s16)Target_GetPixelX(entity) - (s16)entity->posX.split.pixel) <= 0x77)
    {
        entity->state = GOLEM_STATE_ATTACK;
        entity->subState = GOLEM_ATTACK_SMASH_START;
        return 1;
    }
    return 0;
}

/* Hop towards the player, or back (TURN_STATE, TURN_POSE) when the player or a wall is in the way. */
#define GOLEM_HOP_OR_TURN(entity, bg, dx, TURN_STATE, TURN_POSE) \
    Golem_FaceTarget(entity); \
    GOLEM_HOP_SPEED(entity) \
    dx = (entity)->flipX ? 0x20 : -0x20; \
    if (Abs((s16)Target_GetPixelX(entity) - (s16)(entity)->posX.split.pixel) <= 0x17 || Golem_IsBlocked(entity, bg, dx)) \
    { \
        dx = (entity)->flipX ? -0x20 : 0x20; \
        if (!Golem_IsBlocked(entity, bg, dx)) \
        { \
            (entity)->velX.whole = -(entity)->velX.whole; \
            (entity)->subState = TURN_STATE; \
            (entity)->ext.joint.pose = TURN_POSE; \
        } \
    } \
    Golem_StartHop(entity);

/**
 * @brief Movement GOLEM_STATE_MOVEMENT for the shared Golem family: wait, hop, turn at
 * obstacles and select nearby attacks. The Flesh Golem idle branch may spawn
 * its visual effect.
 */
void Golem_UpdateMovement(struct Entity *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    u8 hopTimes[4];
    u8 landTimes[4];
    s32 dx; /* wall probe offset, also the dust offset */

    memcpy(hopTimes, sGolemHopTimes, sizeof(hopTimes));
    memcpy(landTimes, sGolemLandTimes, sizeof(landTimes));

    switch (entity->subState)
    {
    case GOLEM_MOVEMENT_WAIT_FOR_TARGET:
        Golem_FaceTarget(entity);
        entity->velX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if (!Target_IsInRect((s16)(entity->posX.split.pixel - 0x50), (s16)(entity->posY.split.pixel - 0x50), 0xA0, 0xA0)
            && !Enemy_IsDamaged(entity))
            break;
        entity->subState = GOLEM_MOVEMENT_LAND_RIGHT;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        GOLEM_HOP_SPEED(entity)
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        break;
    case GOLEM_MOVEMENT_LAND_RIGHT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = landTimes[entity->ext.golem.variant];
        entity->subState++;
        PlaySong(SE_HEAVY_STEP);
        entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        if (entity->flipX)
            dx = 0x80000;
        else
            dx = -0x80000;
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1);
        ScreenShake_RequestOffset(0, 1, 2);
        break;
    case GOLEM_MOVEMENT_PAUSE_RIGHT:
        if (entity->timer >= (s8)landTimes[entity->ext.golem.variant] - 10 && !(entity->timer & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--entity->timer > 0)
            break;
        if (Golem_TryStartAttack(entity))
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_HOP_TO_LEFT;
        GOLEM_HOP_OR_TURN(entity, bg, dx, GOLEM_MOVEMENT_BACK_HOP_LEFT, GOLEM_POSE_HOP_TO_RIGHT)
        break;
    case GOLEM_MOVEMENT_LAND_LEFT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = landTimes[entity->ext.golem.variant];
        entity->subState++;
        PlaySong(SE_HEAVY_STEP);
        entity->ext.joint.pose = GOLEM_POSE_STAND_LEFT;
        if (entity->flipX)
            dx = 0x80000;
        else
            dx = -0x80000;
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1);
        ScreenShake_RequestOffset(0, 1, 2);
        break;
    case GOLEM_MOVEMENT_PAUSE_LEFT:
        if (entity->timer >= (s8)landTimes[entity->ext.golem.variant] - 10 && !(entity->timer & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--entity->timer > 0)
            break;
        if (Golem_TryStartAttack(entity))
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState = GOLEM_MOVEMENT_HOP_RIGHT;
        entity->ext.joint.pose = GOLEM_POSE_HOP_TO_RIGHT;
        GOLEM_HOP_OR_TURN(entity, bg, dx, GOLEM_MOVEMENT_BACK_HOP_RIGHT, GOLEM_POSE_HOP_TO_LEFT)
        break;
    case GOLEM_MOVEMENT_HOP_RIGHT:
    case GOLEM_MOVEMENT_BACK_HOP_RIGHT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        break;
    case GOLEM_MOVEMENT_BACK_LAND_RIGHT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = landTimes[entity->ext.golem.variant];
        entity->subState++;
        PlaySong(SE_HEAVY_STEP);
        entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        dx = entity->flipX ? -0x60000 : 0x60000;
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1);
        ScreenShake_RequestOffset(0, 1, 2);
        break;
    case GOLEM_MOVEMENT_BACK_PAUSE_RIGHT:
        if (entity->timer >= (s8)landTimes[entity->ext.golem.variant] - 10 && !(entity->timer & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--entity->timer > 0)
            break;
        if (Golem_TryStartAttack(entity))
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState = GOLEM_MOVEMENT_HOP_LEFT;
        entity->ext.joint.pose = GOLEM_POSE_HOP_TO_LEFT;
        GOLEM_HOP_OR_TURN(entity, bg, dx, GOLEM_MOVEMENT_BACK_HOP_LEFT, GOLEM_POSE_HOP_TO_RIGHT)
        break;
    case GOLEM_MOVEMENT_HOP_LEFT:
    case GOLEM_MOVEMENT_BACK_HOP_LEFT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_STAND_LEFT;
        break;
    case GOLEM_MOVEMENT_BACK_LAND_LEFT:
        Golem_UpdateAllParts(entity);
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = landTimes[entity->ext.golem.variant];
        entity->subState++;
        PlaySong(SE_HEAVY_STEP);
        entity->ext.joint.pose = GOLEM_POSE_STAND_LEFT;
        dx = entity->flipX ? -0x60000 : 0x60000;
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1);
        ScreenShake_RequestOffset(0, 1, 2);
        break;
    case GOLEM_MOVEMENT_BACK_PAUSE_LEFT:
        if (entity->timer >= (s8)landTimes[entity->ext.golem.variant] - 10 && !(entity->timer & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--entity->timer > 0)
            break;
        if (Golem_TryStartAttack(entity))
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState = GOLEM_MOVEMENT_HOP_RIGHT;
        entity->ext.joint.pose = GOLEM_POSE_HOP_TO_RIGHT;
        GOLEM_HOP_OR_TURN(entity, bg, dx, GOLEM_MOVEMENT_BACK_HOP_RIGHT, GOLEM_POSE_HOP_TO_LEFT)
        break;
    case GOLEM_MOVEMENT_STARTUP:
        Golem_FaceTarget(entity);
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if (!Target_IsInRect((s16)(entity->posX.split.pixel - 0x50), (s16)(entity->posY.split.pixel - 0x50), 0xA0, 0xA0)
            && !Enemy_IsDamaged(entity))
            break;
        entity->subState++;
        entity->timer = 0x14;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW;
        break;
    case GOLEM_MOVEMENT_STARTUP_1:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW_SHAKE;
        PlaySong(0x7E);
        break;
    case GOLEM_MOVEMENT_STARTUP_2:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW;
        break;
    case GOLEM_MOVEMENT_STARTUP_4:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x14;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_MID;
        break;
    case GOLEM_MOVEMENT_STARTUP_5:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_MID_SHAKE;
        PlaySong(0x7E);
        break;
    case GOLEM_MOVEMENT_STARTUP_6:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_WAKE_MID;
        break;
    case GOLEM_MOVEMENT_STARTUP_8:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x14;
        entity->ext.joint.pose = GOLEM_POSE_STAND;
        break;
    case GOLEM_MOVEMENT_STARTUP_9:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_STAND_SHAKE;
        PlaySong(0x7E);
        break;
    case GOLEM_MOVEMENT_STARTUP_10:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        entity->ext.joint.pose = GOLEM_POSE_STAND;
        break;
    case GOLEM_MOVEMENT_STARTUP_3:
    case GOLEM_MOVEMENT_STARTUP_7:
    case GOLEM_MOVEMENT_STARTUP_11:
        Golem_FaceTarget(entity);
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0x14;
        entity->subState++;
        break;
    case GOLEM_MOVEMENT_STARTUP_END:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = hopTimes[entity->ext.golem.variant];
        entity->subState = GOLEM_MOVEMENT_LAND_RIGHT;
        entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        GOLEM_HOP_SPEED(entity)
        Golem_StartHop(entity);
        break;
    case GOLEM_MOVEMENT_IDLE:
        Golem_FaceTarget(entity);
        entity->velX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if (Target_IsInRect((s16)(entity->posX.split.pixel - 0x50), (s16)(entity->posY.split.pixel - 0x50), 0xA0, 0xA0)
            || Enemy_IsDamaged(entity))
        {
            entity->subState = GOLEM_MOVEMENT_LAND_RIGHT;
            entity->timer = hopTimes[entity->ext.golem.variant];
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
            GOLEM_HOP_SPEED(entity)
            Golem_StartHop(entity);
            break;
        }
        if (RandomNumberGenerator() % 60 != 0)
            break;
        entity->subState++;
        Golem_SpawnIdleEffect(entity, 0, 0);
        entity->timer = 0;
        break;
    case GOLEM_MOVEMENT_IDLE_PAUSE:
        Golem_FaceTarget(entity);
        entity->velX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
        if (entity->timer++ > 0x13)
        {
            entity->subState = GOLEM_MOVEMENT_IDLE;
            entity->timer = 0;
        }
        break;
    }
}

#undef GOLEM_HOP_SPEED
#undef GOLEM_HOP_OR_TURN

/* Golem attack state machine (GOLEM_STATE_ATTACK): overhead punches (substates 0-17), ground smashes with rocks
   (20-35) and the repeated jab (40-56). */

#define SUBSTATE entity->subState
#define TIMER entity->timer
#define JOINT_POSE entity->ext.joint.pose
#define HURT_MASK entity->ext.joint.hurtMask
#define COUNT entity->ext.golem.attackCount
#define IDX entity->ext.golem.variant
#define UPDATE() Golem_UpdateParts(entity, chain);
#define DONE(S) \
    SUBSTATE = S; \
    entity->state = GOLEM_STATE_MOVEMENT;
#define DEBRIS() \
    { \
        s32 vx = (RandomNumberGenerator() & 0xFFFF) - 0x8000; \
        s32 vy = -0x10000 - (RandomNumberGenerator() & 0x1FFFF); \
        Effect_SpawnFallingPiece(entity->posX.whole + dx, entity->posY.whole, vx, vy, entity->spriteLayer - 1, 0); \
    }
#define STOMP() \
    { \
        ScreenShake_RequestOffset(0, 1, 2); \
        dx = entity->flipX ? 0x340000 : -0x340000; \
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1); \
        DEBRIS() \
        DEBRIS() \
        PlaySong(0x80); \
    }
#define ROCK() \
    { \
        s32 vx; \
        if (entity->flipX) \
        { \
            dx = 0x10000; \
            vx = RandomNumberGenerator() & 0x1FFFF; \
        } \
        else \
        { \
            dx = -0x10000; \
            vx = -(RandomNumberGenerator() & 0x1FFFF); \
        } \
        Effect_SpawnFallingPiece(entity->posX.whole + dx, entity->posY.whole, vx + dx, -0x20000 - (RandomNumberGenerator() & 0x1FFFF), entity->spriteLayer - 1, 0); \
    }
#define SMASH() \
    if (TIMER == 6) \
    { \
        s32 v; \
        ScreenShake_RequestOffset(0, 1, 2); \
        dx = entity->flipX ? 0x10000 : -0x10000; \
        Effect_SpawnRisingParticle(entity->posX.whole + dx, entity->posY.whole, entity->spriteLayer - 1, 1); \
        ROCK() \
        ROCK() \
        if (entity->flipX) \
        { \
            dx = 0x10000; \
            v = 0x48000; \
        } \
        else \
        { \
            dx = -0x10000; \
            v = -0x48000; \
        } \
        Golem_ThrowDebris(entity, entity->posX.whole + dx, entity->posY.whole, v, -0x30000); \
        PlaySong(0x80); \
    }
/* parts[N].rotationAngle; the plain array access compiles to a different address split. */
#define PART_ROTATION(parts, N) (*(s32 *)((u8 *)(parts) + (N) * sizeof(struct GolemPart) + 8))
#define SHAKE() \
    if (!(TIMER & 3)) \
        ScreenShake_RequestOffset(0, 0, 1);

/**
 * @brief Attack GOLEM_STATE_ATTACK: coordinate joint poses for overhead strikes, ground
 * smashes with debris and repeated jabs, then return to movement.
 */
void Golem_UpdateAttack(struct Entity *entity)
{
    s8 chain[11];
    u8 t0[4], t1[4], t2[4], t3[4], t4[4]; /* state timers, indexed by the difficulty variant */
    struct GolemPart *parts;
    s32 dx; /* ground offset of the fist, shared by all impacts */

    memcpy(chain, sGolemChain, 11);
    memcpy(t0, sGolemStompRaiseTimes, 4);
    memcpy(t1, sGolemStompRaiseTimes, 4);
    memcpy(t2, sGolemStompHoldTimes, 4);
    memcpy(t3, sGolemPunchWindupTimes, 4);
    memcpy(t4, sGolemPunchHoldTimes, 4);
    parts = entity->ext.golem.parts;
    switch (SUBSTATE)
    {
    case GOLEM_ATTACK_OVERHEAD_START:
        if (entity->enemyId != ENEMY_ID_IRON_GOLEM)
        {
            SUBSTATE = GOLEM_ATTACK_JAB_START;
            break;
        }
        Golem_FaceTarget(entity);
        if ((s8)JOINT_POSE == GOLEM_POSE_STAND_RIGHT)
        {
            JOINT_POSE = GOLEM_POSE_OVERHEAD_RIGHT_RAISE;
            SUBSTATE = GOLEM_ATTACK_OVERHEAD_RIGHT_RAISE;
            Golem_AttachPart(entity, 3, 2, 0x1C00, 0);
            Golem_AttachPart(entity, 9, 5, 0, 0);
            Golem_AttachPart(entity, 10, 9, 0x4800, 0);
            Golem_AttachPart(entity, 4, 5, 0x400, 0);
            HURT_MASK = 0x400;
            entity->ext.golem.attackPhase = 0;
        }
        else
        {
            JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_RAISE;
            SUBSTATE = GOLEM_ATTACK_OVERHEAD_LEFT_RAISE;
            Golem_AttachPart(entity, 3, 2, 0x4800, 0);
            Golem_AttachPart(entity, 10, 9, 0x1000, 0);
            Golem_AttachPart(entity, 4, 5, 0x400, 0);
            HURT_MASK = 8;
            entity->ext.golem.attackPhase = 0;
        }
        TIMER = t0[IDX];
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_RAISE:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t1[IDX];
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_RIGHT_WIND_UP;
        Golem_AttachPart(entity, 3, 2, 0x1C00, 0);
        Golem_AttachPart(entity, 9, 5, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0x4800, 0);
        Golem_AttachPart(entity, 4, 5, 0x400, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_WIND_UP:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t2[IDX];
        SUBSTATE++;
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_HOLD:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 6;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_RIGHT_SWING;
        Golem_AttachPart(entity, 3, 2, -0x3400, 0);
        Golem_AttachPart(entity, 4, 5, -0x1400, 0);
        Golem_AttachPart(entity, 2, 5, -0x1400, 0);
        Golem_AttachPart(entity, 9, 5, -0x2200, 0);
        Golem_AttachPart(entity, 10, 9, -0x4000, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_SWING:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 6;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_RIGHT_SWING_2;
        Golem_AttachPart(entity, 3, 2, -0x3400, 0);
        Golem_AttachPart(entity, 4, 5, -0x1400, 0);
        Golem_AttachPart(entity, 2, 5, -0x1400, 0);
        Golem_AttachPart(entity, 9, 5, -0x2200, 0);
        Golem_AttachPart(entity, 10, 9, -0x4000, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_SWING_2:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 1;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_RIGHT_IMPACT;
        Golem_AttachPart(entity, 3, 2, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 2, 5, 0, 0);
        Golem_AttachPart(entity, 9, 5, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        STOMP()
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_IMPACT:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 60;
        SUBSTATE++;
        Golem_ResetPartAngles(entity, 3);
        Golem_ResetPartAngles(entity, 4);
        Golem_ResetPartAngles(entity, 2);
        Golem_AttachPart(entity, 9, 5, 0x2200, 0);
        Golem_AttachPart(entity, 10, 9, 0x4000, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_SHAKE:
        if (TIMER > 0x27 && !(TIMER & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--TIMER > 0)
            break;
        TIMER = 40;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_RIGHT;
        HURT_MASK = 0;
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_OVERHEAD_RIGHT_RECOVER:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 20;
        DONE(GOLEM_MOVEMENT_PAUSE_RIGHT)
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_RAISE:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t1[IDX];
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_WIND_UP;
        Golem_AttachPart(entity, 3, 2, 0x4800, 0);
        Golem_AttachPart(entity, 10, 9, 0x1000, 0);
        Golem_AttachPart(entity, 4, 5, 0x400, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_WIND_UP:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t2[IDX];
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_WIND_UP;
        Golem_AttachPart(entity, 3, 2, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_HOLD:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 6;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_SWING;
        Golem_AttachPart(entity, 3, 2, -0x4000, 0);
        Golem_AttachPart(entity, 4, 5, -0x1400, 0);
        Golem_AttachPart(entity, 2, 5, -0x2400, 0);
        Golem_AttachPart(entity, 9, 5, -0x1400, 0);
        Golem_AttachPart(entity, 10, 9, -0x2C00, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_SWING:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 6;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_SWING_2;
        Golem_AttachPart(entity, 3, 2, -0x4000, 0);
        Golem_AttachPart(entity, 4, 5, -0x1400, 0);
        Golem_AttachPart(entity, 2, 5, -0x2400, 0);
        Golem_AttachPart(entity, 9, 5, -0x1400, 0);
        Golem_AttachPart(entity, 10, 9, -0x2C00, 0);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_SWING_2:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 1;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_OVERHEAD_LEFT_IMPACT;
        Golem_AttachPart(entity, 3, 2, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 2, 5, 0, 0);
        Golem_AttachPart(entity, 9, 5, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        STOMP()
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_IMPACT:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 60;
        SUBSTATE++;
        Golem_ResetPartAngles(entity, 3);
        Golem_ResetPartAngles(entity, 4);
        Golem_ResetPartAngles(entity, 2);
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_SHAKE:
        if (TIMER > 0x27 && !(TIMER & 3))
            ScreenShake_RequestOffset(0, 0, 1);
        if ((s8)--TIMER > 0)
            break;
        TIMER = 40;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_LEFT;
        HURT_MASK = 0;
        break;
    case GOLEM_ATTACK_SMASH_START:
        Golem_FaceTarget(entity);
        if ((s8)JOINT_POSE == GOLEM_POSE_STAND_RIGHT)
        {
            JOINT_POSE = GOLEM_POSE_SMASH_RIGHT_RAISE;
            SUBSTATE = GOLEM_ATTACK_SMASH_RIGHT_RAISE;
            Golem_AttachPart(entity, 8, 7, -0x1000, 0xD0000);
            Golem_AttachPart(entity, 7, 6, 0x14000, 0x50000);
            Golem_AttachPart(entity, 5, 6, -0x1000, 0);
            Golem_AttachPart(entity, 4, 5, -0x1000, 0);
            Golem_AttachPart(entity, 9, 6, -0x1000, 0);
            Golem_AttachPart(entity, 10, 9, -0x2000, 0);
            Golem_AttachPart(entity, 2, 6, -0x1000, 0);
            Golem_AttachPart(entity, 3, 2, -0x1000, 0);
            HURT_MASK = 0x100;
            entity->ext.golem.attackPhase = 0;
        }
        else
        {
            JOINT_POSE = GOLEM_POSE_SMASH_LEFT_RAISE;
            SUBSTATE = GOLEM_ATTACK_SMASH_LEFT_RAISE;
            Golem_AttachPart(entity, 1, 6, -0x1000, 0x120000);
            Golem_AttachPart(entity, 5, 6, -0x1000, 0);
            Golem_AttachPart(entity, 4, 5, -0x1000, 0);
            Golem_AttachPart(entity, 9, 6, -0x1000, 0);
            Golem_AttachPart(entity, 10, 9, -0x1000, 0);
            HURT_MASK = 2;
            entity->ext.golem.attackPhase = 0;
        }
        TIMER = t3[IDX];
        break;
    case GOLEM_ATTACK_SMASH_LEFT_RAISE:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t4[IDX];
        SUBSTATE++;
        Golem_AttachPart(entity, 1, 6, 0, 0);
        Golem_AttachPart(entity, 5, 6, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 9, 6, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        break;
    case GOLEM_ATTACK_SMASH_LEFT_HOLD:
        if ((s8)--TIMER > 0)
            break;
        TIMER = 10;
        SUBSTATE++;
        Golem_AttachPart(entity, 1, 6, 0x4000, 0x130000);
        Golem_AttachPart(entity, 5, 6, 0x1800, 0);
        Golem_AttachPart(entity, 4, 5, 0x1800, 0);
        Golem_AttachPart(entity, 9, 6, 0x1800, 0);
        Golem_AttachPart(entity, 10, 9, 0x1000, 0);
        JOINT_POSE = GOLEM_POSE_SMASH_LEFT_IMPACT;
        break;
    case GOLEM_ATTACK_SMASH_LEFT_IMPACT:
        UPDATE()
        SMASH()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 12;
        SUBSTATE++;
        HURT_MASK = 0;
        Golem_AttachPart(entity, 1, 6, 0, 0);
        Golem_AttachPart(entity, 5, 6, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 9, 6, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        break;
    case GOLEM_ATTACK_SMASH_LEFT_SHAKE:
        SHAKE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 30;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_LEFT;
        Golem_ResetPartAngles(entity, 1);
        Golem_ResetPartAngles(entity, 5);
        Golem_ResetPartAngles(entity, 4);
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_SMASH_RIGHT_RAISE:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = t4[IDX];
        SUBSTATE++;
        Golem_AttachPart(entity, 8, 7, 0, 0);
        Golem_AttachPart(entity, 7, 6, 0x14000, 0x50000);
        Golem_AttachPart(entity, 5, 6, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 9, 6, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        Golem_AttachPart(entity, 2, 6, 0, 0);
        Golem_AttachPart(entity, 3, 2, 0, 0);
        break;
    case GOLEM_ATTACK_SMASH_RIGHT_HOLD:
        if ((s8)--TIMER > 0)
            break;
        TIMER = 10;
        SUBSTATE++;
        Golem_AttachPart(entity, 8, 7, 0x4800, 0xD0000);
        Golem_AttachPart(entity, 7, 6, 0x14000, 0x50000);
        Golem_AttachPart(entity, 5, 6, 0x1800, 0);
        Golem_AttachPart(entity, 4, 5, 0x1800, 0);
        Golem_AttachPart(entity, 9, 6, 0x1800, 0);
        Golem_AttachPart(entity, 10, 9, 0x1000, 0);
        Golem_AttachPart(entity, 2, 6, 0x1800, 0);
        Golem_AttachPart(entity, 3, 2, 0x2000, 0);
        JOINT_POSE = GOLEM_POSE_SMASH_RIGHT_IMPACT;
        break;
    case GOLEM_ATTACK_SMASH_RIGHT_IMPACT:
        UPDATE()
        SMASH()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 12;
        SUBSTATE++;
        HURT_MASK = 0;
        Golem_AttachPart(entity, 8, 7, 0, 0);
        Golem_AttachPart(entity, 7, 6, 0x14000, 0x50000);
        Golem_AttachPart(entity, 5, 6, 0, 0);
        Golem_AttachPart(entity, 4, 5, 0, 0);
        Golem_AttachPart(entity, 9, 6, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        Golem_AttachPart(entity, 2, 6, 0, 0);
        Golem_AttachPart(entity, 3, 2, 0, 0);
        break;
    case GOLEM_ATTACK_SMASH_RIGHT_SHAKE:
        SHAKE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 30;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_RIGHT;
        Golem_ResetPartAngles(entity, 8);
        Golem_ResetPartAngles(entity, 7);
        Golem_ResetPartAngles(entity, 5);
        Golem_ResetPartAngles(entity, 4);
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        Golem_ResetPartAngles(entity, 3);
        Golem_ResetPartAngles(entity, 2);
        break;
    case GOLEM_ATTACK_SMASH_RIGHT_RECOVER:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 20;
        DONE(GOLEM_MOVEMENT_PAUSE_RIGHT)
        break;
    case GOLEM_ATTACK_JAB_START:
        Golem_FaceTarget(entity);
        COUNT = 0;
        if ((s8)JOINT_POSE == GOLEM_POSE_STAND_RIGHT)
        {
            JOINT_POSE = GOLEM_POSE_JAB_RIGHT_READY;
            SUBSTATE = GOLEM_ATTACK_JAB_RIGHT_READY;
            Golem_AttachPart(entity, 2, 5, 0, 0);
            Golem_AttachPart(entity, 9, 5, 0, 0);
            Golem_AttachPart(entity, 10, 9, 0x8000, 0);
            HURT_MASK = 0x400;
        }
        else
        {
            JOINT_POSE = GOLEM_POSE_JAB_LEFT_READY;
            SUBSTATE = GOLEM_ATTACK_JAB_LEFT_READY;
            Golem_AttachPart(entity, 9, 5, 0, 0);
            Golem_AttachPart(entity, 2, 5, 0, 0);
            Golem_AttachPart(entity, 3, 2, 0x8000, 0);
            HURT_MASK = 8;
        }
        entity->ext.golem.attackPhase = 1;
        TIMER = 12;
        break;
    case GOLEM_ATTACK_JAB_RIGHT_READY:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 12 - (s8)COUNT * 2;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_JAB_RIGHT_PUNCH;
        Golem_AttachPart(entity, 10, 9, 0x8000, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_JAB_RIGHT_PUNCH:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        COUNT++;
        if ((s8)COUNT > 1)
        {
            if (entity->flipX)
                PART_ROTATION(parts, 10) += 0x10000;
            else
                PART_ROTATION(parts, 10) -= 0x10000;
            TIMER = 6;
            SUBSTATE++;
            JOINT_POSE = GOLEM_POSE_JAB_RIGHT_SWING;
            Golem_AttachPart(entity, 3, 2, -0x2000, 0);
            Golem_AttachPart(entity, 10, 9, 0x4000, 0);
            Golem_AttachPart(entity, 9, 5, -0x1800, 0);
        }
        else
        {
            if (entity->flipX)
                PART_ROTATION(parts, 10) += 0x10000;
            else
                PART_ROTATION(parts, 10) -= 0x10000;
            TIMER = 12 - (s8)COUNT * 2;
            SUBSTATE--;
            JOINT_POSE = GOLEM_POSE_JAB_RIGHT_READY;
            Golem_AttachPart(entity, 10, 9, 0x8000, 0);
        }
        break;
    case GOLEM_ATTACK_JAB_RIGHT_LAST_PUNCH:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 3;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_JAB_RIGHT_END;
        Golem_AttachPart(entity, 9, 5, 0, 0);
        Golem_AttachPart(entity, 10, 9, 0, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_JAB_RIGHT_END:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 30;
        SUBSTATE++;
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_JAB_RIGHT_HOLD:
        if ((s8)--TIMER > 0)
            break;
        TIMER = 40;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_RIGHT;
        HURT_MASK = 0;
        Golem_ResetPartAngles(entity, 2);
        Golem_ResetPartAngles(entity, 3);
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_JAB_RIGHT_RECOVER:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 20;
        DONE(GOLEM_MOVEMENT_PAUSE_RIGHT)
        break;
    case GOLEM_ATTACK_JAB_LEFT_READY:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 12 - (s8)COUNT * 2;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_JAB_LEFT_PUNCH;
        Golem_AttachPart(entity, 3, 2, 0x8000, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_JAB_LEFT_PUNCH:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        COUNT++;
        if ((s8)COUNT > 1)
        {
            if (entity->flipX)
                PART_ROTATION(parts, 3) += 0x10000;
            else
                PART_ROTATION(parts, 3) -= 0x10000;
            TIMER = 6;
            SUBSTATE++;
            JOINT_POSE = GOLEM_POSE_JAB_LEFT_SWING;
            Golem_AttachPart(entity, 10, 9, -0x2000, 0);
            Golem_AttachPart(entity, 3, 2, 0x4000, 0);
            Golem_AttachPart(entity, 2, 5, -0x1800, 0);
        }
        else
        {
            if (entity->flipX)
                PART_ROTATION(parts, 3) += 0x10000;
            else
                PART_ROTATION(parts, 3) -= 0x10000;
            TIMER = 12 - (s8)COUNT * 2;
            SUBSTATE--;
            JOINT_POSE = GOLEM_POSE_JAB_LEFT_READY;
            Golem_AttachPart(entity, 3, 2, 0x8000, 0);
        }
        break;
    case GOLEM_ATTACK_JAB_LEFT_LAST_PUNCH:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 3;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_JAB_LEFT_END;
        Golem_AttachPart(entity, 2, 5, 0, 0);
        Golem_AttachPart(entity, 3, 2, 0, 0);
        PlaySong(SE_DASH);
        break;
    case GOLEM_ATTACK_JAB_LEFT_END:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 30;
        SUBSTATE++;
        Golem_ResetPartAngles(entity, 2);
        Golem_ResetPartAngles(entity, 3);
        break;
    case GOLEM_ATTACK_JAB_LEFT_HOLD:
        if ((s8)--TIMER > 0)
            break;
        TIMER = 40;
        SUBSTATE++;
        JOINT_POSE = GOLEM_POSE_STAND_LEFT;
        HURT_MASK = 0;
        Golem_ResetPartAngles(entity, 2);
        Golem_ResetPartAngles(entity, 3);
        Golem_ResetPartAngles(entity, 9);
        Golem_ResetPartAngles(entity, 10);
        break;
    case GOLEM_ATTACK_OVERHEAD_LEFT_RECOVER:
    case GOLEM_ATTACK_SMASH_LEFT_RECOVER:
    case GOLEM_ATTACK_JAB_LEFT_RECOVER:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        TIMER = 20;
        DONE(GOLEM_MOVEMENT_PAUSE_LEFT)
        break;
    }
}

#undef SUBSTATE
#undef TIMER
#undef JOINT_POSE
#undef HURT_MASK
#undef COUNT
#undef IDX
#undef UPDATE
#undef DONE
#undef DEBRIS
#undef STOMP
#undef ROCK
#undef SMASH
#undef PART_ROTATION
#undef SHAKE

/**
 * @brief Animation-only GOLEM_STATE_BESTIARY_PREVIEW selected by the bestiary flag at
 * gameState.bestiaryPreview. Cycle timed joint poses and the Flesh Golem
 * idle effect before returning to the shared pose loop.
 */
void Golem_UpdateBestiaryPreview(struct Entity *entity)
{
    u8 delay[4];
    memcpy(delay, sGolemDelay, 4);
    switch (entity->subState)
    {
    case GOLEM_PREVIEW_WAIT:
        if ((u8)entity->timer++ > 59)
        {
            entity->subState++;
            entity->timer = delay[entity->ext.golem.variant];
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        }
        break;
    case GOLEM_PREVIEW_POSE_1:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        }
        break;
    case GOLEM_PREVIEW_POSE_2:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 40;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        }
        break;
    case GOLEM_PREVIEW_POSE_3:
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_HOP_TO_LEFT;
        }
        break;
    case GOLEM_PREVIEW_POSE_4:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND_LEFT;
        }
        break;
    case GOLEM_PREVIEW_POSE_5:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 40;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND_LEFT;
        }
        break;
    case GOLEM_PREVIEW_POSE_6:
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState = GOLEM_PREVIEW_POSE_1;
            entity->ext.joint.pose = GOLEM_POSE_HOP_TO_RIGHT;
        }
        break;
    case GOLEM_PREVIEW_STARTUP:
        if ((u8)entity->timer++ > 59)
        {
            entity->subState++;
            entity->timer = 20;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_1:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW_SHAKE;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_2:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_LOW;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_4:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->subState++;
            entity->timer = 20;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_MID;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_5:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_MID_SHAKE;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_6:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_WAKE_MID;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_8:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->subState++;
            entity->timer = 20;
            entity->ext.joint.pose = GOLEM_POSE_STAND;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_9:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND_SHAKE;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_10:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 4;
            entity->subState++;
            entity->ext.joint.pose = GOLEM_POSE_STAND;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_3:
    case GOLEM_PREVIEW_STARTUP_7:
    case GOLEM_PREVIEW_STARTUP_11:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 20;
            entity->subState++;
        }
        break;
    case GOLEM_PREVIEW_STARTUP_END:
        Golem_UpdateAllParts(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState = GOLEM_PREVIEW_POSE_2;
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        }
        break;
    case GOLEM_PREVIEW_IDLE:
        if ((s8)entity->ext.golemPreview.effects > 1)
        {
            entity->timer = delay[entity->ext.golem.variant];
            entity->subState = GOLEM_PREVIEW_POSE_2;
            entity->ext.joint.pose = GOLEM_POSE_STAND_RIGHT;
        }
        else
        {
            s32 r = RandomNumberGenerator() % 60;
            if (r == 0)
            {
                entity->subState++;
                Golem_SpawnIdleEffect(entity, 0, 0);
                entity->timer = r;
                entity->ext.golemPreview.effects++;
            }
        }
        break;
    case GOLEM_PREVIEW_IDLE_PAUSE:
        if ((u8)entity->timer++ > 59)
        {
            entity->subState = GOLEM_PREVIEW_IDLE;
            entity->timer = 0;
        }
        break;
    }
}

/* Move golem body part `index` 1/timer of the way to its pose: without a
 * swing (targetSwingAngle and swingAngle zero) toward the kind's offset (mirrored with the
 * entity), otherwise turn the swing angle swingAngle toward targetSwingAngle and hang the
 * part at distance linkLength from its anchor (part anchorYOrPartIndex, or the point
 * anchorXOrSentinel/anchorYOrPartIndex unless anchorXOrSentinel is 0x80000000). Parts 1, 3, 4, 5, 8 and 10
 * also turn toward their resting angle (cf. Stolas Stolas_InterpolateJoint). */
void Golem_UpdatePart(struct Entity *entity, s32 index)
{
    struct GolemPart *parts = entity->ext.golem.parts;
    const u8 *pose = sGolemPartPoses[entity->ext.joint.pose];
    const s32 *angles = sGolemPartAngles[entity->ext.joint.pose];
    s32 x, y, dx, dy;
    if (parts[index].targetSwingAngle == 0 && parts[index].swingAngle == 0)
    {
        struct GolemPart *part;
        if (entity->flipX)
            x = -((s8)pose[index * 2] * 0x10000);
        else
            x = (s8)pose[index * 2] * 0x10000;
        y = (s8)pose[index * 2 + 1] * 0x10000;
        part = &parts[index];
        dx = part->offsetX;
        x -= dx;
        dy = part->offsetY;
        y -= dy;
        dx += x / entity->timer;
        part->offsetX = dx;
        dy += y / entity->timer;
        part->offsetY = dy;
        if (index == 1 || index == 3 || index == 4 || index == 5 || index == 8 || index == 10)
        {
            s32 angle;
            if (index == 1)
                x = angles[0];
            else if (index == 3)
                x = angles[1];
            else if (index == 4)
                x = angles[2];
            else if (index == 5)
                x = angles[3];
            else if (index == 8)
                x = angles[4];
            else if (index == 10)
                x = angles[5];
            if (entity->flipX)
                x = 0x20000 - x;
            angle = parts[index].rotationAngle;
            x -= angle;
            angle += x / entity->timer;
            parts[index].rotationAngle = angle;
        }
    }
    else
    {
        struct GolemPart *part = ELEMENT_AT(parts, index);
        s32 swing;
        x = part->targetSwingAngle;
        swing = part->swingAngle;
        x -= swing;
        swing += x / entity->timer;
        part->swingAngle = swing;
        swing += 0x4000;
        x = Sin(swing);
        y = Sin(part->swingAngle);
        x = FixedMultiply(x, part->linkLength);
        y = FixedMultiply(y, part->linkLength);
        if (part->anchorXOrSentinel == (s32)0x80000000)
        {
            part->offsetX = parts[part->anchorYOrPartIndex].offsetX + x;
            part->offsetY = parts[part->anchorYOrPartIndex].offsetY + y;
        }
        else
        {
            part->offsetX = part->anchorXOrSentinel + x;
            part->offsetY = part->anchorYOrPartIndex + y;
        }
        if (index == 1 || index == 3 || index == 4 || index == 5 || index == 8 || index == 10)
        {
            s32 angle;
            if (index == 1)
                x = angles[0];
            else if (index == 3)
                x = angles[1];
            else if (index == 4)
                x = angles[2];
            else if (index == 5)
                x = angles[3];
            else if (index == 8)
                x = angles[4];
            else if (index == 10)
                x = angles[5];
            if (entity->flipX)
                x = 0x20000 - x;
            angle = parts[index].rotationAngle;
            x -= angle;
            angle += x / entity->timer;
            parts[index].rotationAngle = angle;
        }
    }
}

/**
 * @brief Face the direction given by Entity_IsTargetRight; when turning around
 * mirror the x offsets of all 11 parts and the angle rotationAngle of parts
 * 1, 3, 4, 5, 8 and 10.
 */
void Golem_FaceTarget(struct Entity *entity)
{
    s32 facing = entity->flipX;
    if (facing != Entity_IsTargetRight(entity))
    {
        struct GolemPart *base;
        s32 index;
        entity->flipX ^= 1;
        base = entity->ext.golem.parts;
        for (index = 0; index < 11; index++)
        {
            base[index].offsetX = -base[index].offsetX;
            if (index == 1 || index == 3 || index == 4 || index == 5 || index == 8 || index == 10)
                base[index].rotationAngle = 0x20000 - base[index].rotationAngle;
        }
    }
}

/**
 * @brief Hang part partIndex from part anchorIndex: store the parent,
 * the distance (length, or measured when 0), the angle to the parent + 0x10000
 * (swingAngle) and the swing base targetSwingAngle from angleSpec (mirrored when facing
 * right); a angleSpec above 0xFFFF is an absolute angle, also
 * copied to swingAngle.
 */
void Golem_AttachPart(struct Entity *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length)
{
    struct GolemPart *parts = entity->ext.golem.parts;
    struct GolemPart *part = ELEMENT_AT(parts, partIndex);
    s32 dx;
    s32 dy;
    s32 baseAngle;
    s32 angle;
    struct GolemPart *anglePart;

    part->anchorXOrSentinel = 0x80000000;
    part->anchorYOrPartIndex = anchorIndex;
    if (length != 0)
    {
        part->linkLength = length;
    }
    else
    {
        dx = parts[anchorIndex].offsetX - part->offsetX;
        dy = parts[anchorIndex].offsetY - part->offsetY;
        dx = FixedMultiply(dx, dx);
        dy = FixedMultiply(dy, dy);
        part->linkLength = (u32)(Sqrt(dx + dy) << 16) >> 8;
    }
    dx = parts[partIndex].offsetX - parts[anchorIndex].offsetX;
    dy = parts[partIndex].offsetY - parts[anchorIndex].offsetY;
    angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));
    anglePart = ELEMENT_AT(parts, partIndex);
    anglePart->swingAngle = baseAngle = (u16)angle + ANGLE_360;
    if (angleSpec > 0xFFFF)
    {
        struct GolemPart *absolutePart;

        if (entity->flipX)
            anglePart->targetSwingAngle = 0x28000 - angleSpec;
        else
            anglePart->targetSwingAngle = angleSpec;
        absolutePart = ELEMENT_AT(parts, partIndex);
        absolutePart->swingAngle = absolutePart->targetSwingAngle;
    }
    else if (entity->flipX)
    {
        anglePart->targetSwingAngle = baseAngle - angleSpec;
    }
    else
    {
        anglePart->targetSwingAngle = baseAngle + angleSpec;
    }
}

/**
 * @brief Load the golem graphics (enemy 0x50 uses its own set) and palette
 * variant 0..3 for enemy IDs 0x35, 0x65, 0x22 and 0x50; attach the sprite set.
 * Return 0 when no graphics slot is free, else 1.
 */
u8 Golem_LoadGraphics(struct Entity *entity)
{
    s32 graphics;
    if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
        graphics = ObjGfx_LoadResource(sGolemGfxEnemy50, 0);
    else
        graphics = ObjGfx_LoadResource(sGolemGfx, 0);
    if (graphics < 0)
        return 0;
    if (entity->enemyId == ENEMY_ID_GOLEM)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGolemPalette, 0);
    else if (entity->enemyId == ENEMY_ID_IRON_GOLEM)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGolemPalette, 1);
    else if (entity->enemyId == ENEMY_ID_WOODEN_GOLEM)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGolemPalette, 2);
    else if (entity->enemyId == ENEMY_ID_FLESH_GOLEM)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGolemPalette, 3);
    Sprite_Attach(entity, sGolemSpriteSheet, graphics, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, song 0x71, set palette,
 * timer 0x4a, GOLEM_STATE_DEATH). Same template as WingedSkeleton_OnHit.
 */
void Golem_OnDamaged(struct Entity *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, (struct Entity *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    entity->hp = Hp_Subtract(entity->hp, damage);
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x71);
        entity->palette = entity->basePalette;
        entity->timer = 0x4A;
        entity->state = GOLEM_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Contact callback of a golem segment: Player_ApplyContactDamage with
 * the segment's attack value at its position; HIT_REACTION_KNOCKBACK, or in the parent's
 * attack mode attackPhase == 1 HIT_REACTION_LAUNCH with a knockback velocity. The call after
 * the mode switch applies the damage again in every mode (kept).
 */
void GolemSegment_DamagePlayerOnContact(struct Entity *entity)
{
    struct Entity *parent = entity->ext.jointPart.owner;
    struct PlayerContactDamage effect;
    effect.attack = entity->attack;
    effect.attributes = 0;
    effect.unused = 0;
    effect.reaction = HIT_REACTION_KNOCKBACK;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    switch (parent->ext.golem.attackPhase)
    {
    case 0:
        effect.reaction = HIT_REACTION_KNOCKBACK;
        Player_ApplyContactDamage(&effect);
        break;
    case 1:
    {
        s32 vx;
        effect.reaction = HIT_REACTION_LAUNCH;
        Player_ApplyContactDamage(&effect);
        vx = -0x30000;
        if (gEwramData->playerState.player->posX.whole > entity->posX.whole)
            vx = -vx;
        Player_SetKnockbackVelocity(vx, -0x60000);
        break;
    }
    }
    Player_ApplyContactDamage(&effect);
}

/* Golem part update: follows its skeleton joint, maintains collision,
 * then falls and spins after the parent enters GOLEM_STATE_DEATH. */

#define ANGLE(e) ((e)->velX.whole)
/* parts 0-5 and 7-10 have an affine sprite */
#define HAS_AFFINE(i) (((i) >= 0 && (i) <= 5) || (i) == 7 || (i) == 8 || (i) == 9 || (i) == 10)

/* Body segment of a golem (the owner's parts holds 0x20-byte entries): follow
 * the owner's part ext.jointPart.index, turn towards part ext.jointPart.anchor
 * (or take the part's angle),
 * hurt the player with a box at the rotated end when the owner's mask
 * hurtMask has the part's bit; when the owner dies, fall spinning and blink
 * out. */
void GolemSegment_Update(struct Entity *entity)
{
    struct HitResult result;
    struct HitBoxBytes box;
    struct Entity *owner = entity->ext.jointPart.owner;
    s32 dx, dy;

    if (entity->state == GOLEM_SEGMENT_STATE_ATTACHED)
    {
        struct GolemPart *parts;

        if (owner != NULL && owner->updateFunc != NULL
            && owner->enemyId == entity->enemyId)
        {
            parts = owner->ext.golem.parts;
            entity->palette = owner->palette;
            entity->flipX = owner->flipX;
            entity->timer++;
            entity->posX.whole = owner->posX.whole + parts[entity->ext.jointPart.index].offsetX;
            entity->posY.whole = owner->posY.whole + parts[entity->ext.jointPart.index].offsetY;

            if (entity->ext.jointPart.index == 0 || entity->ext.jointPart.index == 2 || entity->ext.jointPart.index == 7 || entity->ext.jointPart.index == 9)
            {
                if (owner->state != GOLEM_STATE_MOVEMENT || owner->subState < GOLEM_MOVEMENT_STARTUP)
                {
                    dx = parts[entity->ext.jointPart.anchor].offsetX;
                    dx -= parts[entity->ext.jointPart.index].offsetX;
                    dy = parts[entity->ext.jointPart.anchor].offsetY;
                    dy -= parts[entity->ext.jointPart.index].offsetY;
                    ANGLE(entity) = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy)) - 0x4000;
                }
                else
                    /* This branch implies owner GOLEM_STATE_MOVEMENT; reuse that known zero. */
                    ANGLE(entity) = 0;
            }
            else if (entity->ext.jointPart.index == 1 || entity->ext.jointPart.index == 3 || entity->ext.jointPart.index == 4 || entity->ext.jointPart.index == 5 || entity->ext.jointPart.index == 8 || entity->ext.jointPart.index == 10)
                ANGLE(entity) = parts[entity->ext.jointPart.index].rotationAngle;
            if (owner->state == GOLEM_STATE_DEATH)
            {
                s32 delay;
                entity->state = GOLEM_SEGMENT_STATE_DEATH;
                entity->subState = 0;
                entity->ext.golemSegment.spin = (RandomNumberGenerator() & 0xFF) - 0x80;
                entity->ext.golemSegment.fallAngle = ANGLE(entity);
                entity->accelX.whole = 0;
                entity->accelY.whole = 0x1000;
                ANGLE(entity) = 0;
                entity->velY.whole = 0;
                delay = RandomNumberGenerator() & 3;
                entity->timer = delay + 70;
                if (entity->ext.jointPart.index == 3 || entity->ext.jointPart.index == 10)
                    entity->timer = delay + 50;
                else if (entity->ext.jointPart.index == 2 || entity->ext.jointPart.index == 9)
                    entity->timer = delay + 60;
                return;
            }
            if ((owner->ext.joint.hurtMask >> entity->ext.jointPart.index) & 1)
            {
                dx = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180);
                dy = Cos(parts[entity->ext.jointPart.index].rotationAngle);
                if (entity->flipX)
                    box.x = -(Q16_TO_INT(dx << 4) + 4);
                else
                    box.x = Q16_TO_INT(dx << 4) - 4;
                box.y = Q16_TO_INT(dy << 4) - 4;
                box.w = 8;
                box.h = 8;
                HitBox_SetAttack(entity, &box);
                HitBox_SetBody(entity, &box);
                entity->hit.flags &= ~HIT_NO_DAMAGE;
                entity->hit.flags &= ~HIT_NO_ATTACK;
                Hit_CheckWithPlayerSharedHistory(&result, entity, owner);
            }
            else
            {
                entity->hit.flags |= HIT_NO_DAMAGE;
                entity->hit.flags |= HIT_NO_ATTACK;
            }
            if (HAS_AFFINE(entity->ext.jointPart.index))
                ObjAffine_Set(ANGLE(entity), 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
            return;
        }
        if (HAS_AFFINE(entity->ext.jointPart.index))
            ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    if (entity->subState == 0)
    {
        entity->subState++;
        entity->scrollWithBg = 1;
    }
    if (entity->timer <= 49)
    {
        EntityAccelerateAndMove(entity, 0x70000);
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        entity->ext.golemSegment.fallAngle += entity->ext.golemSegment.spin;
    }
    if (HAS_AFFINE(entity->ext.jointPart.index))
        ObjAffine_Set(entity->ext.golemSegment.fallAngle, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
    if ((s8)--entity->timer <= 0)
    {
        if (HAS_AFFINE(entity->ext.jointPart.index))
            ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/* Throw a piece of debris from the owner at (x, y) with (vx, vy): it hurts
 * the player (box HITBOX(-4, -4, 8, 8)) and can be destroyed
 * (GolemDebris_DamagePlayerOnContact / GolemDebris_OnKilled). */
void Golem_ThrowDebris(struct Entity *owner, s32 x, s32 y, s32 vx, s32 vy)
{
    struct SpriteBox box = { -4, -4, 8, 8 };
    struct Entity *debris = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, GolemDebris_Update);
    s32 graphics;

    if (debris == NULL)
        return;
    graphics = ObjGfx_Find(sCommonObjectGfx);
    if (graphics < 0)
    {
        EntityDelete(debris);
        return;
    }
    Sprite_Attach(debris, sCommonObjectSpriteSheet, graphics, 6);
    debris->animFrame = 0x42;
    debris->drawFunc = Sprite_DrawEntity;
    Hit_Enable(debris, 10, GolemDebris_DamagePlayerOnContact, GolemDebris_OnKilled);
    HitBox_SetAttack(debris, &box);
    HitBox_SetBody(debris, &box);
    debris->hit.flags &= ~HIT_NO_DAMAGE;
    debris->hit.flags &= ~HIT_NO_ATTACK;
    debris->scrollWithBg = 1;
    debris->spriteLayer = owner->spriteLayer;
    ENTITY_OWNER(debris) = owner;
    debris->posX.whole = x;
    debris->posY.whole = y;
    debris->velX.whole = vx;
    debris->velY.whole = vy;
    debris->accelY.whole = Q16(0.125);
    debris->flipX = owner->flipX;
    debris->attack = owner->attack;
}

/* Debris: fall; on hitting floor/ceiling (bits 2/3) bounce up
 * and break into one piece, on walls (bits 0/1) bounce back and break
 * into two; vanish off screen. */
void GolemDebris_Update(struct Entity *entity)
{
    struct HitResult result;
    struct Entity *owner = ENTITY_OWNER(entity);
    s32 hit, vx, vy;

    if (entity->state != 0)
        return;
    hit = Entity_MoveWithCollisionDefault(entity, 0x10000, -0x40000);
    if (EntityIsOutsideScreen(entity, 1))
    {
        EntityDelete(entity);
        return;
    }
    if (hit & 0xC)
    {
        entity->velY.whole = -(entity->velY.whole < 0 ? -entity->velY.whole : entity->velY.whole);
        Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole, entity->velY.whole, entity->spriteLayer, 2);
        EntityDelete(entity);
        return;
    }
    if (hit & 3)
    {
        entity->velX.whole = (entity->velX.whole >> 2) - entity->velX.whole;
        vx = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
        vy = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
        Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + vx, entity->velY.whole + vy, entity->spriteLayer, 1);
        vx = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
        vy = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
        Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + vx, entity->velY.whole + vy, entity->spriteLayer, 0);
        EntityDelete(entity);
        return;
    }
    Hit_CheckWithPlayerSharedHistory(&result, entity, owner);
}

/**
 * @brief Same as Enemy_DamagePlayerOnContact.
 */
void GolemDebris_DamagePlayerOnContact(struct Entity *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, HIT_REACTION_FLINCH);
}

/**
 * @brief Killed: HitEffect_Spawn at the position, two
 * Effect_SpawnFallingPiece pieces with the velocity +- 1 px random per axis,
 * then delete.
 */
void GolemDebris_OnKilled(struct Entity *entity, s32 attacker, u16 *hit)
{
    s32 jitterX;
    s32 jitterY;

    Player_CalculateAttackPower(hit[2]);
    HitEffect_Spawn((s16)entity->posX.split.pixel, (s16)entity->posY.split.pixel, 0);
    jitterX = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    jitterY = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + jitterX,
        entity->velY.whole + jitterY, entity->spriteLayer, 0);
    jitterX = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    jitterY = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + jitterX,
        entity->velY.whole + jitterY, entity->spriteLayer, 0);
    EntityDelete(entity);
}

/* Unless timer is 0, run Golem_UpdatePart on parts 0..10. */
void Golem_UpdateAllParts(struct Entity *entity)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i <= 10; i++)
            Golem_UpdatePart(entity, i);
    }
}

/**
 * @brief Like GreatArmor_UpdateParts, but 11 parts.
 */
void Golem_UpdateParts(struct Entity *entity, s8 *order)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i < 11; i++)
            Golem_UpdatePart(entity, order[i]);
    }
}

/* Clear targetSwingAngle and swingAngle of part partIndex (like
 * GreatArmor_ResetPartAngles). */
void Golem_ResetPartAngles(struct Entity *entity, s32 partIndex)
{
    struct GolemPart *parts = entity->ext.golem.parts;

    parts[partIndex].targetSwingAngle = 0;
    parts[partIndex].swingAngle = 0;
}

/* Pass a hit on to the parent entity owner (Golem_OnDamaged). */
void GolemSegment_OnHit(struct Entity *entity, s32 attacker, u16 *hit)
{
    Golem_OnDamaged(entity->ext.jointPart.owner, attacker, hit);
}

/**
 * @brief Create the animation-0 effect at the owner-relative offset,
 * using Flesh Golem graphics and the owner palette/facing. Called
 * from the Flesh Golem idle and bestiary sequences.
 */
void Golem_SpawnIdleEffect(struct Entity *owner, s32 x, s32 y)
{
    struct Entity *debris = Entity_CreateObject(GolemIdleEffect_Update);

    if (debris != NULL)
    {
        s32 graphics;

        debris->posX.whole = owner->posX.whole + x;
        debris->posY.whole = owner->posY.whole + y;
        debris->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sGolemGfxEnemy50);
        Sprite_Attach(debris, sGolemSpriteSheet, graphics, owner->basePalette);
        Anim_StartIndexed(debris, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        Anim_Update(debris);
        debris->flipX = owner->flipX;
        debris->scrollWithBg = 1;
        debris->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Advance the idle effect animation and remove it on completion.
 */
void GolemIdleEffect_Update(struct Entity *entity)
{
    Anim_Update(entity);
    if (entity->animDone)
        EntityDelete(entity);
}

/**
 * @brief Apply stored root contact damage with effect type 0 and flags 0
 * through the existing static inline helper.
 */
void Golem_DamagePlayerOnContact(struct Entity *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, HIT_REACTION_FLINCH);
}

/**
 * @brief Iron Golem update: same as Golem.
 */
void EnemyIronGolemUpdate(struct Entity *entity)
{
    EnemyGolemUpdate(entity);
}

/**
 * @brief Iron Golem create: same as Golem.
 */
void EnemyIronGolemCreate(struct Entity *entity)
{
    EnemyGolemCreate(entity);
}

/**
 * @brief Wooden Golem update: same as Golem.
 */
void EnemyWoodenGolemUpdate(struct Entity *entity)
{
    EnemyGolemUpdate(entity);
}

/**
 * @brief Wooden Golem create: same as Golem.
 */
void EnemyWoodenGolemCreate(struct Entity *entity)
{
    EnemyGolemCreate(entity);
}

/**
 * @brief Flesh Golem update: same as Golem.
 */
void EnemyFleshGolemUpdate(struct Entity *entity)
{
    EnemyGolemUpdate(entity);
}

/**
 * @brief Flesh Golem create: same as Golem.
 */
void EnemyFleshGolemCreate(struct Entity *entity)
{
    EnemyGolemCreate(entity);
}
