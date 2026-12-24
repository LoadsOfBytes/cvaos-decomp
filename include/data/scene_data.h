#ifndef DATA_SCENE_DATA_H
#define DATA_SCENE_DATA_H

/* Event scene tables: debris, fragments, palette steps of the story scenes (src/event/). */

#include "types.h"

struct Entity;

/* Spawn spots of EventScenePrologueBattle_SpawnPartsA: room x and flags for EventScenePrologueBattle_SpawnRisingPart. */
struct PrologueBattleSpot {
    s32 x;
    s32 flags;
};

struct FragmentFrames {
    u32 frame[3];
};

struct BurstFrames {
    u32 frame[3];
};

struct BurstAnimations {
    u32 frame[5];
};

struct BurstPosition {
    s16 x, y;
    u8 delay;
    u8 pad[3];
};

struct EffectStep {
    u16 x, y;
    u8 delay;
    u8 padding[3];
};

struct EffectSequence {
    struct EffectStep steps[5];
};

struct TalkTable {
    u8 entry[7][8];
};

/* One point of the ending's orbit ring (EventSceneEnding_SpawnOrbitRing). */
struct EndingOrbitPoint {
    u16 angle;
    u8 radiusX, radiusY;
    u16 scale;
    u16 padding;
};

struct TimedFragment {
    u32 frame;
    s16 x, y;
    u8 delay;
    u8 pad[3];
};

struct PaletteTransition {
    void *data;
    u16 count, duration;
};

/* Debris piece of EventSceneJuliusKeepsPromise_SpawnBlockDebris (8-byte records, 12 pieces). */
struct EventSceneJuliusKeepsPromiseDebrisDefinition {
    u8 frame;
    s8 dx;
    s8 dy;
    s8 vx;
    s8 vy;
    u8 initialTimer;
    u8 pad_6[2];
};

/* Palette animation step of EventSceneJuliusKeepsPromise_StepPaletteAnim (4 steps). */
struct EventSceneJuliusKeepsPromisePaletteStep {
    u8 *palette;
    u16 sourcePalette;
    u16 duration;
};

struct ParticleFrame {
    u8 *data;
    u16 size;
    u16 pad;
};

struct ParticleFrames {
    u16 count;
    u16 destination;
    const struct ParticleFrame *frames;
};

struct ConversationTextList {
    u16 openingText; // started by TextWindow_Begin, not read from here
    u16 closingText; // TEXT_*
    u16 count;
    u16 entries[1];
};

struct ConversationTextTable {
    u32 unused_0;
    struct ConversationTextList *lists[1];
};

extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsA[5];
extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsB[2];
extern const u8 sEventSceneSomaAwakensPeriods[];
extern const struct FragmentFrames sEventSceneEndingFragmentFrames;
extern const struct BurstFrames sEventSceneEndingBurstFrames;
extern const struct BurstAnimations sEventSceneEndingBurstAnimations;
extern const struct BurstPosition sEventSceneEndingBurstPositions[15];
extern const struct EffectStep sEventSceneEndingEmitterBSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterCSequence;
extern const struct EffectStep sEventSceneEndingEmitterDSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterESequence;
extern const u8 sEventSceneEndingPieceEmitterFrames[];
extern const u8 sEventSceneEndingPieceEmitterAltFrames[];
extern const s32 sEventSceneEndingCenterEffectOffsets[21];
extern const struct TalkTable sEventSceneMinaTalkTable;
extern const struct EndingOrbitPoint sEventSceneEndingOrbitPoints[];
extern const struct EventSceneJuliusKeepsPromiseDebrisDefinition sEventSceneJuliusKeepsPromiseDebrisDefinitions[];
extern const struct EventSceneJuliusKeepsPromisePaletteStep sEventSceneJuliusKeepsPromisePaletteSteps[];
extern const s8 sEventScenePrologueBattleUnusedDebris[];
extern const s8 sEventScenePrologueBattleDebris[];
extern const u8 sEventSceneMeetGrahamAnimList[];
extern const struct ParticleFrames sEventSceneEndingParticleFrames;
extern const struct TimedFragment sEventSceneEndingTimedFragments[9];
extern const struct PaletteTransition sEventSceneEndingPaletteTransitions[];
extern const struct ConversationTextTable sConversationTextTable;
extern void (*const sEventSceneCreateFuncs[])(struct Entity *entity);
extern u32 (*const sEventSceneUpdateFuncs[])(struct Entity *entity);

#endif /* DATA_SCENE_DATA_H */
