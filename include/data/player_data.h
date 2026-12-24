#ifndef DATA_PLAYER_DATA_H
#define DATA_PLAYER_DATA_H

/* Player and soul tables: body boxes, wall probes, weapons, soul skills (src/player/, src/soul/). */

#include "types.h"
#include "structs/entity_func.h"
#include "structs/equipment_stats.h"
#include "structs/ewram.h"

struct StatusEffectApplication {
    u16 initialCounter;
    u16 soundId;
};

/* Graphics resources of a red soul skill (sSkillGraphicsSets). */
struct SoulGraphicsResources {
    void *graphics;
    void *palette;
    void *spriteSheet;
};

// TODO: investigate Soma_InitEntity and the data
struct PlayerBodyBox {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
};

struct BlueSoulForm {
    void (*func)(struct Entity *);
    u16 baseAttack;
    u16 attackAttributes;
    u16 song;
    u16 pad_A;
};

/* Blue soul info, indexed by equippedBlueSoul (12-byte records). */
struct BlueSoulInfo {
    EntityFunc updateFunc;
    u8 mpPerSecond;
    s8 activationFlags; // bit 1: active while the button is held (soul menu icon row)
    u16 effectParam;
    u32 effectValue; // e.g. the transformation form
};

/* Yellow soul info, indexed by equippedYellowSoul (12-byte records). */
struct YellowSoulInfo {
    EntityFunc updateFunc; // update function of the soul entity
    u16 allowUnforcedRestart; // nonzero: may be started without param_1 (YellowSoul_Restart)
    u16 effectParam; // -> ext.yellowSoul.param
    s32 effectValue; // -> ext.yellowSoul.value
};

struct SoulKey {
    u8 soulType;
    u8 oneBasedSoulId;
    u8 pad_2[0x4 - 0x2];
};

/* Red soul skill parameters (sRedSoulShotInfo, 0x18 bytes, indexed by the
 * soul's parameter). */
struct RedSoulShotInfo {
    s32 velX;
    s32 velY;
    s32 accelY; // gravity
    u8 graphicsIndex; // into sSkillGraphicsSets
    u8 frame;
    u8 animation;
    u8 param; // palette (bone souls) / animation flags (skill shots)
    u16 song;
    u16 flags;
    u16 spin;
    u16 pad_16;
};

struct BladeSoulVariant {
    void *graphics;
    void *palette;
    void *spriteSheet;
    u8 animFrame;
    u8 unused_D;
    u8 paletteIndex;
    u8 sticksToWall; /* 0: bounces off a wall (clank, spins away); else stays and blinks out */
};

extern u8 sJuliusFrameList[];
/* Wall probe sets: a count, then that many y offsets (px) tested against walls.
 * Stand is the default; Set2 is used while action flag 0x800000 is set, Set3 in
 * state 3 or with action flag 0x8000; Set1 is not referenced. */
extern const u8 sSomaWallProbesStand[];
extern const u8 sSomaWallProbesSet1[];
extern const u8 sSomaWallProbesSet2[];
extern const u8 sSomaWallProbesSet3[];
extern const u8 sSomaWallProbesBat[];
extern const u8 sSomaWallProbesDash[];
extern const u8 sSomaOffsets[];
extern const struct PlayerBodyBox sSomaStandingBodyBox[];
extern const struct PlayerBodyBox sSomaAirborneBodyBox[];
extern const struct PlayerBodyBox sSomaCrouchBodyBoxes[];
extern const struct PlayerBodyBox sSomaBatFormBodyBoxes[];
extern const u8 sSomaDiveAttackBoxFast[];
extern const u8 sSomaDiveAttackBoxSlow[];
extern const u16 sAttackPowerMultipliers[];
extern const struct StatusEffectApplication sStatusEffectApplications[];
extern const u8 sWeaponAttackEndTimes[];
extern struct SoulGraphicsResources sSkillGraphicsSets[];
extern const u8 sRedSoulCastAnims[][2];
extern const s32 sSkillProjectileLaunchVelocities[];
extern const struct BlueSoulForm sBlueSoulForms[];
extern const u16 sSkillCreakingSkullAngles[][5];
extern const u8 sSkillCreakingSkullSegmentFrames[];
extern const s16 sSkillCreakingSkullSegmentRadii[];
extern const struct BlueSoulInfo sBlueSoulInfo[];
extern const struct YellowSoulInfo sYellowSoulInfo[];
extern const u8 sSomaDashFormAnim0[];
extern const u8 sSomaDashFormAnim1[];
extern const u8 sSomaDashFormAnim2[];
extern const u8 *const sSomaDashFormAnims[];
extern const void *const sWeaponGfxTable[];
extern const void *const sWeaponSpriteSheetTable[];
extern const u8 sWeaponAttackAnimTable[];
extern const u8 *const sWeaponAttackAnims[];
extern const u16 sWeaponSwingSounds[];
extern const u16 sJuliusWhipSounds[];
extern const struct WeaponInfo sUnarmedWeaponInfo;
extern const struct BladeSoulVariant sBladeSoulVariants[];
extern const struct RedSoulShotInfo sRedSoulShotInfo[];
extern const s16 sSkillStudentWitchWalkProfile[];
extern const s16 sRedSoulThrowWalkProfile0[];
extern const s16 sRedSoulThrowWalkProfile1[];
extern const u16 sSkillSirenNotes[];
extern const u8 sSkillUneWalkProfile[];
extern const s16 sRedSoulWalkProbe[];
extern const s16 sSkillGladiatorWalkProfile[];
extern const u16 *const sSkillCreakingSkullFrames[];
extern const u16 *const sSkillCreakingSkullBiteFrames[];
extern const struct SoulKey sKeySouls[];
extern const s16 sJuliusHolyWaterFlameWalkProfile[];
extern const EntityFunc sWeaponAttackUpdateFuncs[];
extern void (*const sPlayerInitFuncs[])(struct Entity *);
extern const EntityFunc sPlayerUpdateFuncs[];

#endif /* DATA_PLAYER_DATA_H */
