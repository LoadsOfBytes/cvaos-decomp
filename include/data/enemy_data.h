#ifndef DATA_ENEMY_DATA_H
#define DATA_ENEMY_DATA_H

/* Enemy and boss tables: part layouts, walk profiles, attack timings, animation scripts (src/enemy/). */

#include "types.h"
#include "structs/ewram.h"

/* Man Eater head: angle and distance from the body (sManEaterHeadOrbitPoints). */
struct ManEaterOrbitPoint {
    u16 angle;
    s16 radius;
};

/* Legion shell shot: sprite frame and flip flags of each of its 24 steps. */
struct LegionShotFrame {
    u16 frame;
    u16 flags;
};

struct LegionShotFrames {
    struct LegionShotFrame f[24];
};

struct OrbitSpeed {
    s16 x;
    s16 y;
};

struct MarkFrames {
    s32 v[3];
};

struct HaloOffset {
    s32 x;
    s32 y;
};

struct HaloOffsets {
    struct HaloOffset o[3];
};

struct ChaosAngleFrames {
    u16 entries[13][2];
};

struct SingleFrameAnimation {
    u16 count;
    u16 format;
    u8 frame;
    u8 duration;
    u16 pad_6; /* unused half of the inline type-1 step */
};

struct GrahamSpawnTable {
    s32 coordinate[10];
};

struct Wait16 {
    s32 t[16];
};

struct Wait8 {
    s32 t[8];
};

struct BurstOffset {
    s16 x, y;
};

struct FragmentPoint {
    s16 x, y;
};

/* Graphics of a head stack enemy type (sHeadStackDebrisGraphics, indexed by type). */
struct HeadStackGraphics {
    void *graphics;
    void *palette;
    void *spriteSheet;
    u8 firstDebrisFrame;
    u8 lastDebrisFrame;
    u8 pad_E[2];
};

struct ShellRadii {
    s32 r[2][3];
};

union MimicAnimation {
    u32 words[2];
    u8 bytes[8];
};

struct StolasPreviewAnimation {
    u16 stepCount;
    u16 type;
    u8 frame;
    u8 duration;
    u16 pad_6; /* unused half of the inline type-1 step */
};

struct PartOffset {
    u16 index;
    s8 x, y;
};

/* Flight parameters, e.g. sBaloreHandSteeringParams1 (BaloreHand_FadeIn). */
struct BaloreFlightSteeringParameters {
    /* 0x00 */ u16 offsetX;     // point relative to ext.baloreHand.homeX/homeY, mirrored when not flipX
    /* 0x02 */ u16 offsetY;
    /* 0x04 */ u16 targetAngle; // for ext.baloreHand.armAngle, negated when not flipX
    /* 0x06 */ u16 turnStep;
    /* 0x08 */ s32 targetRadius;
    /* 0x0C */ s32 radiusStep;
    /* 0x10 */ s32 targetSpeed;
    /* 0x14 */ s32 stepSpeed;
};

struct FragmentSpec {
    s8 x, y;
    u8 frame;
    s8 vx, vy;
    u8 timer;
} __attribute__((packed));

struct ArmPose {
    u16 angle;
    u16 dx;
    u16 dy;
    u8 layer;
    u8 flag;
};

struct WeaponFrame {
    s16 frame;
    s16 pad;
    s32 angle;
    s8 dx;
    s8 dy;
    u8 pad2[2];
};

/* One movement step of sNemesisScriptedAttackSteps; dx == 0x7FFF ends the table. */
struct NemesisAttackStep {
    s16 dx;       // pixels over the whole step, mirrored with flag bit 1
    s16 dy;
    s16 rotation; // total affine angle change
    u16 frames;
};

struct PartPoint {
    u16 point;
    s8 dx;
    s8 dy;
};

extern const char sAssertFileLtInline[];
extern const char sAssertExprOpdId[];
extern const u8 sArachneLegsFrames[];
extern const u8 sGolemFrames[11];
extern const u8 sGolemFrames65[11];
extern const u8 sGolemFrames22[11];
extern const u8 sGolemFrames22Rare[11];
extern const u8 sGolemFrames50[11];
extern const u8 sGolemAnchors[11];
extern const s8 sGolemOrder[11];
extern const s8 sGolemOrder50[11];
extern const u8 sGolemHopTimes[4];
extern const u8 sGolemLandTimes[4];
extern const s8 sGolemChain[11];
extern const u8 sGolemStompRaiseTimes[4];
extern const u8 sGolemStompHoldTimes[4];
extern const u8 sGolemPunchWindupTimes[4];
extern const u8 sGolemPunchHoldTimes[4];
extern const u8 sGolemDelay[4];
extern const struct SingleFrameAnimation sHeadhunterFrameAnim;
extern const struct SingleFrameAnimation sHeadhunterAttackTipFrameAnim;
extern const struct SingleFrameAnimation sHeadhunterAttackSegmentFrameAnim;
extern const s8 sTritonSpearOffsets[32];
extern const struct SingleFrameAnimation sPeepingEyeFrameAnim;
extern const struct SingleFrameAnimation sGorgonFrameAnim;
extern const s8 sGorgonWalk[16];
extern const s8 sGorgonTurn[12];
extern const u8 sGreatArmorPartOrder[14];
extern const u8 sGreatArmorFrames67[14];
extern const u8 sGreatArmorFrames69[14];
extern const u8 sGreatArmorAnchors[14];
extern const s8 sGreatArmorChain[14];
extern const s8 sGreatArmorWalkTimes0[3];
extern const s8 sGreatArmorWalkTimes1[3];
extern const s8 sGreatArmorWalkTimes2[3];
extern const s8 sGreatArmorAttackTimes0[3];
extern const s8 sGreatArmorAttackTimes1[3];
extern const s8 sGreatArmorAttackTimes3[3];
extern const s8 sGreatArmorAttackTimes4[3];
extern const s8 sGreatArmorAttackTimes5[3];
extern const s8 sGreatArmorAttackTimes6[3];
extern const s8 sGreatArmorAttackTimes7[3];
extern const s8 sGreatArmorAttackTimes8[3];
extern const u8 sGreatArmorPartTimers[14];
extern const s16 sGreatArmorPartOffsets[14];
extern const u8 sDevilFrames30[8];
extern const u8 sDevilFrames48[8];
extern const u8 sDevilAnchors[8];
extern const s8 sDevilOrder[8];
extern const s8 sDevilUnusedTable[8];
extern const u8 sDevilPartTimers[8];
extern const u8 sCreakingSkullFrames0[13];
extern const u8 sCreakingSkullAnchors[13];
extern const s8 sCreakingSkullOrder[13];
extern const s8 sCreakingSkullChain[13];
extern const u8 sCreakingSkullTimes0[2];
extern const u8 sCreakingSkullTimes1[2];
extern const u8 sCreakingSkullTimes2[2];
extern const u8 sCreakingSkullPhaseTimes[2];
extern const u8 sCreakingSkullSwingTimes[3];
extern const u8 sCreakingSkullArmTimes[3];
extern const u8 sCreakingSkullSpitTimes[3];
extern const u8 sCreakingSkullPartTimers[13];
extern const union MimicAnimation sMimicAnimation;
extern const struct StolasPreviewAnimation sStolasPreviewAnimation;
extern const u8 sStolasFrames0[6];
extern const u8 sStolasAnchors[6];
extern const s8 sStolasPartOrder[6];
extern const u8 sStolasPartUnusedTable[13];
extern const struct ShellRadii sLegionShellRadii;
extern const s16 sGladiatorOffsetsA[12];
extern const s16 sGladiatorOffsetsB[12];
extern const s16 sGladiatorBodyDy[4];
extern const s16 sGladiatorBodyDx[12];
extern const s16 sGladiatorArmDx[12];
extern const struct MarkFrames sChaosMarkFrames;
extern const struct HaloOffsets sChaosMarkOffsets;
extern const struct ChaosAngleFrames sChaos2ShotAngleFrames;
extern const u8 sChaos2SnakeUnusedBytes[];
extern const u16 sChaos2SnakePath0[];
extern const u16 sChaos2SnakePath1[];
extern const u16 sChaos2SnakeUnusedPath[];
extern const u16 sChaos2SnakePath2[];
extern const u8 sBigGolemFrames[14];
extern const u8 sBigGolemAnchors[14];
extern const s8 sBigGolemOrder[14];
extern const s8 sBigGolemChain[14];
extern const s8 sBigGolemOrderA[14];
extern const s8 sBigGolemOrderB[14];
extern const s8 sBigGolemOrderC[14];
extern const u8 sBigGolemPartTimers[14];
extern const s16 sBigGolemPartOffsets[14];
extern const struct PartOffset sWaiterSkeletonTrayOffsets[];
extern const struct HeadStackGraphics sHeadStackDebrisGraphics[];
extern const struct OrbitSpeed sBaloreIntroPieceOrbitSpeeds[16];
extern const struct ManEaterOrbitPoint sManEaterHeadOrbitPoints[];
extern const struct LegionShotFrames sLegionShotFrames;
/* x offset of the Cockatrice/Basilisk part (CockatriceFamilyPart_FollowOwner). */
extern const u16 sCockatricePartOffsets[];
extern const u8 sDeathFirstPhaseAnims[];
extern const u16 sNemesisTurn[3];
extern const s16 sBuerPositions[8][2];
extern const s16 sBaelPositions[8][2];
extern const struct SolidObjectCallbackStorage sBelmontWeaponSolidCallbacks;
extern const struct GrahamSpawnTable sGrahamSpawnTable;
extern const struct Wait16 sGrahamSidePartRiseWait;
extern const struct Wait8 sGrahamSidePartWaitA;
extern const struct Wait8 sGrahamSidePartWaitB;
extern const s16 sGrahamAttackerPositions[32][2];
extern const u8 sGrahamPartSteps[];
extern const struct BurstOffset sBossDefeatBurstOffsets[4][15];
extern const struct FragmentPoint sGrahamBreakupFragmentPoints[4][15];
extern const u8 sManticoreWalkAnimScript[];
extern const u8 *const sGolemPartPoses[];
extern const s32 *const sGolemPartAngles[];
extern const u8 sHeadhunterAnimScript0[];
extern const u8 sHeadhunterAnimScript1[];
extern const u8 sHeadhunterAnimScript2[];
extern const u8 sPeepingEyeMoveSteps[];
extern const u8 *const sPeepingEyeAnimSets[];
extern const u8 *const sGreatArmorPartPoses[];
extern const s32 *const sGreatArmorPartAngles[];
extern const s8 *const sDevilPartPoses[];
extern const s32 *const sDevilPartAngles[];
extern const u8 *const sCreakingSkullPartPoses[];
extern const s32 *const sCreakingSkullPartAngles[];
extern const u8 sBiphronShotAnimScript[];
extern const u8 *const sStolasPartPoses[];
extern const s32 *const sStolasPartAngles[];
extern const u8 sLegionAnimScript0[];
extern const u8 sLegionAnimScript1[];
extern const u8 sLegionAnimScript2[];
extern u8 sLegionAnimScript3[];
extern u8 sLegionDestructibleFragmentAnimScript[];
extern const u8 sLegionFragmentBreakAnimScript[];
extern const u8 sLegionCirclePartAnimScript[];
extern const u8 sLegionCircleCoreAnimScript[];
extern const u8 sKyomaDemonEmergeAnimScript[];
extern u8 sKyomaDemonHitAnimScript[];
extern u8 sChaos2SparkAnimScript[];
extern u8 sChaos2SnakeHeadFireAnimScript[];
extern u8 sTsuchinokoHitAnimScript[];
extern u8 sSkyFishFlyAnimScript[];
extern u8 sSkyFishHitAnimScript[];
extern const s16 *const sBigGolemPartPoses[];
extern const s32 *const sBigGolemPartAngles[];
extern const u8 sDryadEffectAnimList[];
extern const s16 sWaiterSkeletonWalkProfile[];
extern const s8 sSkullArcherPattern0[][4];
extern const s8 sSkullArcherPattern1[][4];
extern const s8 (*const sSkullArcherPatterns[])[4];
extern const s16 sSkullArcherWalkProfile[];
extern const struct WeaponFrame sMinotaurAxeFrames0[];
extern const struct WeaponFrame sMinotaurAxeFrames1[];
extern const struct WeaponFrame sMinotaurAxeFrames2[];
extern const struct WeaponFrame sMinotaurAxeFrames3[];
extern const struct WeaponFrame *const sMinotaurAxeFrames[];
extern const s16 sMinotaurWalkProfile[];
/* Axe Armor walk speeds per animation frame. */
extern const s16 sAxeArmorWalkProfile[];
extern const s16 sDiscArmorWalkProfile[];
extern const s16 sBomberRockArmorWalkProfile[];
extern const s16 sBomberArmorBombWalkProfile[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams0[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams1[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams2[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSwipeParams[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams3[];
extern const u8 sBaloreEyeAnimOffsets[];
extern const u8 sBalorePartAnimOffsets[];
extern const u8 sBaloreIntroFlashPalettes[4];
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams0[];
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams1[];
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams2[];
extern const s16 sChronomageWalkProfile[];
extern const s16 sDeadWarriorWalkProfile[];
extern const s16 sNightmareWalkProfile[];
extern const s16 sStudentWitchWalkProfile[];
extern const s16 sWitchGroundProjectileWalkProfile[];
extern const u8 sManEaterPartSlots[][4];
extern const s16 sKillerMantleWalkProfile[];
extern const s16 sCockatriceFamilyWalkProfile[];
extern const struct ArmPose sDeathWeaponArmPoses[];
extern const s16 sEvilButcherWalkProfile[];
extern const s16 sKickerSkeletonWalkProfile[];
extern const s16 sSlimeWalkProfile[];
extern const u16 sSlimeSurfaceTurnTargets[];
extern const struct PartPoint sSkeletonPartPoints[];
extern const s16 sSkeletonWalkProfile[];
extern const s8 sSkeletonDeathPieceOffsets[][6];
extern const struct NemesisAttackStep sNemesisScriptedAttackSteps[];
extern const s32 sNemesisAttackSets[][9];
/* 6 bytes per child index; byte 1 is a y offset (s8). */
extern s8 sKillerDollPartOffsets[][6];
/* 6 bytes per child index; byte 1 is a y offset (s8). */
extern s8 sLightningDollPartOffsets[][6];
extern const s16 sBeamSkeletonWalkProfile[];
extern const s8 sBeamSkeletonDeathPieceOffsets[][6];
extern const s8 sNeedlesDeathParts[5][6];
extern const s16 sBuerWalkProfile[];
extern const s16 sBaelWalkProfile[];
extern const s16 sAlastorAttackSegments[][4];
extern const s32 sAlastorAttackSets[][9];
extern const s32 sMandragoraAttackBox[];
extern const s32 sMandragoraTerminalPartAttackBox[];
extern const s8 sMandragoraDeathParts[5][6];
extern const s16 sBelmontMoveProfile[];
extern const struct RoomEntityRecord sBelmontSceneObjects[];
extern const u16 sBelmontMeleeSounds[];
extern struct FragmentSpec sFragmentSpecs[];
extern const struct RoomEntityRecord sGrahamSceneObjects[];
extern const u8 sRecoveryPickupParticleAnimScript[];
extern const u16 sEnemyNameTextIds[];

#endif /* DATA_ENEMY_DATA_H */
