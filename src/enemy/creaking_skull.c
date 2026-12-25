/*
 * Creaking Skull (enemy): body, joints, parts, guided effect and projectiles;
 * at the end the Giant Skeleton entry points (same original unit).
 * One translation unit for the consecutive ROM range of its code; the
 * functions keep their ROM order.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include <string.h>
#include "syscalls.h"
#include "boss_defeat.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "map_flags.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "player_level.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "damage_numbers.h"
#include "music.h"
#include "entity_hit.h"
#include "entity_motion.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"
#include "constants/joint_poses.h"
#include "constants/game_state_flags.h"
#include "macros.h"

void CreakingSkull_UpdateMovement(struct Entity *entity);
void CreakingSkull_UpdateAttack(struct Entity *entity);
void CreakingSkull_UpdateBestiaryPreview(struct Entity *entity);

u8 CreakingSkull_LoadGraphics(struct Entity *entity);
void CreakingSkullPart_Update(struct Entity *entity);
void CreakingSkull_OnContact(struct Entity *entity);
void CreakingSkullPart_OnHit(struct Entity *entity, s32 attacker, u16 *hit);
void CreakingSkull_DamagePlayerOnContact(struct Entity *entity);
void CreakingSkull_OnHit(struct Entity *entity, s32 attacker, u16 *hit);
void CreakingSkull_AttachJointSetAngle(struct Entity *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length);
void CreakingSkull_InterpolateJointsInOrder(struct Entity *entity, s8 *order);
void CreakingSkull_FaceTarget(struct Entity *entity);
void CreakingSkull_SaveJointPositions(struct Entity *entity);
void CreakingSkull_RestoreJointPositions(struct Entity *entity);
void CreakingSkull_AttachJoint(struct Entity *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length);
void CreakingSkull_SpawnGuidedEffect(struct Entity *entity, s32 lateTargetX, s32 lateTargetY, s32 earlyTargetX, s32 earlyTargetY, s32 x, s32 y);
void CreakingSkull_SpawnProjectile(struct Entity *owner, s32 x, s32 y, s32 vx, s32 vy);
void CreakingSkullProjectile_Update(struct Entity *);
void CreakingSkullProjectile_DamagePlayerOnContact(struct Entity *);
void CreakingSkullProjectile_OnHit(struct Entity *);

/* States of CreakingSkull (entity->state), named after the update function the dispatcher calls. */
enum {
    CREAKING_SKULL_STATE_MOVEMENT = 0,
    CREAKING_SKULL_STATE_ATTACK = 1,
    CREAKING_SKULL_STATE_DEATH = 2,
    CREAKING_SKULL_STATE_BESTIARY_PREVIEW = 3,
};

/* entity->subState of CreakingSkull_UpdateAttack */
enum {
    CREAKING_SKULL_ATTACK_SMASH = 0,
    CREAKING_SKULL_ATTACK_SMASH_A_LIFT = 1,
    CREAKING_SKULL_ATTACK_SMASH_A_WAIT = 2,
    CREAKING_SKULL_ATTACK_SMASH_A_SWING = 3,
    CREAKING_SKULL_ATTACK_SMASH_A_HIT = 4,
    CREAKING_SKULL_ATTACK_SMASH_A_DRAG = 5,
    CREAKING_SKULL_ATTACK_SMASH_A_HOLD = 6,
    CREAKING_SKULL_ATTACK_SMASH_A_RETURN = 7,
    CREAKING_SKULL_ATTACK_SMASH_A_SETTLE = 8,
    CREAKING_SKULL_ATTACK_SMASH_A_RECOVER = 9,
    CREAKING_SKULL_ATTACK_SMASH_B_LIFT = 11,
    CREAKING_SKULL_ATTACK_SMASH_B_WAIT = 12,
    CREAKING_SKULL_ATTACK_SMASH_B_SWING = 13,
    CREAKING_SKULL_ATTACK_SMASH_B_HIT = 14,
    CREAKING_SKULL_ATTACK_SMASH_B_DRAG = 15,
    CREAKING_SKULL_ATTACK_SMASH_B_HOLD = 16,
    CREAKING_SKULL_ATTACK_SMASH_B_RETURN = 17,
    CREAKING_SKULL_ATTACK_SMASH_B_SETTLE = 18,
    CREAKING_SKULL_ATTACK_SMASH_B_RECOVER = 19,
    CREAKING_SKULL_ATTACK_SPIT = 20,
    CREAKING_SKULL_ATTACK_SPIT_A_LIFT = 21,
    CREAKING_SKULL_ATTACK_SPIT_A_BONES = 22,
    CREAKING_SKULL_ATTACK_SPIT_A_CLOSE = 23,
    CREAKING_SKULL_ATTACK_SPIT_A_BREATH = 24,
    CREAKING_SKULL_ATTACK_SPIT_A_HOLD = 25,
    CREAKING_SKULL_ATTACK_SPIT_A_RETURN = 26,
    CREAKING_SKULL_ATTACK_SPIT_A_RECOVER = 27,
    CREAKING_SKULL_ATTACK_SPIT_B_LIFT = 31,
    CREAKING_SKULL_ATTACK_SPIT_B_BONES = 32,
    CREAKING_SKULL_ATTACK_SPIT_B_CLOSE = 33,
    CREAKING_SKULL_ATTACK_SPIT_B_BREATH = 34,
    CREAKING_SKULL_ATTACK_SPIT_B_HOLD = 35,
    CREAKING_SKULL_ATTACK_SPIT_B_RETURN = 36,
    CREAKING_SKULL_ATTACK_SPIT_B_RECOVER = 37,
};

/* Steps of CreakingSkull_UpdateMovement. */
enum {
    CREAKING_SKULL_MOVE_START = 0,
    CREAKING_SKULL_MOVE_WALK_RIGHT_LIFT = 1,
    CREAKING_SKULL_MOVE_WALK_RIGHT_LAND = 2,
    CREAKING_SKULL_MOVE_WALK_RIGHT_STAND = 3,
    CREAKING_SKULL_MOVE_WALK_LEFT_STEP = 4,
    CREAKING_SKULL_MOVE_WALK_LEFT_LAND = 5,
    CREAKING_SKULL_MOVE_WALK_LEFT_STAND = 6,
    CREAKING_SKULL_MOVE_BACK_LEFT_STEP = 7,
    CREAKING_SKULL_MOVE_BACK_LEFT_LAND = 8,
    CREAKING_SKULL_MOVE_BACK_LEFT_STAND = 9,
    CREAKING_SKULL_MOVE_BACK_RIGHT_LIFT = 10,
    CREAKING_SKULL_MOVE_BACK_RIGHT_LAND = 11,
    CREAKING_SKULL_MOVE_BACK_RIGHT_STAND = 12,
    CREAKING_SKULL_MOVE_PREVIEW_START = 20,
    CREAKING_SKULL_MOVE_PREVIEW_1 = 21,
    CREAKING_SKULL_MOVE_PREVIEW_2 = 22,
    CREAKING_SKULL_MOVE_PREVIEW_3 = 23,
    CREAKING_SKULL_MOVE_PREVIEW_4 = 24,
};

/* entity->subState of CreakingSkull_UpdateBestiaryPreview */
enum {
    CREAKING_SKULL_PREVIEW_START = 0,
    CREAKING_SKULL_PREVIEW_POSE_1 = 20,
    CREAKING_SKULL_PREVIEW_POSE_2 = 21,
    CREAKING_SKULL_PREVIEW_POSE_3 = 22,
    CREAKING_SKULL_PREVIEW_POSE_4 = 23,
    CREAKING_SKULL_PREVIEW_RESET = 24,
};

/* States of CreakingSkullPart (entity->state). */
enum {
    CREAKING_SKULL_PART_STATE_ATTACHED = 0,
    CREAKING_SKULL_PART_STATE_FALL = 1,
    CREAKING_SKULL_PART_STATE_SCATTER = 2,
};

/* States of CreakingSkullProjectile (entity->state). */
enum {
    CREAKING_SKULL_PROJECTILE_STATE_FLY = 0,
    CREAKING_SKULL_PROJECTILE_STATE_BURST = 1,
};

/**
 * @brief Creaking Skull update (as EnemyGreatArmorUpdate): clears
 * unusedFlag, skipped off screen unless dying; CREAKING_SKULL_STATE_MOVEMENT / _ATTACK
 * (CreakingSkull_UpdateMovement / CreakingSkull_UpdateAttack), 2 dying frees
 * the parts (Heap_Free) when done, 3 CreakingSkull_UpdateBestiaryPreview; the
 * hit box (0x2C wide) follows part 5 of the 13 parts (mirrored by flipX).
 */
void EnemyCreakingSkullUpdate(struct Entity *entity)
{
    struct HitResult results[3];
    struct HitBoxBits box;
    s32 *parts; /* EntityJointPart viewed as 12 words (needed for the addressing) */

    entity->ext.creakingSkull.unusedFlag = 0;
    if (entity->state != CREAKING_SKULL_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 6))
            return;
        if (Entity_IsNearScreen(entity))
            Player_TrackEntity(entity);
        if (entity->state != CREAKING_SKULL_STATE_DEATH)
            Enemy_UpdateHitFlash(entity);
    }
    if (!Entity_IsTimeStopped(entity) || entity->state == CREAKING_SKULL_STATE_DEATH)
    {
        switch (entity->state)
        {
        case CREAKING_SKULL_STATE_MOVEMENT:
            CreakingSkull_UpdateMovement(entity);
            break;
        case CREAKING_SKULL_STATE_ATTACK:
            CreakingSkull_UpdateAttack(entity);
            break;
        case CREAKING_SKULL_STATE_DEATH:
            if ((s8)--entity->timer <= 0)
                entity->deleteRequested = 1;
            if (entity->deleteRequested && entity->ext.joint.parts != NULL)
                Heap_Free(entity->ext.joint.parts);
            return;
        case CREAKING_SKULL_STATE_BESTIARY_PREVIEW:
            CreakingSkull_UpdateBestiaryPreview(entity);
            return;
        }
    }
    parts = (s32 *)entity->ext.joint.parts;
    if (entity->flipX)
        box.x = -Q16_TO_INT(parts[5 * 12 + 0]) - 0x14;
    else
        box.x = Q16_TO_INT(parts[5 * 12 + 0]) - 0x14;
    box.y = Q16_TO_INT(parts[5 * 12 + 1]) - 0x14;
    box.w = 0x2C;
    box.h = box.y < 0 ? -box.y : box.y;
    HitBox_SetAttack(entity, &box);
    HitBox_SetBody(entity, &box);
    Enemy_CheckHitPlayer(entity);
}

/* Creaking Skull create: allocates the 13-joint skeleton and one part entity
 * per joint. */

void EnemyCreakingSkullCreate(struct Entity *entity)
{
    u8 frames0[13];
    u8 frames1[13];
    u8 anchors[13];
    s8 order[13];
    s8 chain[13];
    s32 i;
    s32 index;
    struct Entity *part;
    struct EntityJointPart *parts;
    const u8 *pose;
    const s32 *angles;
    u8 *frames;
    struct EwramData *ew = gEwramData;

    memcpy(frames0, sCreakingSkullFrames0, sizeof(frames0));
    memcpy(frames1, sCreakingSkullFrames0, sizeof(frames1));
    memcpy(anchors, sCreakingSkullAnchors, sizeof(anchors));
    memcpy(order, sCreakingSkullOrder, sizeof(order));
    memcpy(chain, sCreakingSkullChain, sizeof(chain));

    if (entity->spawnParam0 != 0 && !gEwramData->gameState.bossRushMode && (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_CREAKING_SKULL))
    {
        EntityDelete(entity);
        return;
    }
    if (!CreakingSkull_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.joint.parts = Heap_Alloc(0x9C);
    if (entity->ext.joint.parts == NULL)
    {
        EntityDelete(entity);
        return;
    }
    entity->hidden = 1;
    entity->flipX = 0;
    entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_0;
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bossRushMode)
    {
        entity->hp += 1000;
        entity->attack += 20;
    }
    frames = frames0;
    parts = entity->ext.joint.parts;
    for (i = 0; i <= 12; i++)
    {
        index = order[i];
        part = Entity_CreateObject(CreakingSkullPart_Update);
        if (part != NULL)
        {
            part->spriteLayer = entity->spriteLayer;
            Sprite_Attach(part, sCreakingSkullSpriteSheet, ObjGfx_LoadResource(sCreakingSkullGfx, 0), entity->basePalette);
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
            part->animFrame = frames[index];
            if ((u32)index <= 2 || index == 8 || index == 11)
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
                Hit_Enable(part, 8, CreakingSkull_OnContact, CreakingSkullPart_OnHit);
            *(struct Entity **)parts[index].pad_2C = part;
        }
        else
        {
            Heap_Free(entity->ext.joint.parts);
            EntityDelete(entity);
            return;
        }
    }
    parts = entity->ext.joint.parts;
    pose = sCreakingSkullPartPoses[entity->ext.joint.pose];
    angles = sCreakingSkullPartAngles[entity->ext.joint.pose];
    for (index = 0; index <= 12; index++)
    {
        parts[index].offsetX = (s8)pose[index * 2] << 16;
        parts[index].offsetY = (s8)pose[index * 2 + 1] << 16;
        if (index == 2)
            parts[2].rotationAngle = angles[0];
        else
            parts[index].rotationAngle = ANGLE_360;
    }
    entity->timer = 1;
    CreakingSkull_AttachJointSetAngle(entity, 12, 11, -0x4000, 0x1F0000);
    CreakingSkull_AttachJointSetAngle(entity, 1, 0, -0x800, 0x1E0000);
    CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x6000, 0x1C0000);
    CreakingSkull_InterpolateJointsInOrder(entity, chain);
    CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0, 0x1F0000);
    CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0, 0x1E0000);
    CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0, 0x1C0000);
    entity->timer = 1;
    CreakingSkull_InterpolateJointsInOrder(entity, chain);
    if ((u8)(gEwramData->gameState.bestiaryPreview))
    {
        entity->state = CREAKING_SKULL_STATE_BESTIARY_PREVIEW;
        entity->subState = CREAKING_SKULL_PREVIEW_POSE_1;
        entity->timer = 0;
        return;
    }
    Hit_Enable(entity, 8, CreakingSkull_DamagePlayerOnContact, CreakingSkull_OnHit);
    CreakingSkull_FaceTarget(entity);
    Entity_SnapToGround(entity);
    entity->state = CREAKING_SKULL_STATE_MOVEMENT;
    entity->subState = CREAKING_SKULL_MOVE_PREVIEW_START;
    entity->ext.joint.hurtMask = 0x106;
    switch (entity->enemyId)
    {
    case ENEMY_ID_CREAKING_SKULL:
        entity->ext.creakingSkull.variant = 0;
        break;
    case ENEMY_ID_GIANT_SKELETON:
        entity->ext.creakingSkull.variant = 1;
        break;
    }
    if (entity->spawnParam0 != 0)
    {
        Player_SetSelectedTarget(entity);
        gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
        Music_SetCurrent(MUS_FORMIDABLE_FOE);
    }
}

/* Creaking Skull movement: alternating strides, pauses, and attack selection. */
#define SUBSTATE entity->subState
#define STAGE entity->stage
#define TIMER entity->timer
#define JOINT_POSE entity->ext.joint.pose
#define ARMS(A) \
    CreakingSkull_AttachJointSetAngle(entity, 1, 0, A, 0x1E0000); \
    CreakingSkull_AttachJointSetAngle(entity, 2, 1, A, 0x1C0000);
#define POSE(A, B) \
    CreakingSkull_AttachJointSetAngle(entity, 12, 11, A, 0x1F0000); \
    ARMS(B)
#define GRAVITY() \
    entity->velY.whole = Q16(1); \
    entity->accelY.whole = 0x2800;
#define SPEED() \
    if (entity->flipX) \
        entity->velX.whole = 0x190000 / (TIMER * 2 - 4); \
    else \
        entity->velX.whole = -0x190000 / (TIMER * 2 - 4);
#define UPDATE() CreakingSkull_InterpolateJointsInOrder(entity, chain);
#define FALL() Entity_MoveWithCollisionDefault(entity, 0x10000, -0x300000);
#define DISTANCE() \
    distance = (s16)Target_GetPixelX(entity) - (s16)entity->posX.split.pixel; \
    if (distance < 0) \
        distance = -distance;
#define TERRAIN() Tile_Classify(camera->xPos.split.pixel + entity->posX.split.pixel + offset, camera->yPos.split.pixel + entity->posY.split.pixel)
/* The extra RNG call is present in the ROM even though its result is unused.
 * The debris offset and velocities are function-level variables (offset, vx, vy). */
#define DEBRIS(REVERSE) \
    if (!(TIMER & 15)) \
    { \
        s32 zero; \
        if (entity->flipX) \
        { \
            offset = -0x230000; \
            if (REVERSE) \
                vx = -0x4000 - (RandomNumberGenerator() & 0x3FFF); \
            else \
                vx = (RandomNumberGenerator() & 0x3FFF) + 0x4000; \
        } \
        else \
        { \
            offset = 0x230000; \
            if (REVERSE) \
                vx = (RandomNumberGenerator() & 0x3FFF) + 0x4000; \
            else \
                vx = -0x4000 - (RandomNumberGenerator() & 0x3FFF); \
        } \
        vy = -0x4000 - (RandomNumberGenerator() & 0x3FFF); \
        RandomNumberGenerator(); \
        zero = 0; \
        Effect_SpawnParticleWithDamping(entity->posX.whole + offset, entity->posY.whole, vx, vy, entity->spriteLayer - 1, zero, 0x10, 0xF, 6); \
    } \
    if (!(TIMER & 7)) \
    { \
        if (TIMER & 8) \
            PlaySong(0x118); \
        else if ((RandomNumberGenerator() & 0x7F) <= 0x3F) \
            PlaySong(0x118); \
    }
#define BACKWARD_POSE() \
    SPEED() \
    entity->velX.whole = -entity->velX.whole; \
    SUBSTATE = CREAKING_SKULL_MOVE_BACK_RIGHT_LIFT; \
    JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_START; \
    entity->ext.creakingSkull.poseDelay = TIMER >> 1; \
    POSE(0x1000, 0x1800)
#define BACKWARD_EXISTING() \
    BACKWARD_POSE() \
    GRAVITY()
#define BACKWARD() \
    TIMER = times0[entity->ext.creakingSkull.variant]; \
    BACKWARD_EXISTING()
#define STOP() \
    TIMER = times0[entity->ext.creakingSkull.variant]; \
    entity->velX.whole = 0; \
    SUBSTATE = CREAKING_SKULL_MOVE_BACK_LEFT_STEP; \
    JOINT_POSE = CREAKING_SKULL_POSE_STEP_MID; \
    POSE(-0x1000, 0x800) \
    GRAVITY()
#define FORWARD() \
    TIMER = times0[entity->ext.creakingSkull.variant]; \
    SUBSTATE = CREAKING_SKULL_MOVE_WALK_RIGHT_LIFT; \
    JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_START; \
    entity->ext.creakingSkull.poseDelay = TIMER >> 1; \
    POSE(-0x1000, 0x1800) \
    SPEED()
#define PROBES(BLOCKED) \
    if (entity->flipX) \
        offset = 50; \
    else \
        offset = -50; \
    DISTANCE() \
    if (distance <= 49 || TERRAIN()) \
    { \
        if (entity->flipX) \
            offset = -50; \
        else \
            offset = 50; \
        if (!TERRAIN()) \
        { \
            BLOCKED \
        } \
    } \
    GRAVITY()
#define ATTACK(S) \
    entity->state = CREAKING_SKULL_STATE_ATTACK; \
    SUBSTATE = S;
/**
 * @brief Movement state (0): coordinate joint poses for strides, pauses,
 * turns and attack selection. Shared with Giant Skeleton; retain the
 * unused stack copy, extra RNG call and macro/temporary structure.
 */
void CreakingSkull_UpdateMovement(struct Entity *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    u8 times0[2], times1[2], times2[2], times3[2];
    s8 chain[13];
    u8 unused[2];
    s32 distance, offset, direction;
    s32 vx, vy;
    memcpy(times0, sCreakingSkullTimes0, 2);
    memcpy(times1, sCreakingSkullTimes1, 2);
    memcpy(times2, sCreakingSkullTimes2, 2);
    memcpy(times3, sCreakingSkullPhaseTimes, 2);
    memcpy(chain, sCreakingSkullChain, 13);
    /* Retain the original unused stack copy. */
    memcpy(unused, sCreakingSkullPhaseTimes, 2);
    switch (SUBSTATE)
    {
    case CREAKING_SKULL_MOVE_START:
        CreakingSkull_FaceTarget(entity);
        if (Target_IsNearEntity(entity, 200, 160) || Enemy_IsDamaged(entity))
        {
            SUBSTATE = CREAKING_SKULL_MOVE_WALK_RIGHT_LAND;
            STAGE = 0;
            TIMER = times0[entity->ext.creakingSkull.variant];
            JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, -0x1000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, -0x800, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, -0x1000, 0x1C0000);
            SPEED()
            GRAVITY()
        }
        break;
    case CREAKING_SKULL_MOVE_WALK_RIGHT_LIFT:
        UPDATE()
        FALL()
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_MID;
        DEBRIS(0)
        if ((s8)--TIMER > 0)
            break;
        TIMER = times0[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_END_A;
        entity->ext.creakingSkull.poseDelay = TIMER >> 1;
        POSE(-0x1000, -0x1800)
        break;
    case CREAKING_SKULL_MOVE_WALK_RIGHT_LAND:
        UPDATE()
        FALL()
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
        DEBRIS(0)
        if ((s8)--TIMER > 4)
            break;
        TIMER = times2[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        STAGE = 0;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
        break;
    case CREAKING_SKULL_MOVE_WALK_RIGHT_STAND:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        if (STAGE == 0)
        {
            STAGE++;
            TIMER = 1;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x13000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17000, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1D000, 0x1C0000);
            break;
        }
        if (entity->enemyId == ENEMY_ID_CREAKING_SKULL && (RandomNumberGenerator2() & 0x7F) <= 0x1F)
        {
            ATTACK(CREAKING_SKULL_ATTACK_SPIT)
            break;
        }
        DISTANCE()
        if (distance <= 99)
        {
            if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
            {
                ATTACK(CREAKING_SKULL_ATTACK_SMASH)
                break;
            }
            if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
            {
                CreakingSkull_FaceTarget(entity);
                BACKWARD()
                break;
            }
        }
        direction = Entity_GetHorizontalRoomEdge(entity, 24);
        if (direction > 0)
        {
            direction--;
            CreakingSkull_FaceTarget(entity);
            if ((direction == 0 && !entity->flipX) || (direction == 1 && entity->flipX))
            {
                BACKWARD()
                break;
            }
        }
        CreakingSkull_FaceTarget(entity);
        TIMER = times1[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STEP_MID;
        POSE(0x1000, 0x800)
        entity->velX.whole = 0;
        PROBES(TIMER = times0[entity->ext.creakingSkull.variant]; BACKWARD_POSE())
        break;
    case CREAKING_SKULL_MOVE_WALK_LEFT_STEP:
        UPDATE()
        FALL()
        if ((s8)--TIMER > 0)
            break;
        TIMER = times1[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_B;
        POSE(0x1000, -0x800)
        break;
    case CREAKING_SKULL_MOVE_WALK_LEFT_LAND:
        UPDATE()
        FALL()
        if ((s8)--TIMER > 4)
            break;
        TIMER = times3[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        STAGE = 0;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_B;
        PlaySong(SE_HEAVY_STEP);
        break;
    case CREAKING_SKULL_MOVE_WALK_LEFT_STAND:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        if (STAGE == 0)
        {
            STAGE++;
            TIMER = 1;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x15000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17000, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1D000, 0x1C0000);
            break;
        }
        if (entity->enemyId == ENEMY_ID_CREAKING_SKULL && (RandomNumberGenerator2() & 0x7F) <= 0x1F)
        {
            ATTACK(CREAKING_SKULL_ATTACK_SPIT)
            break;
        }
        DISTANCE()
        if (distance <= 99)
        {
            if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
            {
                ATTACK(CREAKING_SKULL_ATTACK_SMASH)
                break;
            }
            if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
            {
                CreakingSkull_FaceTarget(entity);
                STOP()
                break;
            }
        }
        direction = Entity_GetHorizontalRoomEdge(entity, 24);
        if (direction > 0)
        {
            direction--;
            CreakingSkull_FaceTarget(entity);
            if ((direction == 0 && !entity->flipX) || (direction == 1 && entity->flipX))
            {
                STOP()
                break;
            }
        }
        CreakingSkull_FaceTarget(entity);
        FORWARD()
        PROBES(entity->velX.whole = 0; SUBSTATE = CREAKING_SKULL_MOVE_BACK_LEFT_STEP; JOINT_POSE = CREAKING_SKULL_POSE_STEP_MID; POSE(-0x1000, 0x800))
        break;
    case CREAKING_SKULL_MOVE_BACK_LEFT_STEP:
        UPDATE()
        FALL()
        if ((s8)--TIMER > 0)
            break;
        TIMER = times0[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
        POSE(-0x1000, -0x800)
        break;
    case CREAKING_SKULL_MOVE_BACK_LEFT_LAND:
        UPDATE()
        FALL()
        if ((s8)--TIMER > 4)
            break;
        TIMER = times2[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        STAGE = 0;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
        break;
    case CREAKING_SKULL_MOVE_BACK_LEFT_STAND:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        if (STAGE == 0)
        {
            STAGE++;
            TIMER = 1;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x13000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17000, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1D000, 0x1C0000);
            break;
        }
        if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
        {
            DISTANCE()
            if (distance <= 99)
            {
                ATTACK(CREAKING_SKULL_ATTACK_SMASH)
                break;
            }
        }
        else if ((RandomNumberGenerator2() & 0x7F) <= 0x1F && entity->enemyId == ENEMY_ID_CREAKING_SKULL)
        {
            ATTACK(CREAKING_SKULL_ATTACK_SPIT)
            break;
        }
        CreakingSkull_FaceTarget(entity);
        TIMER = times0[entity->ext.creakingSkull.variant];
        SUBSTATE = CREAKING_SKULL_MOVE_WALK_LEFT_STEP;
        JOINT_POSE = CREAKING_SKULL_POSE_STEP_MID;
        POSE(0x1000, 0x800)
        entity->velX.whole = 0;
        PROBES(BACKWARD_POSE())
        break;
    case CREAKING_SKULL_MOVE_BACK_RIGHT_LIFT:
        UPDATE()
        FALL()
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_MID;
        DEBRIS(1)
        if ((s8)--TIMER > 0)
            break;
        TIMER = times0[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STRIDE_END_B;
        entity->ext.creakingSkull.poseDelay = TIMER >> 1;
        POSE(0x1000, -0x1800)
        break;
    case CREAKING_SKULL_MOVE_BACK_RIGHT_LAND:
        UPDATE()
        FALL()
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            JOINT_POSE = CREAKING_SKULL_POSE_STAND_B;
        DEBRIS(1)
        if ((s8)--TIMER > 4)
            break;
        TIMER = times2[entity->ext.creakingSkull.variant];
        SUBSTATE++;
        JOINT_POSE = CREAKING_SKULL_POSE_STAND_B;
        break;
    case CREAKING_SKULL_MOVE_BACK_RIGHT_STAND:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        if (STAGE == 0)
        {
            STAGE++;
            TIMER = 1;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x15000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17000, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1D000, 0x1C0000);
            break;
        }
        if ((RandomNumberGenerator2() & 0x7F) <= 0x3F)
        {
            DISTANCE()
            if (distance <= 99)
            {
                ATTACK(CREAKING_SKULL_ATTACK_SMASH)
                break;
            }
        }
        else if ((RandomNumberGenerator2() & 0x7F) <= 0x1F && entity->enemyId == ENEMY_ID_CREAKING_SKULL)
        {
            ATTACK(CREAKING_SKULL_ATTACK_SPIT)
            break;
        }
        CreakingSkull_FaceTarget(entity);
        FORWARD()
        PROBES(entity->velX.whole = 0; SUBSTATE = CREAKING_SKULL_MOVE_BACK_LEFT_STEP; JOINT_POSE = CREAKING_SKULL_POSE_STEP_MID; POSE(-0x1000, 0x800))
        break;
    case CREAKING_SKULL_MOVE_PREVIEW_START:
        CreakingSkull_FaceTarget(entity);
        POSE(0, 0)
        TIMER = 14;
        JOINT_POSE = CREAKING_SKULL_POSE_IDLE_1;
        SUBSTATE++;
        STAGE = 0;
        /* Fall through. */
    case CREAKING_SKULL_MOVE_PREVIEW_1:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        SUBSTATE++;
        TIMER = 24;
        JOINT_POSE = CREAKING_SKULL_POSE_IDLE_2;
        break;
    case CREAKING_SKULL_MOVE_PREVIEW_2:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        SUBSTATE++;
        TIMER = 14;
        JOINT_POSE = CREAKING_SKULL_POSE_IDLE_3;
        break;
    case CREAKING_SKULL_MOVE_PREVIEW_3:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        SUBSTATE++;
        TIMER = 24;
        JOINT_POSE = CREAKING_SKULL_POSE_IDLE_0;
        break;
    case CREAKING_SKULL_MOVE_PREVIEW_4:
        UPDATE()
        if ((s8)--TIMER > 0)
            break;
        CreakingSkull_FaceTarget(entity);
        CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x14000, 0x1F0000);
        CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17800, 0x1E0000);
        CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1E000, 0x1C0000);
        SUBSTATE = CREAKING_SKULL_MOVE_PREVIEW_1;
        TIMER = 14;
        JOINT_POSE = CREAKING_SKULL_POSE_IDLE_1;
        if (Target_IsNearEntity(entity, 250, 160) || Enemy_IsDamaged(entity) == 1)
        {
            SUBSTATE = CREAKING_SKULL_MOVE_WALK_RIGHT_LAND;
            STAGE = 0;
            TIMER = times0[entity->ext.creakingSkull.variant];
            JOINT_POSE = CREAKING_SKULL_POSE_STAND_A;
            CreakingSkull_AttachJointSetAngle(entity, 12, 11, -0x1000, 0x1F0000);
            CreakingSkull_AttachJointSetAngle(entity, 1, 0, -0x800, 0x1E0000);
            CreakingSkull_AttachJointSetAngle(entity, 2, 1, -0x1000, 0x1C0000);
            SPEED()
            GRAVITY()
        }
        break;
    }
}

#undef SUBSTATE
#undef STAGE
#undef TIMER
#undef JOINT_POSE
#undef POSE
#undef GRAVITY
#undef SPEED
#undef UPDATE
#undef FALL
#undef DISTANCE
#undef TERRAIN
#undef DEBRIS
#undef BACKWARD_POSE
#undef BACKWARD_EXISTING
#undef BACKWARD
#undef STOP
#undef FORWARD
#undef PROBES
#undef ATTACK

/* Creaking Skull main state machine: arm swings, ground smash debris, bone spit. */

#undef ARMS
#define ARMS(A, B) \
    CreakingSkull_AttachJointSetAngle(entity, 1, 0, A, 0x1E0000); \
    CreakingSkull_AttachJointSetAngle(entity, 2, 1, B, 0x1C0000);


/* Smash: three debris bursts along the arm. */
#define SMASH_DEBRIS(BX) \
    for (i = 0; i <= 2; i++) \
    { \
        s32 vx, vy, rvx, rvy; \
\
        if (entity->flipX) \
        { \
            bx = BX; \
            step = 0xC0000; \
            vx = (RandomNumberGenerator() & 0x7FFF) + 0x10000; \
        } \
        else \
        { \
            bx = -(BX); \
            step = -0xC0000; \
            vx = -(RandomNumberGenerator() & 0x7FFF) + -0x10000; \
        } \
        vy = -0x8000 - (RandomNumberGenerator() & 0x7FFF); \
        Effect_SpawnParticleWithDamping(entity->posX.whole + bx + i * step, entity->posY.whole, vx, vy, \
            entity->spriteLayer - 1, 0, 8, 0xF, 6); \
        rvx = (RandomNumberGenerator() & 0xFFFF) + -0x8000; \
        rvy = -(RandomNumberGenerator() & 0xFFFF) + -0x30000; \
        Effect_SpawnFallingPiece(entity->posX.whole + bx + i * step, entity->posY.whole, rvx, rvy, \
            entity->spriteLayer - 1, RandomNumberGenerator() & 1); \
    }

/* Dragging the arm: dust along it and one rock. */
#define DRAG_DEBRIS(BX) \
    if (!(entity->timer & 3)) \
        ScreenShake_RequestOffset(0, 0, 1); \
    if (entity->timer > 3) \
    { \
        for (i = 0; i <= 3; i++) \
        { \
            if (entity->flipX) \
            { \
                bx = BX; \
                step = 0xC0000; \
            } \
            else \
            { \
                bx = -(BX); \
                step = -0xC0000; \
            } \
            vx = (RandomNumberGenerator() & 0xFFFF) + -0x8000; \
            vy = -0x8000 - (RandomNumberGenerator() & 0xFFFF); \
            Effect_SpawnParticleWithDamping(entity->posX.whole + bx + i * step, entity->posY.whole, vx, vy, \
                entity->spriteLayer - 1, 0, 0x10, 0xF, 6); \
        } \
        for (i = 0; i <= 0; i++) \
        { \
            s32 base, vx, vy; \
\
            if (entity->flipX) \
            { \
                bx = 0x700000; \
                step = 0x100000; \
                base = 0x8000; \
            } \
            else \
            { \
                bx = -0x700000; \
                step = -0x100000; \
                base = -0x8000; \
            } \
            vx = (RandomNumberGenerator() & 0xFFFF) - 0x8000 + base; \
            vy = -(RandomNumberGenerator() & 0xFFFF) - ((entity->timer - 2) << 16); \
            Effect_SpawnFallingPiece(entity->posX.whole + bx + i * step, entity->posY.whole, vx, vy, \
                entity->spriteLayer - 1, RandomNumberGenerator() & 1); \
        } \
    }

/* Spit bones from the mouth. */
#define SPIT_BONES() \
    if (Entity_GetVisibilityPattern(entity->timer) == 1) \
    { \
        s32 y1; \
\
        if (entity->flipX) \
        { \
            step = entity->posX.whole + -0xB0000; \
            bx = step - RandomNumberGenerator() % 0x280000 + 0xC0000; \
            vx = entity->posX.whole + -0xF0000; \
        } \
        else \
        { \
            step = entity->posX.whole + 0xB0000; \
            bx = step + RandomNumberGenerator() % 0x280000 + -0xC0000; \
            vx = entity->posX.whole + 0xF0000; \
        } \
        by = entity->posY.whole; \
        y0 = by + -0x2B0000; \
        y1 = y0 - (RandomNumberGenerator() & 0x1FFFFF) + -0x80000; \
        vy = entity->posY.whole + -0x2F0000; \
        CreakingSkull_SpawnGuidedEffect(entity, step, y0, vx, vy, bx, y1); \
    }

/* Breath puffs while charging the fireball. */
#define BREATH_PUFF(SONG) \
    if (Entity_GetVisibilityPattern(entity->timer) == 1) \
    { \
        if (entity->flipX) \
            bx = RandomNumberGenerator() % 0x60000 + entity->posX.whole + 0x1D0000; \
        else \
            bx = RandomNumberGenerator() % 0x60000 + entity->posX.whole + -0x230000; \
        by = RandomNumberGenerator() % 0x60000 + entity->posY.whole; \
        Effect_SpawnShortEmberParticle(bx, by + -0x1F0000, 0, 0, entity->spriteLayer - 1); \
    } \
    if (!(entity->timer & 7)) \
        PlaySong(SONG);

/* Spawn the breath fireball. */
#define BREATH_FIREBALL() \
    { \
        s32 vx; \
\
        if (entity->flipX) \
        { \
            bx = 0x240000; \
            vx = 0x30000; \
        } \
        else \
        { \
            bx = -0x240000; \
            vx = -0x30000; \
        } \
        CreakingSkull_SpawnProjectile(entity, bx, -0x190000, vx, 0); \
    }

#define RECOVER(STATE) \
    entity->timer = 1; \
    entity->subState = STATE; \
    entity->stage = 0; \
    entity->state = CREAKING_SKULL_STATE_MOVEMENT; \
    CreakingSkull_RestoreJointPositions(entity); \
    ARMS(0x17000, 0x1D000) \
    CreakingSkull_InterpolateJointsInOrder(entity, chain);

/**
 * @brief Attack state (1): coordinate arm swings, ground-smash/drag effects and
 * ranged attack sequences through joint poses and variant timing tables.
 */
void CreakingSkull_UpdateAttack(struct Entity *entity)
{
    s32 i;
    s32 step;
    s32 bx;
    s32 by;
    s32 y0;
    u8 swingTimes[3];
    u8 armTimes[3];
    u8 waitTimes[3];
    s8 spitTimes[3];
    s8 chain[13];
    s32 vx, vy;

    memcpy(swingTimes, sCreakingSkullSwingTimes, sizeof(swingTimes));
    memcpy(armTimes, sCreakingSkullArmTimes, sizeof(armTimes));
    memcpy(waitTimes, sCreakingSkullSwingTimes, sizeof(waitTimes));
    memcpy(spitTimes, sCreakingSkullSpitTimes, sizeof(spitTimes));
    memcpy(chain, sCreakingSkullChain, sizeof(chain));

    switch (entity->subState)
    {
    case CREAKING_SKULL_ATTACK_SMASH:
        CreakingSkull_FaceTarget(entity);
        CreakingSkull_SaveJointPositions(entity);
        if (entity->ext.joint.pose == CREAKING_SKULL_POSE_STAND_A)
        {
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_READY;
            entity->subState = CREAKING_SKULL_ATTACK_SMASH_A_LIFT;
            CreakingSkull_AttachJointSetAngle(entity, 0xC, 0xB, 0, 0x1F0000);
            ARMS(0x5000, 0x1000)
            entity->ext.jointAttack.phase = 0;
            entity->timer = swingTimes[entity->ext.creakingSkull.variant];
        }
        else
        {
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_READY;
            entity->subState = CREAKING_SKULL_ATTACK_SMASH_B_LIFT;
            CreakingSkull_AttachJointSetAngle(entity, 0xC, 0xB, 0, 0x1F0000);
            ARMS(0x5000, 0x1000)
            entity->ext.jointAttack.phase = 0;
            entity->timer = swingTimes[entity->ext.creakingSkull.variant];
        }
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_LIFT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_LIFT;
        entity->subState++;
        entity->timer = armTimes[entity->ext.creakingSkull.variant];
        ARMS(0x200, 0x200)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_WAIT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 4;
        entity->subState++;
        ARMS(0, 0)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_SWING:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0xE;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_SWING;
        ARMS(-0x5A00, -0x7200)
        PlaySong(0x86);
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_HIT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 6;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_HIT;
        ARMS(0, 0x400)
        SMASH_DEBRIS(0x4C0000)
        ScreenShake_RequestOffset(0, 1, 2);
        PlaySong(0x80);
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_DRAG:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        DRAG_DEBRIS(0x4C0000)
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 6;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_SWING;
        ARMS(0, -0x400)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_HOLD:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = waitTimes[entity->ext.creakingSkull.variant];
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_A_SWING;
        ARMS(0, 0)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_RETURN:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0x32;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_STAND_A;
        ARMS(0x800, 0x6000)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_LIFT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_LIFT;
        entity->subState++;
        entity->timer = armTimes[entity->ext.creakingSkull.variant];
        ARMS(0x200, 0x200)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_WAIT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 2;
        entity->subState++;
        ARMS(0, 0)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_SWING:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0xE;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_SWING;
        ARMS(-0x5A00, -0x7200)
        PlaySong(0x86);
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_HIT:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 6;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_HIT;
        ARMS(0, 0x400)
        SMASH_DEBRIS(0x4C0000)
        ScreenShake_RequestOffset(0, 1, 2);
        PlaySong(0x80);
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_DRAG:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        DRAG_DEBRIS(0x500000)
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 6;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_SWING;
        ARMS(0, -0x400)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_HOLD:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = waitTimes[entity->ext.creakingSkull.variant];
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SMASH_B_SWING;
        ARMS(0, 0)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_RETURN:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0x1E;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_STAND_B;
        ARMS(0x800, 0x6000)
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_SETTLE:
    case CREAKING_SKULL_ATTACK_SMASH_B_SETTLE:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 4)
            break;
        entity->timer = 0xA;
        entity->subState++;
        CreakingSkull_AttachJoint(entity, 1, 0, 0x17000, 0x1E0000);
        CreakingSkull_AttachJoint(entity, 2, 1, 0x1D000, 0x1C0000);
        break;
    case CREAKING_SKULL_ATTACK_SMASH_B_RECOVER:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        RECOVER(CREAKING_SKULL_MOVE_WALK_LEFT_STAND)
        break;
    case CREAKING_SKULL_ATTACK_SPIT:
        CreakingSkull_FaceTarget(entity);
        CreakingSkull_SaveJointPositions(entity);
        if (entity->ext.joint.pose == CREAKING_SKULL_POSE_STAND_A)
        {
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_A_READY;
            entity->subState = CREAKING_SKULL_ATTACK_SPIT_A_LIFT;
            CreakingSkull_AttachJointSetAngle(entity, 0xC, 0xB, 0, 0x1F0000);
            ARMS(0, 0)
            entity->ext.jointAttack.phase = 0;
            entity->timer = spitTimes[entity->ext.creakingSkull.variant];
            entity->ext.creakingSkull.poseDelay = entity->timer / 2;
        }
        else
        {
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_B_READY;
            entity->subState = CREAKING_SKULL_ATTACK_SPIT_B_LIFT;
            CreakingSkull_AttachJointSetAngle(entity, 0xC, 0xB, 0, 0x1F0000);
            ARMS(0, 0)
            entity->ext.jointAttack.phase = 0;
            entity->timer = spitTimes[entity->ext.creakingSkull.variant];
            entity->ext.creakingSkull.poseDelay = entity->timer / 2;
        }
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_LIFT:
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_A_LIFT;
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x29;
        PlaySong(0x77);
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_BONES:
        SPIT_BONES()
        if (!(entity->timer & 7))
            PlaySong(0x84);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0xA;
        entity->ext.creakingSkull.poseDelay = 5;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_A_OPEN;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_BREATH:
        BREATH_PUFF(0x12E)
        if ((s8)--entity->timer > 0)
            break;
        BREATH_FIREBALL()
        entity->timer = 3;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_A_BREATH;
        PlaySong(0x7A);
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_HOLD:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x1E;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_A_OPEN;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_RETURN:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_STAND_A;
        entity->subState++;
        entity->timer = 0x3C;
        break;
    case CREAKING_SKULL_ATTACK_SMASH_A_RECOVER:
    case CREAKING_SKULL_ATTACK_SPIT_A_RECOVER:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        RECOVER(CREAKING_SKULL_MOVE_WALK_RIGHT_STAND)
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_LIFT:
        if (--entity->ext.creakingSkull.poseDelay <= 0)
            entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_B_LIFT;
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x29;
        PlaySong(0x77);
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_BONES:
        SPIT_BONES()
        if (!(entity->timer & 7))
            PlaySong(0x84);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0xA;
        entity->ext.creakingSkull.poseDelay = 5;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_B_OPEN;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_A_CLOSE:
    case CREAKING_SKULL_ATTACK_SPIT_B_CLOSE:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x28;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_BREATH:
        BREATH_PUFF(0x77)
        if ((s8)--entity->timer > 0)
            break;
        BREATH_FIREBALL()
        entity->timer = 3;
        entity->subState++;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_B_BREATH;
        PlaySong(0x7A);
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_HOLD:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x1E;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_SPIT_B_OPEN;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_RETURN:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_STAND_B;
        entity->subState++;
        entity->timer = 0x3C;
        break;
    case CREAKING_SKULL_ATTACK_SPIT_B_RECOVER:
        CreakingSkull_InterpolateJointsInOrder(entity, chain);
        if ((s8)--entity->timer > 0)
            break;
        RECOVER(CREAKING_SKULL_MOVE_WALK_LEFT_STAND)
        break;
    }
}

#undef ARMS
#undef SMASH_DEBRIS
#undef DRAG_DEBRIS
#undef SPIT_BONES
#undef BREATH_PUFF
#undef BREATH_FIREBALL
#undef RECOVER

/**
 * @brief Bestiary state (3): cycle four poses through the 13-joint chain
 * with the stored timers, then reset the joint angles and repeat.
 */
void CreakingSkull_UpdateBestiaryPreview(struct Entity *entity)
{
    s8 parts[13];

    memcpy(parts, sCreakingSkullChain, sizeof(parts));
    switch (entity->subState)
    {
    case CREAKING_SKULL_PREVIEW_START:
        entity->subState = CREAKING_SKULL_PREVIEW_POSE_1;
    case CREAKING_SKULL_PREVIEW_POSE_1:
        entity->timer = 14;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_1;
        entity->subState++;
    case CREAKING_SKULL_PREVIEW_POSE_2:
        CreakingSkull_InterpolateJointsInOrder(entity, parts);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x18;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_2;
        break;
    case CREAKING_SKULL_PREVIEW_POSE_3:
        CreakingSkull_InterpolateJointsInOrder(entity, parts);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 14;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_3;
        break;
    case CREAKING_SKULL_PREVIEW_POSE_4:
        CreakingSkull_InterpolateJointsInOrder(entity, parts);
        if ((s8)--entity->timer > 0)
            break;
        entity->subState++;
        entity->timer = 0x18;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_0;
        break;
    case CREAKING_SKULL_PREVIEW_RESET:
        CreakingSkull_InterpolateJointsInOrder(entity, parts);
        if ((s8)--entity->timer > 0)
            break;
        CreakingSkull_AttachJointSetAngle(entity, 12, 11, 0x14000, 0x1F0000);
        CreakingSkull_AttachJointSetAngle(entity, 1, 0, 0x17800, 0x1E0000);
        CreakingSkull_AttachJointSetAngle(entity, 2, 1, 0x1E000, 0x1C0000);
        entity->subState = CREAKING_SKULL_PREVIEW_POSE_2;
        entity->timer = 14;
        entity->ext.joint.pose = CREAKING_SKULL_POSE_IDLE_1;
        break;
    }
}

/**
 * @brief Interpolate one of thirteen joints toward pose coordinates or a
 * hanging angle using the entity timer; also interpolate the pose rotation of
 * joint 2.
 */
void CreakingSkull_InterpolateJoint(struct Entity *entity, s32 index)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;
    const u8 *pose = sCreakingSkullPartPoses[entity->ext.joint.pose];
    const s32 *angles = sCreakingSkullPartAngles[entity->ext.joint.pose];
    s32 x, y, dx, dy, a;
    struct EntityJointPart *part;
    if (parts[index].targetSwingAngle == 0 && parts[index].swingAngle == 0)
    {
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
        if (index == 2)
        {
            x = angles[0];
            if (entity->flipX)
                x = 0x20000 - x;
            a = parts[2].rotationAngle;
            x -= a;
            a += x / entity->timer;
            parts[2].rotationAngle = a;
        }
    }
    else
    {
        struct EntityJointPart *second = ELEMENT_AT(parts, index);
        x = second->targetSwingAngle;
        a = second->swingAngle;
        x -= a;
        a += x / entity->timer;
        second->swingAngle = a;
        a += 0x4000;
        x = Sin(a);
        y = Sin(second->swingAngle);
        x = FixedMultiply(x, second->linkLength);
        y = FixedMultiply(y, second->linkLength);
        if (second->anchorXOrSentinel == (s32)0x80000000)
        {
            second->offsetX = (parts[second->anchorYOrPartIndex].offsetX & 0xFFFF0000) + x;
            second->offsetY = (parts[second->anchorYOrPartIndex].offsetY & 0xFFFF0000) + y;
        }
        else
        {
            second->offsetX = second->anchorXOrSentinel + x;
            second->offsetY = second->anchorYOrPartIndex + y;
        }
        if (index == 2)
        {
            x = angles[0];
            if (entity->flipX)
                x = 0x20000 - x;
            a = parts[2].rotationAngle;
            x -= a;
            a += x / entity->timer;
            parts[2].rotationAngle = a;
        }
    }
}

/**
 * @brief When target-facing changes, flip and mirror all thirteen joint X
 * positions; reflect rotations for joints 0..2, 8 and 11.
 */
void CreakingSkull_FaceTarget(struct Entity *entity)
{
    s32 facing = entity->flipX;
    if (facing != Entity_IsTargetRight(entity))
    {
        struct EntityJointPart *parts;
        s32 i;
        entity->flipX ^= 1;
        parts = entity->ext.joint.parts;
        for (i = 0; i < 13; i++)
        {
            parts[i].offsetX = -parts[i].offsetX;
            if (i == 0 || i == 1 || i == 2 || i == 8 || i == 11)
                parts[i].rotationAngle = 0x20000 - parts[i].rotationAngle;
        }
    }
}

/**
 * @brief Bind a joint with supplied or measured length; only values above
 * 0xFFFF are absolute, and that branch also replaces the current angle with the
 * mirrored target.
 */
void CreakingSkull_AttachJointSetAngle(struct Entity *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;
    struct EntityJointPart *part = ELEMENT_AT(parts, partIndex);
    s32 dx;
    s32 dy;
    s32 baseAngle;
    s32 angle;
    struct EntityJointPart *anglePart;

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
        struct EntityJointPart *absolutePart;

        if (entity->flipX)
        {
            if (angleSpec > 0x18000)
                anglePart->targetSwingAngle = 0x38000 - angleSpec;
            else
                anglePart->targetSwingAngle = 0x28000 - angleSpec;
        }
        else
        {
            anglePart->targetSwingAngle = angleSpec;
        }
        absolutePart = &parts[partIndex];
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
 * @brief Bind a joint to its parent with supplied or measured length; mirror
 * the target angle by facing, treating absolute values above 0xFFFF in
 * magnitude as absolute angles.
 */
void CreakingSkull_AttachJoint(struct Entity *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;
    struct EntityJointPart *part = ELEMENT_AT(parts, partIndex);
    s32 dx;
    s32 dy;
    s32 baseAngle;
    s32 angle;
    struct EntityJointPart *anglePart;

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
    if ((angleSpec < 0 ? -angleSpec : angleSpec) > 0xFFFF)
    {
        if (entity->flipX)
        {
            if (angleSpec > 0x18000)
                anglePart->targetSwingAngle = 0x38000 - angleSpec;
            else
                anglePart->targetSwingAngle = 0x28000 - angleSpec;
        }
        else
        {
            anglePart->targetSwingAngle = angleSpec;
        }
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
 * @brief Apply already-resolved damage and hit flash to the root. On
 * defeat drop rewards, enter death CREAKING_SKULL_STATE_DEATH and optionally start boss
 * defeat effects and clear selected-target tracking.
 */
void CreakingSkull_ApplyResolvedDamage(struct Entity *entity, s32 unused1, u16 *unused2, s32 damage)
{
    entity->hitFlashTimer = 8;
    entity->hp -= damage;
    Link_MarkEnemyDamaged();
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x6B);
        entity->palette = entity->basePalette;
        entity->timer = 0x64;
        entity->state = CREAKING_SKULL_STATE_DEATH;
        entity->subState = 0;
        if (entity->spawnParam0 != 0)
        {
            Player_SetSelectedTarget(NULL);
            BossDefeatEffect_Spawn(entity->posX.whole, entity->posY.whole - 0x200000);
            BossRecoveryPickup_SpawnWide((s16)entity->posX.split.pixel, 0x20, BOSS_EVENT_CREAKING_SKULL, 0x60, 0);
        }
    }
}

/* Creaking Skull part update and death motion. */
#define HAS_SPRITE(e) ((u8)e->ext.jointPart.index <= 2 || e->ext.jointPart.index == 8 || e->ext.jointPart.index == 11)

/* Steps of a part in CREAKING_SKULL_PART_STATE_SCATTER (entity->subState). */
enum {
    CREAKING_SKULL_PART_SCATTER_START = 0,
    CREAKING_SKULL_PART_SCATTER_FALL = 1,
    CREAKING_SKULL_PART_SCATTER_LANDED = 2,
    CREAKING_SKULL_PART_SCATTER_TOPPLE = 3,
};

/**
 * @brief Follow the selected root joint, mirror palette/facing and
 * maintain per-part hit boxes and affine orientation. On root death
 * enter the existing joint-dependent breakup motion.
 */
void CreakingSkullPart_Update(struct Entity *entity)
{
    struct HitResult result;
    u8 timers[13];
    struct HitBoxBits box;
    struct Entity *parent = entity->ext.jointPart.owner;
    struct EntityJointPart *parts;
    s32 x, y, size;
    u16 angle;

    memcpy(timers, sCreakingSkullPartTimers, sizeof(timers));
    if (entity->state == CREAKING_SKULL_PART_STATE_ATTACHED)
    {
        if (parent != NULL && parent->updateFunc != NULL
            && parent->enemyId == entity->enemyId)
        {
            parts = parent->ext.joint.parts;
            entity->palette = parent->palette;
            entity->flipX = parent->flipX;
            entity->timer++;
            entity->posX.whole = parent->posX.whole + parts[entity->ext.jointPart.index].offsetX;
            entity->posY.whole = parent->posY.whole + parts[entity->ext.jointPart.index].offsetY;
            if (entity->enemyId == ENEMY_ID_GIANT_SKELETON && entity->ext.jointPart.index == 5)
                entity->hidden = 1;
            if ((u8)entity->ext.jointPart.index <= 1 || entity->ext.jointPart.index == 11)
            {
                x = parts[entity->ext.jointPart.anchor].offsetX;
                x -= parts[entity->ext.jointPart.index].offsetX;
                y = parts[entity->ext.jointPart.anchor].offsetY - parts[entity->ext.jointPart.index].offsetY;
                angle = ArcTan2(Q16_TO_INT(x), Q16_TO_INT(y));
                if (entity->flipX)
                    entity->velX.whole = angle;
                else
                    entity->velX.whole = angle - ANGLE_180;
                parts[entity->ext.jointPart.index].rotationAngle = entity->velX.whole;
            }
            else if (entity->ext.jointPart.index == 2 || entity->ext.jointPart.index == 8)
                entity->velX.whole = parts[entity->ext.jointPart.index].rotationAngle;
            if (parent->state == CREAKING_SKULL_STATE_DEATH)
            {
                entity->state = CREAKING_SKULL_PART_STATE_FALL;
                if (entity->ext.jointPart.index == 8)
                {
                    entity->state = CREAKING_SKULL_PART_STATE_SCATTER;
                    entity->ext.creakingSkullPart.floorY = parent->posY.whole - 0xA0000;
                }
                entity->subState = 0;
                entity->ext.creakingSkullPart.angle = entity->velX.whole;
                entity->ext.creakingSkullPart.spin = (RandomNumberGenerator() & 0xFF) - 0x80;
                entity->accelY.whole = 0x1800;
                entity->accelX.whole = 0;
                entity->velX.whole = (RandomNumberGenerator() & 0x3FFF) - 0x2000;
                entity->velY.whole = 0;
                entity->timer = timers[entity->ext.jointPart.index];
                return;
            }
            if ((parent->ext.joint.hurtMask >> entity->ext.jointPart.index) & 1)
            {
                if (entity->ext.jointPart.index == 8)
                {
                    if (entity->flipX)
                        box.x = -18;
                    else
                        box.x = -20;
                    box.y = -22;
                    box.w = 30;
                    box.h = 32;
                    HitBox_SetAttack(entity, &box);
                    HitBox_SetBody(entity, &box);
                    entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
                else if (entity->ext.jointPart.index == 1)
                {
                    size = (entity->timer & 3) * 12;
                    if (entity->flipX)
                    {
                        x = Cos(-(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180));
                        y = Sin(-(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180));
                    }
                    else
                    {
                        x = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_270);
                        y = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180);
                    }
                    box.x = Q16_TO_INT(x * size) - 3;
                    box.y = Q16_TO_INT(y * size) - 3;
                    box.w = 6;
                    box.h = 6;
                    HitBox_SetAttack(entity, &box);
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
                else if (entity->ext.jointPart.index == 2)
                {
                    size = ((entity->timer & 3) + 1) * 13;
                    if (entity->flipX)
                    {
                        x = Cos(-(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180));
                        y = Sin(-(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180));
                    }
                    else
                    {
                        x = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_270);
                        y = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180);
                    }
                    box.x = Q16_TO_INT(x * size) - 3;
                    box.y = Q16_TO_INT(y * size) - 3;
                    box.w = 6;
                    box.h = 6;
                    HitBox_SetAttack(entity, &box);
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    entity->hit.flags |= HIT_NO_DAMAGE;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
            }
            else
            {
                entity->hit.flags |= HIT_NO_DAMAGE;
                entity->hit.flags |= HIT_NO_ATTACK;
            }
            if (HAS_SPRITE(entity))
                ObjAffine_Set(entity->velX.whole, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
            return;
        }
        if (HAS_SPRITE(entity))
            ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
    else if (entity->state == CREAKING_SKULL_PART_STATE_FALL)
    {
        if (entity->subState == 0)
        {
            entity->subState++;
            entity->scrollWithBg = 1;
        }
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if (entity->enemyId == ENEMY_ID_GIANT_SKELETON && entity->ext.jointPart.index == 5)
            entity->hidden = 1;
        if (entity->timer <= 50)
        {
            EntityAccelerateAndMove(entity, 0x60000);
            entity->ext.creakingSkullPart.angle += entity->ext.creakingSkullPart.spin;
        }
        if (parent->spawnParam0 == 0
            && (entity->timer >= 20 && entity->timer <= 40) && (entity->timer & 3) == 0)
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole - 0x40000, 0x100000, 0x100000, entity->spriteLayer - 1);
        if ((u8)entity->ext.jointPart.index <= 2 || entity->ext.jointPart.index == 11)
            ObjAffine_Set(entity->ext.creakingSkullPart.angle, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        if ((s8)--entity->timer <= 0)
        {
            if ((u8)entity->ext.jointPart.index <= 2 || entity->ext.jointPart.index == 11)
                ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
        }
    }
    else if (entity->state == CREAKING_SKULL_PART_STATE_SCATTER)
    {
        if (entity->subState == CREAKING_SKULL_PART_SCATTER_START)
        {
            entity->subState++;
            entity->scrollWithBg = 1;
        }
        entity->hidden = 0;
        if (entity->subState == CREAKING_SKULL_PART_SCATTER_FALL && entity->timer <= 50)
        {
            EntityAccelerateAndMove(entity, 0x60000);
            if (entity->posY.whole >= entity->ext.creakingSkullPart.floorY)
            {
                entity->posY.whole = entity->ext.creakingSkullPart.floorY;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->subState++;
            }
        }
        if (parent->spawnParam0 == 0
            && (entity->timer >= 20 && entity->timer <= 40) && (entity->timer & 3) == 0)
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole - 0x40000, 0x100000, 0x100000, entity->spriteLayer - 1);
        if ((s8)--entity->timer <= 0)
            entity->timer = 1;
        if (entity->subState == CREAKING_SKULL_PART_SCATTER_LANDED)
        {
            entity->subState++;
            entity->stage = 0;
            entity->animFrame = 23;
            if (entity->flipX)
                entity->posX.whole += 0x110000;
            else
                entity->posX.whole -= 0x110000;
            entity->posY.whole += 0x80000;
        }
        else if (entity->subState == CREAKING_SKULL_PART_SCATTER_TOPPLE)
        {
            if (entity->stage == 0)
            {
                entity->stage++;
                PlaySong(SE_HEAVY_STEP);
            }
            if (entity->flipX)
            {
                if (entity->ext.creakingSkullPart.angle > ANGLE_315)
                    entity->ext.creakingSkullPart.angle -= 0x400;
            }
            else if (entity->ext.creakingSkullPart.angle < 0x12000)
                entity->ext.creakingSkullPart.angle += 0x400;
        }
        ObjAffine_Set(entity->ext.creakingSkullPart.angle, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
    }
}

/**
 * @brief Move toward the first stored room point while the timer exceeds
 * 7, then toward the second point using frame 0x35. Delete at zero;
 * retain the original countdown divisions and unreachable branch form.
 */
void CreakingSkullGuidedEffect_Update(struct Entity *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 dx;
    s32 dy;
    s32 n;
    s32 timer;
    u8 t;

    timer = entity->timer - 1;
    if ((s8)(entity->timer = timer) <= 0)
    {
        EntityDelete(entity);
        return;
    }
    t = timer;
    if (t > 7)
    {
        dx = entity->posX.whole + bg->xPos.whole;
        dx = entity->ext.creakingSkullGuide.earlyX - dx;
        dy = entity->posY.whole + bg->yPos.whole;
        dy = entity->ext.creakingSkullGuide.earlyY - dy;
        if (t != 1)
        {
            n = entity->timer;
            n--;
            n *= 2;
            dx /= n;
            dy /= n;
        }
    }
    else
    {
        entity->animFrame = 0x35;
        dx = entity->posX.whole + bg->xPos.whole;
        dx = entity->ext.creakingSkullGuide.lateX - dx;
        dy = entity->posY.whole + bg->yPos.whole;
        dy = entity->ext.creakingSkullGuide.lateY - dy;
        if (entity->timer != 1)
        {
            n = entity->timer;
            n--;
            dx /= n;
            dy /= n;
        }
    }
    entity->posX.whole += dx;
    entity->posY.whole += dy;
}

/**
 * @brief Emit eight particles and create the ranged projectile at the supplied
 * owner-relative offset and velocity. Configure contact/hit callbacks.
 */
void CreakingSkull_SpawnProjectile(struct Entity *owner, s32 x, s32 y, s32 vx, s32 vy)
{
    struct SpriteBox box = { -4, -4, 8, 8 };
    s32 i, particleX, particleY, graphics;
    struct Entity *entity;
    for (i = 0; i < 8; i++)
    {
        particleY = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
        if (owner->flipX)
            particleX = -(RandomNumberGenerator() & 0x7FFF) - i * 0x3000;
        else
            particleX = (RandomNumberGenerator() & 0x7FFF) + i * 0x3000;
        Effect_SpawnParticleWithDamping(owner->posX.whole + x, owner->posY.whole + y, particleX, particleY, owner->spriteLayer - 1, 0, 20, 15, 6);
    }
    entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, CreakingSkullProjectile_Update);
    if (entity != NULL)
    {
        graphics = ObjGfx_Find(sCreakingSkullGfx);
        if (graphics < 0)
        {
            EntityDelete(entity);
            return;
        }
        Sprite_Attach(entity, sCreakingSkullSpriteSheet, graphics, owner->basePalette);
        Anim_StartIndexed(entity, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        Anim_Update(owner);
        entity->drawFunc = Sprite_DrawEntity;
        Hit_Enable(entity, 10, CreakingSkullProjectile_DamagePlayerOnContact, CreakingSkullProjectile_OnHit);
        HitBox_SetAttack(entity, &box);
        HitBox_SetBody(entity, &box);
        entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
        entity->hit.flags &= (u8)~HIT_NO_ATTACK;
        entity->scrollWithBg = 1;
        entity->spriteLayer = owner->spriteLayer - 1;
        ENTITY_OWNER(entity) = owner;
        entity->posX.whole = owner->posX.whole + x;
        entity->posY.whole = owner->posY.whole + y;
        entity->velX.whole = vx;
        entity->velY.whole = vy;
        entity->flipX = owner->flipX;
        entity->attack = owner->attack;
    }
}

/**
 * @brief Move the projectile with its animated trail and contact checks; on hit
 * CREAKING_SKULL_PROJECTILE_STATE_BURST emit six effects and remove. Delete when outside the screen during
 * normal motion.
 */
void CreakingSkullProjectile_Update(struct Entity *entity)
{
    struct HitResult result;
    s32 vy, k;
    s32 r;
    s32 a, b;
    s32 i;

    switch (entity->state)
    {
    case CREAKING_SKULL_PROJECTILE_STATE_FLY:
        if (entity->animScriptIndex == 0 && entity->animDone)
            Anim_StartIndexed(entity, 1, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
        EntityMove(entity);
        if (EntityIsOutsideScreen(entity, 1))
        {
            EntityDelete(entity);
            break;
        }
        Anim_Update(entity);
        Hit_CheckWithPlayer(&result, entity);
        entity->timer++;
        if (entity->timer & 1)
            break;
        vy = Sin(entity->ext.creakingSkullProjectile.orbit) << 1;
        b = Sin(entity->ext.creakingSkullProjectile.orbit) << 1;
        b += 0x20000;
        if (entity->flipX)
        {
            a = -Cos(entity->ext.creakingSkullProjectile.orbit) * 4;
            a += 0xC0000;
        }
        else
        {
            a = Cos(entity->ext.creakingSkullProjectile.orbit) * 4;
            a -= 0xC0000;
        }
        r = (u16)entity->ext.creakingSkullProjectile.orbit;
        if (r > 0x4000 && r < 0xC000)
            Effect_SpawnShortEmberParticle(entity->posX.whole + a, entity->posY.whole + b, 0, vy, entity->spriteLayer + 1);
        else
            Effect_SpawnShortEmberParticle(entity->posX.whole + a, entity->posY.whole + b, 0, vy, entity->spriteLayer - 1);
        entity->ext.creakingSkullProjectile.orbit += 0x2400;
        break;
    case CREAKING_SKULL_PROJECTILE_STATE_BURST:
        for (i = 0; i < 3; i++)
        {
            r = RandomNumberGenerator() & 0xFFFF;
            a = Cos(r);
            b = Sin(r);
            a = FixedMultiply(a, 0x10000);
            b = FixedMultiply(b, 0x10000);
            Effect_SpawnFadingParticle(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer, 1);
            r = RandomNumberGenerator() & 0xFFFF;
            a = Cos(r);
            b = Sin(r);
            a = FixedMultiply(a, 0x10000);
            b = FixedMultiply(b, 0x10000);
            Effect_SpawnEmberParticle(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer);
        }
        EntityDelete(entity);
        break;
    }
}

/* Creaking Skull body-part helpers (13 parts of struct EntityJointPart, same
 * code as the Stolas helpers in enemy/stolas.c). */

#define CREAKING_SKULL_PART_COUNT 13

/**
 * @brief When timer is nonzero, interpolate joints 0..12 in numerical order.
 */
void CreakingSkull_InterpolateJoints(struct Entity *entity)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i < CREAKING_SKULL_PART_COUNT; i++)
            CreakingSkull_InterpolateJoint(entity, i);
    }
}

/**
 * @brief When timer is nonzero, interpolate thirteen joints in the supplied
 * signed-byte index order.
 */
void CreakingSkull_InterpolateJointsInOrder(struct Entity *entity, s8 *order)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i < CREAKING_SKULL_PART_COUNT; i++)
            CreakingSkull_InterpolateJoint(entity, order[i]);
    }
}

/**
 * @brief Clear the selected joint target and current hanging-angle fields.
 */
void CreakingSkull_ClearJointAngles(struct Entity *entity, s32 partIndex)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;

    parts[partIndex].targetSwingAngle = 0;
    parts[partIndex].swingAngle = 0;
}

/**
 * @brief Save X/Y positions of all thirteen joints into their backup fields.
 */
void CreakingSkull_SaveJointPositions(struct Entity *entity)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;
    s32 i;

    for (i = CREAKING_SKULL_PART_COUNT - 1; i >= 0; parts++, i--)
    {
        parts->savedOffsetX = parts->offsetX;
        parts->savedOffsetY = parts->offsetY;
    }
}

/**
 * @brief Restore X/Y positions of all thirteen joints from their backup fields.
 */
void CreakingSkull_RestoreJointPositions(struct Entity *entity)
{
    struct EntityJointPart *parts = entity->ext.joint.parts;
    s32 i;

    for (i = CREAKING_SKULL_PART_COUNT - 1; i >= 0; parts++, i--)
    {
        parts->offsetX = parts->savedOffsetX;
        parts->offsetY = parts->savedOffsetY;
    }
}

/**
 * @brief Apply player contact damage using the entity attack value, zero effect
 * fields and HIT_REACTION_KNOCKBACK at its current position.
 */
void CreakingSkull_OnContact(struct Entity *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = HIT_REACTION_KNOCKBACK;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Resolve root damage at the struck part position while restoring
 * root coordinates, display damage on that part and pass it to the
 * root resolved-damage helper.
 */
void CreakingSkullPart_OnHit(struct Entity *entity, s32 attacker, u16 *hit)
{
    struct Entity *skull = entity->ext.jointPart.owner;
    s32 oldX = skull->posX.whole;
    s32 oldY = skull->posY.whole;
    s32 damage;

    skull->posX.whole = entity->posX.whole;
    skull->posY.whole = entity->posY.whole;
    damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity->ext.jointPart.owner, (struct Entity *)attacker, hit, damage);
    skull->posX.whole = oldX;
    skull->posY.whole = oldY;
    Entity_ShowDamage(entity, (s16)damage, 0);
    CreakingSkull_ApplyResolvedDamage(entity->ext.jointPart.owner, attacker, hit, (s16)damage);
}

/**
 * @brief Create a frame-0x66 effect at the supplied position with two
 * stored BG1-relative room targets, owner facing and countdown 20.
 * Exact visual identity remains unresolved.
 */
void CreakingSkull_SpawnGuidedEffect(struct Entity *entity, s32 lateTargetX, s32 lateTargetY, s32 earlyTargetX, s32 earlyTargetY, s32 x, s32 y)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    struct Entity *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, CreakingSkullGuidedEffect_Update);
    s32 gfx;

    if (child == NULL)
        return;
    child->posX.whole = x;
    child->posY.whole = y;
    child->spriteLayer = entity->spriteLayer - 1;
    child->ext.creakingSkullGuide.lateX = lateTargetX + bg->xPos.whole;
    child->ext.creakingSkullGuide.lateY = lateTargetY + bg->yPos.whole;
    child->ext.creakingSkullGuide.earlyX = bg->xPos.whole + earlyTargetX;
    child->ext.creakingSkullGuide.earlyY = earlyTargetY + bg->yPos.whole;
    gfx = ObjGfx_Find(sCommonObjectGfx);
    Sprite_Attach(child, sCommonObjectSpriteSheet, gfx, 7);
    child->animFrame = 0x66;
    child->flipX = entity->flipX;
    child->timer = 0x14;
    child->scrollWithBg = 1;
    child->drawFunc = Sprite_DrawEntity;
}

/**
 * @brief Apply stored damage with effect type 0 and flags 1, then
 * select burst CREAKING_SKULL_PROJECTILE_STATE_BURST and play sound 0x76.
 */
void CreakingSkullProjectile_DamagePlayerOnContact(struct Entity *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = HIT_REACTION_KNOCKBACK;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->state = CREAKING_SKULL_PROJECTILE_STATE_BURST;
    PlaySong(SE_PROJECTILE_IMPACT);
}

/**
 * @brief Select burst CREAKING_SKULL_PROJECTILE_STATE_BURST and play sound 0x76.
 */
void CreakingSkullProjectile_OnHit(struct Entity *entity)
{
    entity->state = CREAKING_SKULL_PROJECTILE_STATE_BURST;
    PlaySong(SE_PROJECTILE_IMPACT);
}

/**
 * @brief Load shared graphics and select palette variant 0 for enemy
 * 0x21 or 1 for 0x5C. Return 0 on graphics-slot failure, otherwise
 * attach the sprite, set its draw callback and return 1.
 */
u8 CreakingSkull_LoadGraphics(struct Entity *entity)
{
    s32 gfx = ObjGfx_LoadResource(sCreakingSkullGfx, 0);

    if (gfx < 0)
        return 0;
    if (entity->enemyId == ENEMY_ID_CREAKING_SKULL)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sCreakingSkullPalette, 0);
    else if (entity->enemyId == ENEMY_ID_GIANT_SKELETON)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sCreakingSkullPalette, 1);
    Sprite_Attach(entity, sCreakingSkullSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief Apply root contact damage with effect type 0 and flags 1.
 * Distinct from the joint-part CreakingSkull_OnContact callback.
 */
void CreakingSkull_DamagePlayerOnContact(struct Entity *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = HIT_REACTION_KNOCKBACK;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Resolve and display root body damage, then apply it through
 * the shared resolved-damage helper.
 */
void CreakingSkull_OnHit(struct Entity *entity, s32 attacker, u16 *hit)
{
    s16 damage = Hit_ResolveDamage(entity, (struct Entity *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    Entity_ShowDamage(entity, (s16)damage, 0);
    CreakingSkull_ApplyResolvedDamage(entity, attacker, hit, (s16)damage);
}

/**
 * @brief Giant Skeleton update: same as Creaking Skull.
 */
void EnemyGiantSkeletonUpdate(struct Entity *entity)
{
    EnemyCreakingSkullUpdate(entity);
}

/**
 * @brief Giant Skeleton create: same as Creaking Skull.
 */
void EnemyGiantSkeletonCreate(struct Entity *entity)
{
    EnemyCreakingSkullCreate(entity);
}
