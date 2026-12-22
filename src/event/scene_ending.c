/*
 * Event scene 30 (transformation): fragments, sparks, emitters, orbit rings, center effect and halo, and the transformation update.
 */
#include "scene_ending.h"
#include "core.h"
#include "event_scene_ending.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "gba.h"
#include "entity_util.h"
#include <string.h>
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "scenes_talk_ending.h"
#include "data/graphics.h"
#include "data/scene_data.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "bg_and_collision.h"
#include "syscalls.h"
#include "sound.h"

void EventSceneEnding_UpdateTransformation(struct EwramData_EntityData *entity);

/* entity->subState of EventSceneEnding_PlayTransformation */
enum {
    TRANSFORMATION_SETUP = 0,
    TRANSFORMATION_LOAD_GRAPHICS = 1,
    TRANSFORMATION_FADE_IN = 2,
    TRANSFORMATION_RUN = 3,
    TRANSFORMATION_FADE_OUT = 4,
    TRANSFORMATION_CLEAR = 5,
    TRANSFORMATION_DONE = 6,
};

/* States of PieceEmitter (entity->state). */
enum {
    PIECE_EMITTER_STATE_DELAY = 0,
    PIECE_EMITTER_STATE_EMIT = 1,
};

/* States of EndingFragment (entity->state). */
enum {
    ENDING_FRAGMENT_STATE_RISE = 0,
    ENDING_FRAGMENT_STATE_FLOAT = 1,
    ENDING_FRAGMENT_STATE_DELAY = 2,
    ENDING_FRAGMENT_STATE_FLY_AWAY = 3,
};

/* States of EndingSpark (entity->state). */
enum {
    ENDING_SPARK_STATE_DELAY = 0,
    ENDING_SPARK_STATE_MOVE = 1,
};

static inline void SetBlendAlpha(u16 alpha)
{
    gDisplayRegisters.bldAlpha = alpha;
}
/**
 * @brief Event scene 30 sequence: set up the BG layers and graphics, run
 * EventSceneEnding_UpdateTransformation with brightness fade-in, wait, fade
 * to white and clear the maps; return 1 when done.
 */
s32 EventSceneEnding_PlayTransformation(struct EwramData_EntityData *entity)
{
    s32 done = 0;
    switch (entity->subState)
    {
    case TRANSFORMATION_SETUP:
        if (entity->stage == 0)
        {
            entity->timer = 4;
            entity->stage++;
        }
        gIwramData.dispCnt = 0;
        gDisplayRegisters.bgOfs[0].hOfs = 0;
        gDisplayRegisters.bgOfs[0].vOfs = 0;
        gDisplayRegisters.bgOfs[1].hOfs = 0;
        gDisplayRegisters.bgOfs[1].vOfs = 0;
        gDisplayRegisters.bgOfs[2].hOfs = 0;
        gDisplayRegisters.bgOfs[2].vOfs = 0;
        gDisplayRegisters.bldCnt = 255;
        gDisplayRegisters.bldY = 16;
        SetBlendAlpha(0x1000);
        gEwramData->gameModeCounter = 0;
        gEwramData->gameModeTimer = 0;
        if (--entity->timer == 255)
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            entity->subState = TRANSFORMATION_LOAD_GRAPHICS;
        }
        break;
    case TRANSFORMATION_LOAD_GRAPHICS:
        gIwramData.dispCnt = 0x1E01;
        gDisplayRegisters.bgCnt[1] = 0x1D09;
        gDisplayRegisters.bgCnt[2] = 0x5E80;
        Obj_SetBgLayer(22, 1);
        Obj_SetBgLayer(6, 2);
        Bg_SyncPriorities();
        Gfx_CopyResource(sEventSceneEndingTransformationGfx, (void *)VRAM_BASE, 0);
        Gfx_CopyResource(sSavePointBgResource, (void *)(VRAM_BASE + 0x8000), 0);
        BgPalette_LoadRange(sEventSceneEndingTransformationPalette, 0, 16, 0);
        BgMap_Setup(1, &sEventSceneEndingBgMap, 0, 48);
        BgMap_Setup(2, &sEventSceneEndingTransformationBg2Map, 0, 0);
        entity->subState = TRANSFORMATION_FADE_IN;
        break;
    case TRANSFORMATION_FADE_IN:
        EventSceneEnding_UpdateTransformation(entity);
        EventSceneEnding_UploadFrame();
        gDisplayRegisters.bldY = 16 - (gEwramData->gameModeTimer >> 1);
        if (gDisplayRegisters.bldY)
        {
            if (entity->timer % 8 == 0)
                gEwramData->gameModeTimer++;
        }
        else
        {
            gDisplayRegisters.bldCnt = 0x3F40;
            gEwramData->gameModeTimer = 0;
            entity->subState = TRANSFORMATION_RUN;
        }
        entity->timer++;
        break;
    case TRANSFORMATION_RUN:
        EventSceneEnding_UpdateTransformation(entity);
        EventSceneEnding_UploadFrame();
        if (entity->ext.event30.phase == 10)
        {
            if (gEwramData->gameModeTimer++ > 50)
            {
                gEwramData->gameModeTimer = 0;
                entity->subState = TRANSFORMATION_FADE_OUT;
            }
        }
        break;
    case TRANSFORMATION_FADE_OUT:
        EventSceneEnding_UpdateTransformation(entity);
        EventSceneEnding_UploadFrame();
        if (gEwramData->gameModeTimer++ > 128)
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            BgPalette_StartColorFade(31, 31, 31, 0x10000, 0, 64);
            ObjPalette_StartColorFade(31, 31, 31, 0x10000, 0, 64);
            gEwramData->gameModeTimer = 0;
            entity->subState = TRANSFORMATION_CLEAR;
        }
        break;
    case TRANSFORMATION_CLEAR:
        EventSceneEnding_UpdateTransformation(entity);
        EventSceneEnding_UploadFrame();
        if (++gEwramData->gameModeTimer > 64)
        {
            DMA_FILL_32(3, 0, (void *)(BG_SCREEN_ADDR(29)), 0x800);
            DMA_FILL_32(3, 0, (void *)(BG_SCREEN_ADDR(30)), 0x800);
            DMA_FILL_32(3, 0, (void *)(BG_SCREEN_ADDR(31)), 0x800);
            entity->subState = TRANSFORMATION_DONE;
        }
        break;
    case TRANSFORMATION_DONE:
        done = 1;
        break;
    }
    gEwramData->gameModeCounter++;
    return done;
}

/**
 * @brief Create an effect sprite entity of event scene 30 (graphics
 * sEventSceneEndingGfx, palette 14), optionally with an affine slot at scale
 * 0x12000; return NULL on failure.
 */
struct EwramData_EntityData *EventSceneEnding_CreateEffectSprite(s32 affine)
{
    struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
    if (entity)
    {
        s32 slot = ObjGfx_LoadResource(sEventSceneEndingGfx, 0);
        if (slot < 0)
        {
            EntityDelete(entity);
            return 0;
        }
        entity->basePalette = 14;
        Sprite_Attach(entity, sEventSceneEndingSpriteSheet, slot, 14);
        entity->drawFunc = Sprite_DrawEntity;
        if (affine)
        {
            entity->ext.event30Effect.scale = 0x12000;
            slot = ObjAffine_Alloc(1);
            if (slot < 0)
            {
                EntityDelete(entity);
                return 0;
            }
            entity->affineIndex = slot;
            entity->affine = 1;
            ObjAffine_Set(0x10000, entity->ext.event30Effect.scale, entity->ext.event30Effect.scale, 0, 0, entity->affineIndex);
        }
        entity->spriteLayer = 17;
    }
    return entity;
}

/* Delayed fragments spiral away, alternating their direction of rotation. */
static inline void flashAt(s16 x, s16 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingFlash_Update);
    if (effect)
    {
        if (!Entity_LoadGraphics(effect, sEventSceneEndingGfx, sEventSceneEndingPalette, 0, sEventSceneEndingSpriteSheet))
            EntityDelete(effect);
        else
        {
            effect->posX.part16.integer = x;
            effect->posY.part16.integer = y;
            effect->spriteLayer = 0;
            Anim_StartIndexed(effect, 1, 0, 0);
            Anim_Update(effect);
        }
    }
}
/* Steps of EventSceneEndingOrbitFragment_Update. */
enum {
    EVENT_SCENE_ENDING_ORBIT_STATE_DELAY = 0,
    EVENT_SCENE_ENDING_ORBIT_STATE_MOVE = 1,
};

/**
 * @brief After its delay, flash in and move along its random angle with a
 * trail, then fade out.
 */
void EventSceneEndingOrbitFragment_Update(struct EwramData_EntityData *entity)
{
    s32 stage = entity->state;
    switch (stage)
    {
    case EVENT_SCENE_ENDING_ORBIT_STATE_DELAY:
        if (--entity->timer == 255)
        {
            entity->timer = stage;
            EVENT30_EFFECT_ANGLE(entity) = 0x10000;
            entity->state++;
            entity->stage = stage;
            entity->subState = stage;
            entity->hidden = 0;
            flashAt(entity->posX.part16.integer, entity->posY.part16.integer);
        }
        break;
    case EVENT_SCENE_ENDING_ORBIT_STATE_MOVE:
    {
        u32 angle = (u16)(entity->ext.event30Fragment.phase << 11);
        entity->velX.whole = (Cos(angle) >> 8) << 10;
        entity->velY.whole = (Sin(angle) >> 8) << 10;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        if (++entity->timer > 32)
            entity->spriteLayer = 17;
        else
            entity->spriteLayer = 3;
        if (entity->timer % 2 == 0)
        {
            if (entity->ext.event30Fragment.dir)
            {
                entity->ext.event30Fragment.phase++;
                EVENT30_EFFECT_ANGLE(entity) += 0x200;
            }
            else
            {
                entity->ext.event30Fragment.phase--;
                EVENT30_EFFECT_ANGLE(entity) -= 0x200;
            }
        }
        ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), 0x12000, 0x12000, 0, 0, entity->affineIndex);
        if (entity->timer > 63)
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
        }
        break;
    }
    }
}

/**
 * @brief Spawn the nine delayed fragments of sEventSceneEndingTimedFragments
 * (EventSceneEndingOrbitFragment_Update) around the owner position.
 */
void EventSceneEnding_SpawnOrbitFragments(struct EwramData_EntityData *owner)
{
    const struct TimedFragment *item = sEventSceneEndingTimedFragments;
    s32 index;
    for (index = 0; index < 9; index++, item++)
    {
        struct EwramData_EntityData *entity = EventSceneEnding_CreateEffectSprite(1);
        if (entity)
        {
            entity->updateFunc = EventSceneEndingOrbitFragment_Update;
            entity->posX.part16.integer = owner->ext.event30.centerX + item->x;
            entity->posY.part16.integer = owner->ext.event30.centerY + item->y + 32;
            entity->timer = item->delay;
            entity->animFrame = item->frame;
            entity->ext.event30Fragment.phase = RandomNumberGenerator();
            entity->ext.event30Fragment.dir = index & 1;
            entity->ext.event30Fragment.index = index;
            entity->hidden = 1;
        }
    }
}

/* The halfword over enemyFlags / floorFlags holds the drift angle of the fragments. */
#define DRIFT_ANGLE(e) (*(u16 *)&(e)->enemyFlags)

/**
 * @brief Fall, then bob on a sine until the owner sets flag 2, then leave.
 */
void EventSceneEndingFloatingFragment_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 stage = entity->state;
    s32 state = (u8)stage;
    if (state == ENDING_FRAGMENT_STATE_RISE)
    {
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (--entity->timer == 255)
        {
            entity->state = stage + 1;
            entity->stage = state;
            entity->subState = state;
            entity->accelY.whole = state;
            entity->velY.whole = state;
        }
    }
    else if (state == ENDING_FRAGMENT_STATE_FLOAT)
    {
        entity->velY.whole = Cos(entity->ext.event30Fragment.phase) / 4;
        entity->ext.event30Fragment.phase += 0x400;
        entity->posY.whole += entity->velY.whole;
        if (owner->attack & 2)
        {
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            entity->timer = RandomNumberGenerator() % 32;
        }
    }
    else if (state == ENDING_FRAGMENT_STATE_DELAY)
    {
        if (--entity->timer == 255)
        {
            entity->timer = 18;
            entity->state = stage + 1;
            entity->stage = 0;
            entity->subState = 0;
        }
    }
    else if (state == ENDING_FRAGMENT_STATE_FLY_AWAY)
    {
        if (entity->stage == 0)
            entity->stage++;
        if (!Entity_StepTowardPoint(entity, 0x780000, 0x500000, 4))
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            return;
        }
        if (entity->timer)
        {
            entity->ext.event30Effect.scale -= 0x1000;
            entity->timer--;
        }
    }
    if (entity->state == ENDING_FRAGMENT_STATE_FLOAT)
    {
        entity->velX.whole = Cos(DRIFT_ANGLE(entity)) * 2;
        entity->velY.whole = Sin(DRIFT_ANGLE(entity)) * 2;
        DRIFT_ANGLE(entity) += 0x155;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velY.whole += entity->accelY.whole;
    ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), entity->ext.event30Effect.scale, entity->ext.event30Effect.scale, 0, 0, entity->affineIndex);
    EVENT30_EFFECT_ANGLE(entity) += 0x200;
}

/**
 * @brief Spawn a falling then floating fragment
 * (EventSceneEndingFloatingFragment_Update) at (x, y) with a random frame.
 */
void EventSceneEnding_SpawnFloatingFragment(struct EwramData_EntityData *owner, s16 x, s16 y, s32 alternate)
{
    struct EwramData_EntityData *entity = EventSceneEnding_CreateEffectSprite(1);
    if (entity)
    {
        u16 flags;

        entity->updateFunc = EventSceneEndingFloatingFragment_Update;
        ENTITY_PARENT_INDEX(entity) = ENTITY_INDEX(owner);
        entity->ext.event30Effect.scale = 0x12000;
        entity->posX.part16.integer = x;
        entity->posY.part16.integer = y;
        entity->velX.whole = 0;
        entity->velY.whole = Q16(0.25);
        entity->accelX.whole = 0;
        entity->accelY.whole = 0x800;
        entity->spriteLayer = 17;
        entity->timer = 20;
        entity->group = 1;
        if (!alternate)
            entity->animFrame = RandomNumberGenerator() % 5 + 9;
        else
            entity->animFrame = RandomNumberGenerator() % 7 + 2;
        /* Start the drift angle at 0x8000. */
        flags = 0x8000;
        DRIFT_ANGLE(entity) = flags;
    }
}

/**
 * @brief Spawn a drifting fragment (EventSceneEndingEffect_UpdateBallistic) at
 * (x, y), mirrored when reverse is set.
 */
struct EwramData_EntityData *EventSceneEnding_SpawnDriftFragment(s16 x, s16 y, s32 reverse, s32 alternate)
{
    struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(0);
    struct FragmentFrames frames = sEventSceneEndingFragmentFrames;
    if (effect)
    {
        effect->updateFunc = EventSceneEndingEffect_UpdateBallistic;
        effect->posX.part16.integer = x;
        effect->posY.part16.integer = y;
        effect->velX.whole = Q16(3);
        effect->velY.whole = -Q16(0.5);
        effect->accelX.whole = 0x800;
        effect->accelY.whole = -0x100;
        if (reverse)
        {
            effect->velX.whole = -effect->velX.whole;
            effect->velY.whole = -effect->velY.whole;
            effect->accelX.whole = -effect->accelX.whole;
            effect->accelY.whole = -effect->accelY.whole;
        }
        effect->timer = 64;
        effect->spriteLayer = 3;
        if (!alternate)
            effect->animFrame = frames.frame[RandomNumberGenerator() % 3];
        else
            effect->animFrame = RandomNumberGenerator() % 7 + 2;
        effect->group = 128;
    }
    return effect;
}

/**
 * @brief After its delay, show the spark and move it with acceleration; delete
 * outside the box.
 */
void EventSceneEndingSpark_Update(struct EwramData_EntityData *entity)
{
    if (entity->state == ENDING_SPARK_STATE_DELAY)
    {
        if (--entity->timer == 255)
        {
            entity->hidden = 0;
            entity->state++;
        }
    }
    else if (entity->state == ENDING_SPARK_STATE_MOVE)
    {
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        if (!Entity_IsInActiveArea(entity))
            entity->deleteRequested = 1;
    }
}

/* Initial flash followed by three delayed, randomly varied fragments. */
static inline void flashAt2(s16 x, s16 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingFlash_Update);
    if (effect)
    {
        if (!Entity_LoadGraphics(effect, sEventSceneEndingGfx, sEventSceneEndingPalette, 0, sEventSceneEndingSpriteSheet))
            EntityDelete(effect);
        else
        {
            effect->posX.part16.integer = x;
            effect->posY.part16.integer = y;
            effect->spriteLayer = 0;
            Anim_StartIndexed(effect, 0, 0, 0);
            Anim_Update(effect);
        }
    }
}
/**
 * @brief Flash at (x, y) and spawn three delayed sparks around it.
 */
void EventSceneEnding_SpawnSparkBurst(s16 x, s16 y)
{
    struct BurstFrames frames = sEventSceneEndingBurstFrames;
    s32 count;
    flashAt2(x, y);
    for (count = 0; count < 3; count++)
    {
        struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(0);
        if (effect)
        {
            effect->updateFunc = EventSceneEndingSpark_Update;
            effect->posX.part16.integer = (u16)((u16)x + 4) - (RandomNumberGenerator() % 8);
            effect->posY.part16.integer = (u16)y + 4 - (RandomNumberGenerator() % 8);
            effect->velY.whole = 0x14000 - (RandomNumberGenerator() & 0x7FFF);
            effect->accelY.whole = (RandomNumberGenerator() & 0x7FF) + 0x800;
            effect->velY.whole /= 8;
            effect->accelY.whole /= 8;
            effect->spriteLayer = 3;
            effect->animFrame = frames.frame[RandomNumberGenerator() % 3];
            effect->group = 128;
            effect->hidden = 1;
            effect->timer = RandomNumberGenerator() % 20 + 32;
        }
    }
}

/* Initial flash followed by three delayed, randomly varied fragments. */
static inline void flashAt3(s16 x, s16 y, s32 animation)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingFlash_Update);
    if (effect)
    {
        if (!Entity_LoadGraphics(effect, sEventSceneEndingGfx, sEventSceneEndingPalette, 0, sEventSceneEndingSpriteSheet))
            EntityDelete(effect);
        else
        {
            effect->posX.part16.integer = x;
            effect->posY.part16.integer = y;
            effect->spriteLayer = 0;
            Anim_StartIndexed(effect, animation, 0, 0);
            Anim_Update(effect);
        }
    }
}
/**
 * @brief Flash at (x, y) with a random animation and spawn two delayed sparks
 * around it.
 */
void EventSceneEnding_SpawnSparkBurstSmall(s16 x, s16 y)
{
    struct BurstFrames frames = sEventSceneEndingBurstFrames;
    struct BurstAnimations animations = sEventSceneEndingBurstAnimations;
    s32 count;
    flashAt3(x, y, animations.frame[RandomNumberGenerator() % 5]);
    for (count = 0; count < 2; count++)
    {
        struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(0);
        if (effect)
        {
            effect->updateFunc = EventSceneEndingSpark_Update;
            effect->posX.part16.integer = (u16)((u16)x + 4) - (RandomNumberGenerator() % 8);
            effect->posY.part16.integer = (u16)y + 4 - (RandomNumberGenerator() % 8);
            effect->velY.whole = 0x14000 - (RandomNumberGenerator() & 0x7FFF);
            effect->accelY.whole = (RandomNumberGenerator() & 0x7FF) + 0x800;
            effect->velY.whole /= 8;
            effect->accelY.whole /= 8;
            effect->spriteLayer = 3;
            effect->animFrame = frames.frame[RandomNumberGenerator() % 3];
            effect->group = 128;
            effect->hidden = 1;
            effect->timer = RandomNumberGenerator() % 8;
        }
    }
}

/* Play fifteen timed burst positions; the state selects the burst variant. */
static inline void flashAt4(s16 x, s16 y, s32 animation)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingFlash_Update);
    if (effect)
    {
        if (!Entity_LoadGraphics(effect, sEventSceneEndingGfx, sEventSceneEndingPalette, 0, sEventSceneEndingSpriteSheet))
            EntityDelete(effect);
        else
        {
            effect->posX.part16.integer = x;
            effect->posY.part16.integer = y;
            effect->spriteLayer = 0;
            Anim_StartIndexed(effect, animation, 0, 0);
            Anim_Update(effect);
        }
    }
}
/* States of the EventSceneEndingEmitterA..E callbacks (entity->state); stage is the index of the step. */
enum {
    ENDING_EMITTER_STATE_NEXT_STEP = 0,
    ENDING_EMITTER_STATE_DELAY = 1,
    ENDING_EMITTER_STATE_SPAWN = 2,
};

/**
 * @brief Emitter callback 0 of EventSceneEnding_UpdateTransformation: after the
 * step delays of sEventSceneEndingBurstPositions spawn spark bursts at the
 * listed positions.
 */
void EventSceneEndingEmitterA_Update(struct EwramData_EntityData *entity)
{
    struct BurstPosition positions[15];
    s32 stage;
    memcpy(positions, sEventSceneEndingBurstPositions, sizeof(positions));
    stage = entity->state;
    if ((u8)stage == ENDING_EMITTER_STATE_NEXT_STEP)
    {
        entity->timer = positions[entity->stage].delay;
        entity->state = stage + 1;
    }
    else if ((u8)stage == ENDING_EMITTER_STATE_DELAY)
    {
        if (--entity->timer == 255)
            entity->state = stage + 1;
    }
    else
    {
        s32 parity = 1;
        parity &= stage;
        if (parity)
        {
            EventSceneEnding_SpawnSparkBurst((s16)(positions[entity->stage].x + entity->posX.part16.integer),
                (s16)(positions[entity->stage].y + entity->posY.part16.integer));
        }
        else
        {
            flashAt4((s16)(positions[entity->stage].x + entity->posX.part16.integer),
                (s16)(positions[entity->stage].y + entity->posY.part16.integer), RandomNumberGenerator() % 4);
        }
        entity->state = ENDING_EMITTER_STATE_NEXT_STEP;
        entity->stage++;
    }
    if (entity->stage == 15)
        entity->deleteRequested = 1;
}

/**
 * @brief Emitter callback 1: step through sEventSceneEndingEmitterBSteps
 * spawning small spark bursts.
 */
void EventSceneEndingEmitterB_Update(struct EwramData_EntityData *entity)
{
    struct EffectStep steps[10];
    s32 stage;
    memcpy(steps, sEventSceneEndingEmitterBSteps, sizeof(steps));
    stage = entity->state;
    if ((u8)stage == ENDING_EMITTER_STATE_NEXT_STEP)
    {
        entity->timer = steps[entity->stage].delay;
        entity->state = stage + 1;
    }
    else if ((u8)stage == ENDING_EMITTER_STATE_DELAY)
    {
        if (--entity->timer == 255)
            entity->state = stage + 1;
    }
    else
    {
        u32 random = RandomNumberGenerator();
        s32 x, y;
        struct EffectStep *step;
        u16 *coordinate;
        step = &steps[entity->stage];
        coordinate = &entity->posX.part16.integer;
        x = *coordinate;
        x += step->x;
        random = (random & 3) - 2;
        x -= random;
        x = (u32)x << 16;
        x >>= 16;
        random = RandomNumberGenerator();
        step = &steps[entity->stage];
        coordinate = (u16 *)&entity->posY.part16.integer;
        y = step->y + *coordinate;
        random = (random & 3) - 2;
        y = (s16)(y - random);
        EventSceneEnding_SpawnSparkBurstSmall(x, y);
        entity->state = ENDING_EMITTER_STATE_NEXT_STEP;
        entity->stage++;
    }
    if (entity->stage == 10)
        entity->deleteRequested = 1;
}

/**
 * @brief Emitter callback 2: step through sEventSceneEndingEmitterCSequence
 * spawning spark bursts.
 */
void EventSceneEndingEmitterC_Update(struct EwramData_EntityData *entity)
{
    struct EffectSequence sequence = sEventSceneEndingEmitterCSequence;
    s32 stage = entity->state;
    if ((u8)stage == ENDING_EMITTER_STATE_NEXT_STEP)
    {
        entity->timer = sequence.steps[entity->stage].delay;
        entity->state = stage + 1;
    }
    else if ((u8)stage == ENDING_EMITTER_STATE_DELAY)
    {
        if (--entity->timer == 255)
            entity->state = stage + 1;
    }
    else
    {
        struct EffectStep *step = &sequence.steps[entity->stage];
        EventSceneEnding_SpawnSparkBurst(step->x + entity->posX.part16.integer, step->y + (u16)entity->posY.part16.integer);
        entity->state = ENDING_EMITTER_STATE_NEXT_STEP;
        entity->stage++;
    }
    if (entity->stage == 5)
        entity->deleteRequested = 1;
}

/**
 * @brief Emitter callback 3: step through sEventSceneEndingEmitterDSteps
 * spawning small spark bursts.
 */
void EventSceneEndingEmitterD_Update(struct EwramData_EntityData *entity)
{
    struct EffectStep steps[10];
    s32 stage;
    memcpy(steps, sEventSceneEndingEmitterDSteps, sizeof(steps));
    stage = entity->state;
    if ((u8)stage == ENDING_EMITTER_STATE_NEXT_STEP)
    {
        entity->timer = steps[entity->stage].delay;
        entity->state = stage + 1;
    }
    else if ((u8)stage == ENDING_EMITTER_STATE_DELAY)
    {
        if (--entity->timer == 255)
            entity->state = stage + 1;
    }
    else
    {
        u32 random = RandomNumberGenerator();
        s32 x, y;
        struct EffectStep *step;
        u16 *coordinate;
        step = &steps[entity->stage];
        coordinate = &entity->posX.part16.integer;
        x = *coordinate;
        x += step->x;
        random = (random & 3) - 2;
        x -= random;
        x = (u32)x << 16;
        x >>= 16;
        random = RandomNumberGenerator();
        step = &steps[entity->stage];
        coordinate = (u16 *)&entity->posY.part16.integer;
        y = step->y + *coordinate;
        random = (random & 3) - 2;
        y = (s16)(y - random);
        EventSceneEnding_SpawnSparkBurstSmall(x, y);
        entity->state = ENDING_EMITTER_STATE_NEXT_STEP;
        entity->stage++;
    }
    if (entity->stage == 10)
        entity->deleteRequested = 1;
}

/**
 * @brief Emitter callback 4: step through sEventSceneEndingEmitterESequence
 * spawning flashes.
 */
void EventSceneEndingEmitterE_Update(struct EwramData_EntityData *entity)
{
    struct EffectSequence sequence = sEventSceneEndingEmitterESequence;
    s32 stage = entity->state;
    if ((u8)stage == ENDING_EMITTER_STATE_NEXT_STEP)
    {
        entity->timer = sequence.steps[entity->stage].delay;
        entity->state = stage + 1;
    }
    else if ((u8)stage == ENDING_EMITTER_STATE_DELAY)
    {
        if (--entity->timer == 255)
            entity->state = stage + 1;
    }
    else
    {
        struct EffectStep *step = &sequence.steps[entity->stage];
        s32 x = (s16)(step->x + entity->posX.part16.integer);
        s32 y = (s16)(step->y + (u16)entity->posY.part16.integer);
        u32 animation = RandomNumberGenerator() & 3;
        struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingFlash_Update);
        if (effect)
        {
            if (!Entity_LoadGraphics(effect, sEventSceneEndingGfx, sEventSceneEndingPalette, 0, sEventSceneEndingSpriteSheet))
                EntityDelete(effect);
            else
            {
                effect->posX.part16.integer = x;
                effect->posY.part16.integer = y;
                effect->spriteLayer = 0;
                Anim_StartIndexed(effect, animation, 0, 0);
                Anim_Update(effect);
            }
        }
        entity->state = ENDING_EMITTER_STATE_NEXT_STEP;
        entity->stage++;
    }
    if (entity->stage == 5)
        entity->deleteRequested = 1;
}

static inline void EndingPiece_SetMotion(struct EwramData_EntityData *entity, u32 variant, s32 xSpeed, s32 ySpeed)
{
    entity->accelX.whole = 0x800;
    entity->accelY.whole = -0x100;
    entity->velX.whole = (variant + 1) * xSpeed;
    entity->velY.whole = (variant + 1) * ySpeed;
}
/**
 * @brief After its delay, spawn spinning pieces
 * (EventSceneEndingEffect_UpdateSpinning) with random frames.
 */
void EventSceneEndingPieceEmitter_Update(struct EwramData_EntityData *entity)
{
    u8 frames[4];
    u32 variant;
    memcpy(frames, sEventSceneEndingPieceEmitterFrames, 4);
    variant = RandomNumberGenerator() % 3;
    switch (entity->state)
    {
    case PIECE_EMITTER_STATE_DELAY:
        if (entity->timer == 0)
            entity->state = PIECE_EMITTER_STATE_EMIT;
        else
            entity->timer--;
        break;
    case PIECE_EMITTER_STATE_EMIT:
    {
        struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(1);
        if (effect)
        {
            effect->updateFunc = EventSceneEndingEffect_UpdateSpinning;
            effect->posX.part16.integer = (u16)(entity->posX.part16.integer + 8) - (RandomNumberGenerator() % 16);
            effect->posY.part16.integer = (u16)entity->posY.part16.integer + 8 - (RandomNumberGenerator() % 16);
            EndingPiece_SetMotion(effect, variant, 0x18000, -0x4000);
            effect->spriteLayer = 3;
            effect->animFrame = frames[entity->stage];
            effect->ext.event30Effect.spin = 0x400;
            effect->ext.event30Effect.scale = 0x10000;
            entity->stage++;
            entity->state = PIECE_EMITTER_STATE_DELAY;
            entity->timer = 4;
        }
        break;
    }
    }
    if (entity->stage == 4)
        entity->deleteRequested = 1;
}

/* States of EventSceneEndingOrbitRing (entity->state). */
enum {
    ENDING_RING_STATE_ORBIT = 0,
    ENDING_RING_STATE_SCATTER = 1,
    ENDING_RING_STATE_FLY_AWAY = 2,
};

/**
 * @brief Place a ring point on its ellipse around its centre and follow the
 * owner phases.
 */
void EventSceneEndingOrbitRing_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 stage = entity->state;
    if ((u8)stage == ENDING_RING_STATE_ORBIT)
    {
        u32 angle = entity->ext.event30Ring.angle;
        Cos(angle);
        Sin(entity->ext.event30Ring.angle);
        entity->posX.part16.integer = entity->ext.event30Ring.centerX;
        entity->posY.part16.integer = entity->ext.event30Ring.centerY;
        entity->posX.part16.integer += (Cos(entity->ext.event30Ring.angle) * entity->ext.event30Ring.radiusX) >> 13;
        entity->posY.part16.integer += (Sin(entity->ext.event30Ring.angle) * entity->ext.event30Ring.radiusY) >> 13;
        entity->velX.whole = Cos(entity->ext.event30Ring.angle) >> 1;
        entity->velY.whole = Sin(entity->ext.event30Ring.angle) >> 1;
        entity->posX.whole += entity->ext.event30Ring.spread * entity->velX.whole;
        entity->posY.whole += entity->ext.event30Ring.spread * entity->velY.whole;
        if (entity->timer-- % 2 == 0)
            entity->ext.event30Ring.spread++;
        entity->ext.event30Ring.angle += 32;
        if (owner->attack & 2)
        {
            u32 index;
            entity->velX.whole = Cos(entity->ext.event30Ring.angle) >> 2;
            entity->velY.whole = Sin(entity->ext.event30Ring.angle) >> 2;
            entity->state++;
            index = entity->ext.event30Ring.index;
            entity->timer = (6 - (index >> 2)) * index;
        }
    }
    else if ((u8)stage == ENDING_RING_STATE_SCATTER)
    {
        if (--entity->timer == 255)
        {
            entity->state = stage + 1;
            entity->timer = 0;
        }
        else
        {
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += entity->velY.whole;
        }
    }
    else
    {
        if (Entity_StepTowardPoint(entity, 0x780000, 0x500000, 3))
        {
            if (entity->ext.event30Effect.scale)
                entity->ext.event30Effect.scale -= 0x1000;
        }
        else
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
        }
    }
    ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), entity->ext.event30Effect.scale, entity->ext.event30Effect.scale, 0, 0, entity->affineIndex);
}

/**
 * @brief Spawn the twenty ring points of sEventSceneEndingOrbitPoints
 * (EventSceneEndingOrbitRing_Update) around (x, y).
 */
void EventSceneEnding_SpawnOrbitRing(struct EwramData_EntityData *owner, s16 x, s16 y)
{
    struct EndingOrbitPoint points[20];
    struct EndingOrbitPoint *point;
    s32 index;
    memcpy(points, sEventSceneEndingOrbitPoints, sizeof(points));
    index = 0;
    point = points;
    do
    {
        struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(1);
        if (effect)
        {
            u32 random, radius;
            u8 *radiusX, *radiusY;
            Cos(point->angle);
            Sin(point->angle);
            effect->updateFunc = EventSceneEndingOrbitRing_Update;
            ENTITY_PARENT_INDEX(effect) = ENTITY_INDEX(owner);
            effect->ext.event30Ring.index = index;
            effect->ext.event30Ring.centerX = x;
            effect->ext.event30Ring.centerY = y;
            radius = point->radiusX;
            radiusX = &effect->ext.event30Ring.radiusX;
            *radiusX = radius;
            radius = point->radiusY >> 1;
            radiusY = &effect->ext.event30Ring.radiusY;
            *radiusY = radius;
            random = (RandomNumberGenerator() & 0xFFF) + 640;
            effect->ext.event30Ring.angle = point->angle - random;
            EVENT30_EFFECT_ANGLE(effect) = 0;
            effect->ext.event30Ring.size = 1;
            effect->posX.part16.integer = effect->ext.event30Ring.centerX;
            effect->posY.part16.integer = effect->ext.event30Ring.centerY;
            effect->posX.part16.integer += (Cos(effect->ext.event30Ring.angle) * *radiusX) >> 13;
            effect->posY.part16.integer += (Sin(effect->ext.event30Ring.angle) * *radiusY) >> 13;
            effect->ext.event30Ring.spread = 0;
            effect->velX.whole = Cos(effect->ext.event30Ring.angle) >> 8;
            effect->velY.whole = Sin(effect->ext.event30Ring.angle) >> 8;
            effect->ext.event30Effect.scale = 0x10000;
            effect->ext.event30Ring.size = point->scale * 2;
            effect->timer = index - 128 - index / 5;
            effect->spriteLayer = 17;
            effect->animFrame = RandomNumberGenerator() % 3 + 10;
        }
        point++;
        index++;
    } while (index <= 19);
}

/**
 * @brief Unreferenced variant of EventSceneEndingPieceEmitter_Update using
 * EventSceneEndingEffect_UpdateSpinningKeepSlot.
 */
void EventSceneEndingPieceEmitterAlt_Update(struct EwramData_EntityData *entity)
{
    u8 frames[5];
    u32 variant;
    memcpy(frames, sEventSceneEndingPieceEmitterAltFrames, 5);
    variant = RandomNumberGenerator() % 3;
    switch (entity->state)
    {
    case PIECE_EMITTER_STATE_DELAY:
        if (entity->timer == 0)
            entity->state = PIECE_EMITTER_STATE_EMIT;
        else
            entity->timer--;
        break;
    case PIECE_EMITTER_STATE_EMIT:
    {
        struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(1);
        if (effect)
        {
            effect->updateFunc = EventSceneEndingEffect_UpdateSpinningKeepSlot;
            effect->posX.part16.integer = (u16)(entity->posX.part16.integer + 8) - (RandomNumberGenerator() % 16);
            effect->posY.part16.integer = (u16)entity->posY.part16.integer + 8 - (RandomNumberGenerator() % 16);
            EndingPiece_SetMotion(effect, variant, 0x18000, -0x4000);
            effect->spriteLayer = 17;
            effect->animFrame = frames[entity->stage];
            effect->ext.event30Effect.spin = 0x200;
            effect->ext.event30Effect.scale = (variant + 1) * 0x9000;
            entity->stage++;
            entity->state = PIECE_EMITTER_STATE_DELAY;
            entity->timer = 16;
        }
        break;
    }
    }
    if (entity->stage == 5)
        entity->deleteRequested = 1;
}

/**
 * @brief Unreferenced: as EventSceneEnding_SpawnDriftFragment with a faster
 * horizontal start velocity.
 */
struct EwramData_EntityData *EventSceneEnding_SpawnFastDriftFragment(u16 x, u16 y, s32 reverse, s32 alternate)
{
    struct EwramData_EntityData *effect = EventSceneEnding_CreateEffectSprite(0);
    struct FragmentFrames frames = sEventSceneEndingFragmentFrames;
    if (effect)
    {
        effect->updateFunc = EventSceneEndingEffect_UpdateBallistic;
        effect->posX.part16.integer = x;
        effect->posY.part16.integer = y;
        effect->velX.whole = Q16(6);
        effect->velY.whole = 0;
        effect->accelX.whole = 0x800;
        effect->accelY.whole = -0x100;
        if (reverse)
        {
            effect->velX.whole = -effect->velX.whole;
            effect->velY.whole = -effect->velY.whole;
            effect->accelX.whole = -effect->accelX.whole;
            effect->accelY.whole = -effect->accelY.whole;
        }
        effect->timer = 64;
        effect->spriteLayer = 3;
        if (!alternate)
            effect->animFrame = frames.frame[RandomNumberGenerator() % 3];
        else
            effect->animFrame = RandomNumberGenerator() % 7 + 2;
        effect->group = 128;
    }
    return effect;
}

/* Steps of EventSceneEndingCenterEffect_Update. */
enum {
    EVENT_SCENE_ENDING_CENTER_STATE_SHAKE = 0,
    EVENT_SCENE_ENDING_CENTER_STATE_SWAY = 1,
    EVENT_SCENE_ENDING_CENTER_STATE_DRIFT = 2,
    EVENT_SCENE_ENDING_CENTER_STATE_FLY_AWAY = 3,
};

/**
 * @brief Central effect: follow the owner timer, spawn spark bursts at set
 * times and scale with the owner radius.
 */
void EventSceneEndingCenterEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 offsets[21];
    s32 stage;
    u32 radius;
    s32 scale;
    s32 dx;
    memcpy(offsets, sEventSceneEndingCenterEffectOffsets, sizeof(offsets));
    stage = entity->state;
    switch (stage)
    {
    case EVENT_SCENE_ENDING_CENTER_STATE_SHAKE:
        if (owner->ext.event30.timer == 263)
            EventSceneEnding_SpawnSparkBurst(entity->posX.part16.integer, (s16)(entity->posY.part16.integer + 16));
        if (owner->ext.event30.timer == 255)
        {
            entity->timer = stage;
            entity->state += 2;
            EVENT30_EFFECT_ANGLE(entity) = -0x800;
            entity->velX.whole = 0x600;
            entity->velY.whole = stage;
            entity->accelX.whole = 24;
            entity->accelY.whole = -8;
            break;
        }
        if (entity->timer < 30)
            entity->timer++;
        entity->posX.part16.integer = (owner->ext.event30.jitterX - 24) + owner->ext.event30.centerX;
        entity->posY.part16.integer = (owner->ext.event30.centerY - 72) + owner->ext.event30.jitterY + (u8)(entity->timer / 10);
        break;
    case EVENT_SCENE_ENDING_CENTER_STATE_SWAY:
        if (entity->timer < 20)
            entity->timer++;
        if (owner->ext.event30.timer == 160)
        {
            entity->timer = 0;
            entity->state++;
            break;
        }
        dx = owner->ext.event30.jitterX;
        dx -= 24;
        entity->posX.part16.integer = dx + owner->ext.event30.centerX + offsets[entity->timer];
        entity->posY.part16.integer = (owner->ext.event30.centerY - 72) + owner->ext.event30.jitterY + (u8)(entity->timer / 10);
        break;
    case EVENT_SCENE_ENDING_CENTER_STATE_DRIFT:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        entity->ext.event30Effect.spin = -16;
        EVENT30_EFFECT_ANGLE(entity) += (s16)entity->ext.event30Effect.spin--;
        if (owner->ext.event30.timer == 0)
        {
            entity->timer = 0;
            entity->state++;
        }
        else
            entity->timer--;
        break;
    case EVENT_SCENE_ENDING_CENTER_STATE_FLY_AWAY:
        if ((entity->timer & 1) == 0 && entity->timer < 40 && entity->timer > 24)
        {
            s32 x = (s16)((entity->posX.part16.integer + 4) - (RandomNumberGenerator() & 7));
            s32 y = (s16)((entity->posY.part16.integer + 4) - (RandomNumberGenerator() & 7));
            EventSceneEnding_SpawnDriftFragment(x, y, 0, 0);
        }
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        if ((s8)entity->timer >= 0)
            entity->timer++;
        if (entity->timer == 72)
        {
            entity->velX.whole = Q16(1);
            entity->velY.whole = -0x1200;
            entity->accelX.whole = Q16(0.125);
            entity->accelY.whole = -0x200;
        }
        EVENT30_EFFECT_ANGLE(entity) += entity->ext.event30Effect.spin;
        if (entity->ext.event30Effect.spin > -576)
            entity->ext.event30Effect.spin--;
        if ((s16)entity->posX.part16.integer > 271)
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
        }
        break;
    }
    radius = owner->ext.event30.scale;
    scale = 0x100;
    scale -= radius;
    scale <<= 8;
    scale += 0x10000;
    entity->ext.event30Effect.scale = scale;
    ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), scale, scale, 0, 0, entity->affineIndex);
}

/**
 * @brief Create the central effect sprite (EventSceneEndingCenterEffect_Update)
 * attached to the owner.
 */
void EventSceneEnding_CreateCenterEffect(struct EwramData_EntityData *owner)
{
    EntityFunc callback = EventSceneEndingCenterEffect_Update;
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, callback);
    if (effect)
    {
        s32 slot = ObjGfx_LoadResource(sEventSceneEndingGfx, 0);
        if (slot < 0)
        {
            EntityDelete(effect);
            return;
        }
        effect->basePalette = 14;
        Sprite_Attach(effect, sEventSceneEndingSpriteSheet, slot, 14);
        effect->drawFunc = Sprite_DrawEntity;
        ENTITY_PARENT_INDEX(effect) = ENTITY_INDEX(owner);
        effect->ext.event30Effect.scale = 0x1A000;
        slot = ObjAffine_Alloc(1);
        if (slot < 0)
        {
            EntityDelete(effect);
            return;
        }
        effect->affineIndex = slot;
        effect->affine = 1;
        ObjAffine_Set(0x10000, effect->ext.event30Effect.scale, effect->ext.event30Effect.scale, 0, 0, effect->affineIndex);
        effect->updateFunc = callback;
        effect->timer = 32;
        effect->ext.event30Effect.unused_4FC = 0;
        effect->posX.part16.integer = 130;
        effect->posY.part16.integer = 28;
        effect->velX.whole = -0x800;
        effect->velY.whole = 0x800;
        effect->accelX.whole = -0x100;
        effect->accelY.whole = 0x100;
        effect->ext.event30Effect.spin = (s16)0xFE00;
        effect->spriteLayer = 3;
        effect->animFrame = 0;
    }
}

/* Follow the parent, release, accelerate and retire the affine effect. */
#define ATTACH_X(e, p) ((e)->posX.part16.integer = (p->ext.event30.jitterX - 48) + p->ext.event30.centerX)
#define ATTACH_Y(e, p) ((e)->posY.part16.integer = (s16)(p->ext.event30.jitterY + 8) + p->ext.event30.centerY)
/* Steps of EventSceneEndingHalo_Update. */
enum {
    EVENT_SCENE_ENDING_HALO_STATE_FOLLOW = 0,
    EVENT_SCENE_ENDING_HALO_STATE_SHRINK = 1,
    EVENT_SCENE_ENDING_HALO_STATE_FLY_AWAY = 2,
};

/**
 * @brief Halo: follow the owner, switch frame and scale with the owner radius.
 */
void EventSceneEndingHalo_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 stage = entity->state;
    s32 scale;
    u32 radius;
    switch (stage)
    {
    case EVENT_SCENE_ENDING_HALO_STATE_FOLLOW:
        if (owner->ext.event30.timer == 160)
            entity->animFrame = 1;
        if (owner->ext.event30.timer == 0)
        {
            entity->timer = stage;
            entity->state++;
        }
        else
            entity->timer--;
        ATTACH_X(entity, owner);
        ATTACH_Y(entity, owner);
        radius = owner->ext.event30.scale;
        scale = 0x100;
        scale -= radius;
        scale <<= 8;
        scale += 0x10000;
        entity->ext.event30Effect.scale = scale;
        ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), scale, scale, 0, 0, entity->affineIndex);
        break;
    case EVENT_SCENE_ENDING_HALO_STATE_SHRINK:
        ATTACH_X(entity, owner);
        ATTACH_Y(entity, owner);
        if (entity->ext.event30Effect.scale != 0x12000)
            entity->ext.event30Effect.scale -= 0x400;
        if (++entity->timer == 81)
        {
            entity->animFrame = stage;
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
        }
        radius = owner->ext.event30.scale;
        scale = 0x100;
        scale -= radius;
        scale <<= 8;
        scale += 0x10000;
        entity->ext.event30Effect.scale = scale;
        ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), scale, scale, 0, 0, entity->affineIndex);
        break;
    case EVENT_SCENE_ENDING_HALO_STATE_FLY_AWAY:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        radius = owner->ext.event30.scale;
        scale = 0x100;
        scale -= radius;
        scale <<= 8;
        scale += 0x10000;
        entity->ext.event30Effect.scale = scale;
        ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), scale, scale, 0, 0, entity->affineIndex);
        if (entity->timer == 104)
        {
            entity->velX.whole = -Q16(4);
            entity->velY.whole = Q16(1);
            entity->accelX.whole = -Q16(1);
            entity->accelY.whole = 0x800;
            entity->ext.event30Effect.spin = 0x400;
        }
        else
            entity->timer++;
        EVENT30_EFFECT_ANGLE(entity) += entity->ext.event30Effect.spin;
        if ((s16)entity->posX.part16.integer < -32)
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
        }
        break;
    }
}

/**
 * @brief Create the halo sprite (EventSceneEndingHalo_Update) attached to the
 * owner.
 */
void EventSceneEnding_CreateHalo(struct EwramData_EntityData *owner)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingHalo_Update);
    if (effect)
    {
        s32 slot = ObjGfx_LoadResource(sEventSceneEndingGfx, 0);
        if (slot < 0)
        {
            EntityDelete(effect);
            return;
        }
        effect->basePalette = 14;
        Sprite_Attach(effect, sEventSceneEndingSpriteSheet, slot, 14);
        effect->drawFunc = Sprite_DrawEntity;
        ENTITY_PARENT_INDEX(effect) = ENTITY_INDEX(owner);
        effect->ext.event30Effect.scale = 0x1A000;
        slot = ObjAffine_Alloc(1);
        if (slot < 0)
        {
            EntityDelete(effect);
            return;
        }
        effect->affineIndex = slot;
        effect->affine = 1;
        ObjAffine_Set(0x10000, effect->ext.event30Effect.scale, effect->ext.event30Effect.scale, 0, 0, effect->affineIndex);
        effect->ext.event30Fragment.phase = 0;
        effect->posX.part16.integer = (owner->ext.event30.jitterX - 48) + owner->ext.event30.centerX;
        effect->posY.part16.integer = (s16)(owner->ext.event30.jitterY + 8) + owner->ext.event30.centerY;
        effect->velX.whole = -1000;
        effect->velY.whole = 0x1000;
        effect->accelX.whole = -0x800;
        effect->accelY.whole = 0x600;
        EVENT30_EFFECT_ANGLE(effect) = 0;
        effect->ext.event30Effect.spin = (s16)0xFF56;
        effect->spriteLayer = 3;
        effect->animFrame = 24;
    }
}

/**
 * @brief Advance the six-step BG/OBJ palette transition of
 * sEventSceneEndingPaletteTransitions by its durations.
 */
void EventSceneEnding_StepPaletteTransition(struct EwramData_EntityData *entity)
{
    u8 *index = &EVENT30_PALETTE_STEP(entity);
    const struct PaletteTransition *step = &sEventSceneEndingPaletteTransitions[*index];
    const struct PaletteTransition *table = sEventSceneEndingPaletteTransitions;
    if (*index <= 5 && (s16)EVENT30_PALETTE_TIMER(entity)++ > step->duration)
    {
        EVENT30_PALETTE_TIMER(entity) = 0;
        BgPalette_LoadRange(step->data, step->count, 1, 0);
        ObjPalette_LoadRange(step->data, step->count, 1, 14);
        if (++*index <= 5)
        {
            void *data;
            s32 count;
            step = &table[*index];
            data = step->data;
            count = step->count;
            BgPalette_StartBlend(0, data, count, 0x10000, 0, step->duration);
            ObjPalette_StartBlend(entity->basePalette, step->data, step->count, 0x10000, 0, step->duration);
        }
    }
}

static inline void emitCenter(s16 x, s16 y, u32 index)
{
    EntityFunc callbacks[5] = { EventSceneEndingEmitterA_Update, EventSceneEndingEmitterB_Update, EventSceneEndingEmitterC_Update, EventSceneEndingEmitterD_Update, EventSceneEndingEmitterE_Update };
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, callbacks[index]);
    if (child)
    {
        child->posX.part16.integer = x;
        child->posY.part16.integer = y;
    }
}
#define EMIT_CENTER(index) emitCenter(entity->ext.event30.centerX, entity->ext.event30.centerY, index)
#define FLASH(from, to, duration) \
    do \
    { \
        BgPalette_StartColorFade(31, 31, 31, from, to, duration); \
        ObjPalette_StartColorFade(31, 31, 31, from, to, duration); \
    } while (0)
#define DRAW_ROWS(xoffset) \
    do \
    { \
        for (line = 0; line < 160; line++) \
        { \
            src.texX = 0x8000; \
            src.texY = 0x8000; \
            src.scrX = entity->ext.event30.centerX + (xoffset); \
            src.scrY = entity->ext.event30.centerY - line; \
            src.sx = entity->ext.event30.scale; \
            src.sy = entity->ext.event30.scaleY; \
            src.alpha = entity->ext.event30.angle << 8; \
            BgAffineSet(&src, out, 1); \
            out++; \
        } \
    } while (0)
/* Steps of EventSceneEnding_UpdateTransformation. */
enum {
    EVENT_SCENE_ENDING_TRANSFORM_SHOW = 0,
    EVENT_SCENE_ENDING_TRANSFORM_TREMBLE = 2,
    EVENT_SCENE_ENDING_TRANSFORM_GROW = 3,
    EVENT_SCENE_ENDING_TRANSFORM_TWIST = 5,
    EVENT_SCENE_ENDING_TRANSFORM_SQUEEZE = 7,
    EVENT_SCENE_ENDING_TRANSFORM_EXPAND = 8,
    EVENT_SCENE_ENDING_TRANSFORM_PAUSE = 9,
    EVENT_SCENE_ENDING_TRANSFORM_FLICKER = 10,
};

/* EventSceneEnding_UpdateTransformation: multi-phase scene transition with per-scanline affine
   distortion. The callback table of emitCenter is the only .rodata of this file
   (linked at 0x08118B34). */
void EventSceneEnding_UpdateTransformation(struct EwramData_EntityData *entity)
{
    struct BgAffineDstData *out = (struct BgAffineDstData *)&gEwramData->hBlankEffect.hBlankBuffer[1 - gEwramData->hBlankEffect.currentBuffer];
    s32 displacement = 0;
    s32 dx = 0, dy = 0;
    s32 line;
    struct BgAffineSrcData src;
    HBlankEffectSetup(0, 160, 16, REG_BG2PA);
    switch (entity->ext.event30.phase)
    {
    case EVENT_SCENE_ENDING_TRANSFORM_SHOW:
        if (entity->ext.event30.phaseInit == 0)
        {
            entity->ext.event30.centerX = 184;
            entity->ext.event30.centerY = 112;
            entity->ext.event30.scale = 176;
            entity->ext.event30.scaleY = 176;
            entity->ext.event30.angle = 0;
            entity->posX.part16.integer = entity->ext.event30.centerX;
            entity->posY.part16.integer = entity->ext.event30.centerY;
            ObjPalette_LoadRange(sEventSceneEndingTransformationPalette, 0, 1, 14);
            entity->basePalette = 14;
            entity->ext.event30.timer = 16;
            entity->ext.event30.phaseInit++;
        }
        DRAW_ROWS(displacement);
        if (--entity->ext.event30.timer == -1)
        {
            PlaySong(358);
            entity->ext.event30.timer = 0;
            entity->ext.event30.phase += 2;
            entity->ext.event30.phaseInit = 0;
        }
        break;
    case EVENT_SCENE_ENDING_TRANSFORM_TREMBLE:
        if (entity->ext.event30.phaseInit == 0)
        {
            entity->ext.event30.timer = 670;
            entity->ext.event30.phaseInit++;
            EventSceneEnding_CreateCenterEffect(entity);
            EventSceneEnding_CreateHalo(entity);
            entity->timer = 1;
        }
        if (entity->ext.event30.timer > 255)
        {
            entity->ext.event30.jitterX = 1 - (RandomNumberGenerator() % 2);
            entity->ext.event30.jitterY = 1 - (RandomNumberGenerator() % 2);
        }
        else
        {
            entity->ext.event30.jitterX = 2 - (RandomNumberGenerator() % 4);
            entity->ext.event30.jitterY = 2 - (RandomNumberGenerator() % 4);
        }
        for (line = 0; line < 160; line++)
        {
            src.texX = 0x8000;
            src.texY = 0x8000;
            src.scrX = entity->ext.event30.centerX;
            src.scrY = entity->ext.event30.centerY - line;
            if (entity->ext.event30.timer & 1)
            {
                src.scrX += entity->ext.event30.jitterX;
                src.scrY += entity->ext.event30.jitterY;
            }
            else
            {
                entity->ext.event30.jitterX = 0;
                entity->ext.event30.jitterY = 0;
            }
            src.sx = entity->ext.event30.scale;
            src.sy = entity->ext.event30.scaleY;
            src.alpha = entity->ext.event30.angle << 8;
            BgAffineSet(&src, out, 1);
            out++;
        }
        if (entity->ext.event30.timer == 510)
        {
            EMIT_CENTER(2);
        }
        if (entity->ext.event30.timer == 287)
        {
            EMIT_CENTER(1);
            EMIT_CENTER(2);
            entity->timer = 1;
        }
        if (entity->ext.event30.timer == 255)
        {
            FLASH(0, 0x10000, 16);
        }
        else if (entity->ext.event30.timer == 239)
        {
            FLASH(0, 0x10000, 32);
        }
        if (entity->ext.event30.timer >= 161 && entity->ext.event30.timer <= 254)
        {
            s32 next = entity->ext.event30.angle - 1;
            if ((u8)next > 247)
            {
                if (entity->ext.event30.timer % entity->timer == 0)
                {
                    entity->ext.event30.angle = next;
                    entity->timer++;
                }
            }
            else if (entity->ext.event30.timer % 16 == 0)
                entity->ext.event30.angle = next;
        }
        if (entity->ext.event30.timer == 192)
        {
            EMIT_CENTER(3);
            entity->timer = 1;
        }
        if (entity->ext.event30.timer == 160)
        {
            FLASH(0, 0x10000, 16);
        }
        else if (entity->ext.event30.timer == 152)
        {
            FLASH(0, 0x10000, 32);
        }
        if (entity->ext.event30.timer < 160)
        {
            if (entity->ext.event30.timer > 156)
                entity->ext.event30.angle++;
            else if (entity->ext.event30.timer % 32 == 0)
            {
                entity->ext.event30.angle++;
                entity->timer++;
            }
        }
        if (entity->ext.event30.timer % 16 == 0 && entity->ext.event30.scale != 208)
        {
            entity->ext.event30.scale++;
            entity->ext.event30.scaleY++;
        }
        if ((s16)(entity->ext.event30.timer % 25) == 0 && entity->ext.event30.centerX > 120)
            entity->ext.event30.centerX--;
        if ((s16)(entity->ext.event30.timer % 50) == 0 && entity->ext.event30.centerY > 80)
            entity->ext.event30.centerY--;
        if (entity->ext.event30.timer == 64)
        {
            EMIT_CENTER(0);
        }
        if (entity->ext.event30.timer == 32)
        {
            FLASH(0, 0x10000, 32);
        }
        if (entity->ext.event30.timer == 48)
        {
            FLASH(0, 0x10000, 32);
        }
        if (--entity->ext.event30.timer == -1)
        {
            entity->ext.event30.timer = 0;
            entity->timer = 0;
            entity->ext.event30.phase++;
            entity->ext.event30.phaseInit = 0;
        }
        break;
    case EVENT_SCENE_ENDING_TRANSFORM_GROW:
        if (entity->ext.event30.phaseInit == 0)
        {
            entity->timer = 0;
            EVENT30_PALETTE_TIMER(entity) = 0;
            EVENT30_PALETTE_STEP(entity) = 0;
            entity->ext.event30.phaseInit++;
        }
        DRAW_ROWS(0);
        if (entity->timer & 1)
        {
            if (entity->ext.event30.scale != 208)
            {
                entity->ext.event30.scale++;
                entity->ext.event30.scaleY++;
            }
            else
            {
                entity->ext.event30.sweep = 0;
                entity->ext.event30.phase = EVENT_SCENE_ENDING_TRANSFORM_TWIST;
                entity->ext.event30.phaseInit = 0;
            }
        }
        entity->timer++;
        break;
    case 4:
    case EVENT_SCENE_ENDING_TRANSFORM_TWIST:
    {
        s32 regionLine;
        if (entity->ext.event30.phaseInit == 0)
        {
            EMIT_CENTER(4);
            FLASH(0, 0x10000, 255);
            EntityDeleteGroup(128);
            entity->ext.event30.angle = 0;
            entity->timer = 0;
            entity->enemyStatus.bytes[0] = 5;
            entity->ext.event30.phaseInit++;
        }
        entity->ext.event30.jitterX = 0;
        entity->ext.event30.jitterY = 0;
        if ((u8)(entity->ext.event30.angle - 1) > 229)
        {
            dx = 2 - (RandomNumberGenerator() & 3);
            dy = 2 - (RandomNumberGenerator() & 3);
            entity->ext.event30.jitterX = dx;
            entity->ext.event30.jitterY = dy;
        }
        for (line = 0, regionLine = 0; line < 160; line++)
        {
            src.texX = 0x8000;
            src.texY = 0x8000;
            src.scrX = entity->ext.event30.centerX;
            if (line > entity->ext.event30.centerY - 84)
            {
                displacement = 0;
                regionLine++;
                if (regionLine < 80)
                {
                    if (regionLine < entity->ext.event30.sweep)
                        displacement = entity->ext.event30.sweep - regionLine;
                    displacement *= 3;
                    src.scrX += displacement;
                }
                else
                {
                    if (160 - regionLine < entity->ext.event30.sweep)
                    {
                        s32 amount = entity->ext.event30.sweep - 160;
                        displacement = amount + regionLine;
                    }
                    displacement *= 3;
                    src.scrX -= displacement;
                }
            }
            src.scrY = entity->ext.event30.centerY - line;
            if (entity->ext.event30.timer & 1)
            {
                src.scrX += dx;
                src.scrY += dy;
            }
            src.sx = entity->ext.event30.scale;
            src.sy = entity->ext.event30.scaleY;
            src.alpha = entity->ext.event30.angle << 8;
            BgAffineSet(&src, out, 1);
            out++;
        }
        if ((s16)(entity->ext.event30.timer % 5) == 0 && entity->ext.event30.centerX > 120)
            entity->ext.event30.centerX--;
        if ((s16)(entity->ext.event30.timer % 10) == 0 && entity->ext.event30.centerY > 80)
            entity->ext.event30.centerY--;
        if (entity->ext.event30.timer == 30)
        {
            FLASH(0x10000, 0, 96);
        }
        if (entity->ext.event30.timer == 158)
        {
            s32 slot;
            FLASH(0, 0x10000, 64);
            EntityDeleteGroup(128);
            for (slot = 223; slot >= 0; slot--)
            {
                struct EwramData_EntityData *child = &gEwramData->entityData[slot];
                if (child->group == 1)
                {
                    ObjAffine_Free(child->affineIndex);
                    EntityDelete(child);
                }
            }
            EventSceneEnding_SpawnOrbitRing(entity, entity->ext.event30.centerX, entity->ext.event30.centerY);
        }
        if (entity->ext.event30.timer < 160)
        {
            if (entity->ext.event30.sweep < 84 && entity->ext.event30.timer % 2 == 0)
                entity->ext.event30.sweep++;
            if ((s16)(entity->ext.event30.timer % 5) == 0 && (u8)(entity->ext.event30.angle - 1) > 191)
                entity->ext.event30.angle--;
            if ((s16)(entity->ext.event30.timer % 10) == 0 && entity->ext.event30.timer < 80)
            {
                s32 x, y;
                EventSceneEnding_SpawnDriftFragment((s32)entity->ext.event30.timer / 10 - ((RandomNumberGenerator() & 15) - 136), 38 - (RandomNumberGenerator() & 15), 0, 0);
                x = (s16)(128 - (RandomNumberGenerator() & 31) - entity->ext.event30.timer / 10);
                y = (s16)(146 - (RandomNumberGenerator() & 31));
                EventSceneEnding_SpawnDriftFragment(x, y, 1, 0);
            }
            if (entity->ext.event30.timer >= 72 && entity->ext.event30.timer <= 88)
            {
                s32 x = (s16)(178 - (RandomNumberGenerator() & 15));
                s32 y = (s16)(128 - (RandomNumberGenerator() & 15));
                EventSceneEnding_SpawnDriftFragment(x, y, 1, 0);
            }
            if (entity->ext.event30.timer == 96)
            {
                struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EventSceneEndingPieceEmitter_Update);
                if (child)
                {
                    child->posX.part16.integer = 140;
                    child->posY.part16.integer = 50;
                    child->timer = 4;
                }
            }
            if (entity->ext.event30.timer >= 112 && entity->ext.event30.timer <= 120)
            {
                s32 x = (s16)(158 - (RandomNumberGenerator() % 16));
                s32 y = (s16)(112 - (RandomNumberGenerator() % 8));
                EventSceneEnding_SpawnDriftFragment(x, y, 1, 0);
            }
            if (entity->ext.event30.timer >= 128 && entity->ext.event30.timer <= 144 && (RandomNumberGenerator() & 1) == 0)
            {
                s32 x = (s16)(72 - (RandomNumberGenerator() & 7));
                s32 y = (s16)(78 - (RandomNumberGenerator() & 7));
                EventSceneEnding_SpawnDriftFragment(x, y, 0, 0);
            }
            if ((entity->ext.event30.timer & 3) == 0 && entity->ext.event30.timer > 112 && entity->ext.event30.timer < 152)
            {
                s32 x, y;
                EventSceneEnding_SpawnDriftFragment((s32)entity->ext.event30.timer / 10 - ((RandomNumberGenerator() & 15) - 136), 78 - (RandomNumberGenerator() & 15), 0, 0);
                x = (s16)(120 - (RandomNumberGenerator() & 15) - entity->ext.event30.timer / 10);
                y = (s16)(98 - (RandomNumberGenerator() & 15));
                EventSceneEnding_SpawnDriftFragment(x, y, 1, 0);
            }
        }
        else
        {
            if (entity->ext.event30.timer % 2 == 0)
            {
                s32 next = entity->ext.event30.angle - 1;
                if ((u8)next > 191)
                    entity->ext.event30.angle = next;
                else
                {
                    entity->ext.event30.sweep = 0;
                    entity->ext.event30.timer = 0;
                    entity->timer = 0;
                    entity->ext.event30.phase += 2;
                    entity->attack |= 2;
                    break;
                }
            }
            if (entity->ext.event30.scale + 128 <= 16383)
                entity->ext.event30.scale += 128;
            else
                entity->ext.event30.scale = 16384;
            if (entity->ext.event30.scaleY != 0)
                entity->ext.event30.scaleY -= 4;
        }
        entity->ext.event30.timer++;
        EventSceneEnding_StepPaletteTransition(entity);
        break;
    }
    case 6:
    case EVENT_SCENE_ENDING_TRANSFORM_SQUEEZE:
        DRAW_ROWS(0);
        if (entity->ext.event30.scale <= 65534)
            entity->ext.event30.scale += 1600;
        if (--entity->timer == 255)
        {
            entity->ext.event30.sweep = 0;
            entity->ext.event30.phase++;
            entity->timer = 0;
        }
        break;
    case EVENT_SCENE_ENDING_TRANSFORM_EXPAND:
        DRAW_ROWS(displacement);
        if (entity->timer == 0)
        {
            s32 xScale = entity->ext.event30.scale, yScale = entity->ext.event30.scaleY;
            s32 step = 384;
            if (xScale + 8192 <= 16384)
                entity->ext.event30.scale = xScale + 8192;
            else
                entity->ext.event30.scale = 16384;
            if (yScale + step <= 16384)
                entity->ext.event30.scaleY += step;
            else
            {
                entity->ext.event30.scaleY = 16384;
                entity->ext.event30.phase++;
                entity->timer = 16;
            }
        }
        else
            entity->timer--;
        break;
    case EVENT_SCENE_ENDING_TRANSFORM_PAUSE:
        if (--entity->timer == 255)
        {
            entity->timer = 0;
            entity->ext.event30.phase++;
        }
        break;
    case EVENT_SCENE_ENDING_TRANSFORM_FLICKER:
        DRAW_ROWS(displacement);
        if (entity->timer++ & 4)
            entity->ext.event30.scaleY = 16384;
        else
            entity->ext.event30.scaleY = 12288;
        break;
    }
    gEwramData->hBlankEffect.requestStart = 1;
}
