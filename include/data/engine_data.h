#ifndef DATA_ENGINE_DATA_H
#define DATA_ENGINE_DATA_H

/* Engine tables shared by many modules: fonts and text, particles, hit effects, items, OBJ layout (src/engine/). */

#include "types.h"
#include "structs/ewram.h"

struct Text12GlyphMetrics {
    u8 sourceBitSkip;
    u8 width;
    u8 unused[2]; /* never read */
};

struct Text8GlyphMetrics {
    u8 sourceBitSkip;
    u8 width;
    u8 unused[2]; /* never read */
};

struct AnimViewerFrame {
    u32 scriptHeader;
    u8 frame;
    u8 pad_5[3];
};

struct ParticleAnimEntry {
    u8 frame;
    u8 life;
    u16 pad;
    struct AnimScript *anim;
};

struct ParticleTemplate {
    u8 animation, palette, layer, lifetime;
    s16 x, y;
    s32 vx, vy, ax, ay;
};

struct HitEffectEntry {
    u8 animation;
    u8 palette;
    u16 song;
};

struct GoldDrop {
    u16 amount;
    u16 pad_2;
    s32 message; // TEXT_GOLD_*
    u8 palette;
    u8 frame;
    u16 animated;
};

extern const u8 sSpriteSheetDefault1[];
extern const u8 sSpriteSheetDefault2[];
extern const u8 sSpriteSheetDefault4[];
extern const s32 sObjSizeExtents[3][4][2];
/* First tile of each slot in OBJ_TILES_GRID mode (2D mapping, 32 tiles per
 * row): 4bpp has two columns of 16 tiles x 8 bands of 4 rows, 8bpp one
 * column of 8 bands. */
extern const u16 sObjTileGrid4bpp[];
extern const u16 sObjTileGrid8bpp[];
extern void *const sAnimStepFuncs[];
extern const struct Text12GlyphMetrics sText12GlyphMetrics[];
extern const struct Text8GlyphMetrics sText8GlyphMetrics[];
extern const u8 sHitTimers[];
extern const s32 sObjSizeExtentsArm[3][4][2];
/* Seven (x, y) s16 margin pairs at ROM 0x08118D08, copied by EntityIsOutsideScreen.
 * Declared as bytes: the original calls memcpy instead of an inline copy. */
extern const u8 sOffscreenMargins[];
extern const struct AnimViewerFrame sAnimViewerInitialFrame;
/* Biased bases for lookups by global item id: sWeaponInfoByGlobalId + 32 * 28
 * is sWeaponInfo, sArmorInfoByGlobalId + 91 * 20 is sArmorInfo. */
extern u8 sWeaponInfoByGlobalId[];
extern u8 sArmorInfoByGlobalId[];
extern const u16 sItemNameTextIds[]; /* name text ids */
extern const u16 sItemDescriptionTextIds[]; /* description text ids */
extern u8 sText8Font[][10]; // TODO: array or struct?
extern u8 sText12Font[][14]; // TODO: array or struct?
extern const struct GoldDrop sGoldDrops[];
extern const u8 sTimedParticleFrames[];
extern const u8 sParticleAnimScript0[];
extern const u8 sParticleAnimScript1[];
extern const u8 sParticleAnimScript2[];
extern const u8 sParticleAnimScript3[];
extern const u8 sParticleAnimScript4[];
extern const struct ParticleAnimEntry sParticleAnimEntries[];
extern const u8 *const sPlayerFlashInfo[];
extern const struct ParticleTemplate *const sParticleTemplateLists[];
extern const struct HitEffectEntry sHitEffects[];
extern const s8 sEntityVisibilityPattern[40];

#endif /* DATA_ENGINE_DATA_H */
