#ifndef DATA_OBJECT_DATA_H
#define DATA_OBJECT_DATA_H

/* Room object tables: platforms, breakables, doors, trigger zones, decorations (src/object/). */

#include "types.h"
#include "structs/entity_func.h"
#include "doors.h"
#include "structs/ewram.h"

struct FourBoxes {
    u32 box[4];
};

/* Object 0x31 per variant (spawnParam0): start x, start y, animation, ext.juliusArenaDebris.delay. */
struct JuliusArenaDebrisWords {
    s32 v[4];
};

/* Two hit boxes of object 0x32 (by spawnParam1). */
struct CrumblingPlatformBoxes {
    u32 box[2];
};

/* Twelve resource tuples in palette, sprite-sheet, graphics order. */
struct ObjectTableGraphics {
    void *palette;
    void *spriteSheet;
    u8 *graphics;
};

/* Palette animation frame: palette data, palette slot, duration. */
struct BgPaletteCycleFrame {
    u8 *paletteResource;
    u16 sourcePalette;
    u16 duration;
};

/* Palette animation (variant spawnParam1 of object 0x07 type 1). */
struct BgPaletteCycle {
    u16 frameCount; // number of frames
    u16 destinationPalette;
    struct BgPaletteCycleFrame *frames;
};

struct BreakableBlockVariant {
    u16 graphicsIndex; // index into sBreakableBlockGraphics
    u8 paletteIndex; // palette
    u8 animFrame; // animation frame (animFrame)
    s8 collisionOffsetX;
    s8 collisionOffsetY;
    u8 collisionWidth;
    u8 collisionHeight;
    u8 spriteLayer; // layer (spriteLayer)
    u8 collisionMode; // ext.breakableBlock.kind / ext.crumblingWall.collisionMode
    u16 unused; /* never read by the code */
};

struct BreakableBlockGraphics {
    void *graphics; // graphics
    void *palette; // palette
    void *spriteSheet; // animation set
};

/* struct TriggerZoneTrigger.type: index into sTriggerZoneTriggerFuncs; END closes a list. */
#define TRIGGER_ZONE_VELOCITY 0
#define TRIGGER_ZONE_PLAYER_FLAG 1
#define TRIGGER_ZONE_LAUNCH 2
#define TRIGGER_ZONE_END 3

/* Object 19 (spinning blade): one step of its path. */
struct SpinningBladeStep {
    s32 time;
    s32 velX;
    s32 velY;
};

/* Warp room side light: palette of each step (sWarpLightPaletteSteps). */
struct WarpLightPaletteStep {
    u16 sourcePalette;
    u16 unused_2; /* always 0 in the ROM table */
};

struct TriggerZoneTrigger {
    u16 type;
    u16 unused_2;
    s32 value;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
};

struct BreakablePropGraphics {
    void *graphics;
    void *palette;
    void *sprites;
};

struct BreakablePropVariant {
    u8 graphics;
    u8 palette;
    u8 animation;
    u8 firstPieceFrame; // BreakableProp_SpawnPieces
    u8 pieceCount;
    u8 overlayFrame; // drawn every other two frames when nonzero (BreakableProp_Draw)
    u16 skipGroundSnap;
    u32 box;
};

struct BossRushReward {
    u32 maxValue;
    s32 item;
};

/* Object 0x12 variants (spawnParam0). */
struct RoomDecorationVariantDefinition {
    void *graphics; // graphics
    void *palette; // palette
    void *spriteSheet; // animation set
    u8 paletteIndex; // palette index
    u8 animationIndex; // animation
    u8 pad_E;
    u8 spriteLayer; // layer (spriteLayer)
    u16 flags; // flags: 1 OBJ mode 1, 2 room coordinates, 4 no animation, 8 only near the screen
    u8 pad_12[2];
    EntityFunc updateFunc; // update, NULL for the plain animation
};

struct ObjectVariant {
    u8 *graphics;
    void *palette;
    void *sprites;
    u8 animation;
    u8 paletteIndex;
    u16 delay;
}; /* delay: frames at each end */

/* A spawn point of object 0x25 (16.16 world coordinates). */
struct LegionWalkingCorpsePoint {
    s32 x;
    s32 y;
};

extern const struct SolidObjectCallbackStorage sTriggerZoneSolidCallbacks;
extern const u8 sRoomDecorationVariant0AnimScript0[];
extern const u8 sRoomDecorationVariant0AnimScript1[];
extern const u8 sRoomDecorationVariant0AnimScript2[];
extern const struct SolidObjectCallbackStorage sRollerVariant1SolidCallbacks;
extern const s16 sElevatorFloorY[];
extern const struct SolidObjectCallbackStorage sElevatorSolidCallbacks;
extern const u16 sElevatorXs[];
extern const u16 sElevatorYs[];
extern const u16 sConveyorSwitchColors[];
extern const struct FourBoxes sVerticalPlatformBoxes;
extern const struct FourBoxes sHorizontalPlatformBoxes;
/* Start x / y of object 0x2F per variant (spawnParam0). */
extern const u16 sJuliusArenaPropXs[3];
extern const u16 sJuliusArenaPropYs[3];
extern const u16 sJuliusArenaDebrisXs[4];
extern const u16 sJuliusArenaDebrisYs[4];
extern const u16 sJuliusArenaDebrisAnims[4];
extern const struct JuliusArenaDebrisWords sJuliusArenaDebrisValues;
extern const struct CrumblingPlatformBoxes sCrumblingPlatformBoxes;
extern const struct SolidObjectCallbackStorage sRotatingPlatformSolidCallbacks;
/* Object 0x36 per variant: { rotation speed * 2 / scale step, rotation speed }. */
extern const s16 sRotatingPlatformShapes[9][2];
extern const struct ObjectTableGraphics sObjectTableGraphics[12];
extern const s32 sBgParticleScrollScale[];
extern const s32 sBgParticleCounts[];
extern const u16 sParallaxSpriteVariantOffsets[];
extern const u8 sParallaxSpriteEntries[];
extern struct BgPaletteCycle sBgPaletteCycles[];
extern const struct WarpRoomEntry sWarpRoomEntries[];
extern const struct BreakableBlockGraphics sBreakableBlockGraphics[];
extern const struct BreakableBlockVariant sBreakableBlockVariants[];
extern struct TriggerZoneTrigger *sTriggerZoneTriggerLists[];
extern const struct SpinningBladeStep sSpinningBladeSteps[4];
extern const struct WarpLightPaletteStep sWarpLightPaletteSteps[12];
extern const u8 sInputChallengePlatformEffectDurations[5];
extern void (*const sRollerVariantFuncs[])(struct Entity *entity);
extern const struct BreakablePropGraphics sBreakablePropGraphics[];
extern const struct BreakablePropVariant sBreakablePropVariants[];
extern const u8 sBreakablePropDrops[][4];
extern const struct BossRushReward sBossRushRewards[];
extern const struct RoomDecorationVariantDefinition sRoomDecorationVariants[];
extern u8 sChaoticRealmVortexEffectAnimScriptVariant0[];
extern u8 sChaoticRealmVortexEffectAnimScript[];
extern const s16 sInputChallengePlatformLevelThresholds[];
extern const u8 *const sInputChallengePlatformLevelPatterns[];
extern const struct ObjectVariant sVerticalPlatformVariants[];
extern const struct ObjectVariant sHorizontalPlatformVariants[];
extern const u8 sLegionWalkingCorpseAnimScript0[];
extern const u8 sLegionWalkingCorpseAnimScript1[];
extern const u8 sLegionWalkingCorpseAnimScript2[];
extern const struct LegionWalkingCorpsePoint *const sLegionWalkingCorpsePoints[];
extern const u32 sLegionWalkingCorpsePointCounts[];
extern const u8 sProximityBurstAnimScript[];
extern struct BgMapMetadata *const sShopBgMaps[];
extern void (*sTriggerZoneTriggerFuncs[])(struct Entity *, struct TriggerZoneTrigger *);

#endif /* DATA_OBJECT_DATA_H */
