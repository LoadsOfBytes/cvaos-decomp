#ifndef BG_SCROLL_MODES_CONSTANTS_H
#define BG_SCROLL_MODES_CONSTANTS_H

/*
 * scrollMode of a room layer: how the background moves when the camera (BG1)
 * scrolls and which effect it has. Bg_UpdateScrollModes applies the mode every
 * frame to BG2 and BG3 (of the BG1 modes only BG1_SKEW_WAVE does something),
 * BgLayer_GetInitialScrollX / Y give the position when the room is loaded.
 */
#define BG_SCROLL_NONE              0  /* stays in place (left out in the room data) */

/* Moves with the camera. */
#define BG_SCROLL_WITH_BG1          1  /* same speed as BG1 */
#define BG_SCROLL_HALF_X            2  /* half speed horizontally */
#define BG_SCROLL_HALF_Y            3  /* half speed vertically; not used */
#define BG_SCROLL_HALF              4  /* half speed; not used */
#define BG_SCROLL_DOUBLE_X          5  /* double speed horizontally; not used */
#define BG_SCROLL_DOUBLE_Y          6  /* double speed vertically; not used */
#define BG_SCROLL_DOUBLE            7  /* double speed; not used */
#define BG_SCROLL_REVERSED_X        9  /* against the camera; not used */
/* FIT: speed scaled so that the layer reaches its end together with BG1. */
#define BG_SCROLL_FIT_X             11
#define BG_SCROLL_FIT_Y             12
#define BG_SCROLL_FIT               13

/* Moves on its own. */
#define BG_SCROLL_AUTO_X            8  /* one pixel per frame; not used */
#define BG_SCROLL_AUTO_Y_JULIUS     10 /* two pixels per frame once Julius is beaten; not used */
#define BG_SCROLL_SKY_PERSPECTIVE   14 /* sky drifting slower towards the horizon (Chapel) */
#define BG_SCROLL_SKY_BANDS         20 /* clouds in three bands of different speed (Floating Garden) */

/* Horizontal or vertical waves, written per scanline. */
#define BG_SCROLL_FIT_DEEP_WAVE     15 /* FIT, wave changing down the screen */
#define BG_SCROLL_FIT_WAVE          16 /* FIT, even wave */
#define BG_SCROLL_FIT_X_DEEP_WAVE   23 /* FIT_X, wave in the bottom 30 % of the screen */
#define BG_SCROLL_WITH_BG1_WAVE     24 /* WITH_BG1, wave in map rows 0xB0..0x200 */
#define BG_SCROLL_WAVE              25 /* wave in map rows 0x70..0x100 */
#define BG_SCROLL_BG1_SKEW_WAVE     26 /* set on BG1: skewed wave in map rows 0x450..0x4A0 */
#define BG_SCROLL_SKEW_WAVE_HIGH    28 /* skewed wave in map rows 0x38..0x90 */
#define BG_SCROLL_SKEW_WAVE_LOW     29 /* skewed wave in map rows 0x70..0xCC */
#define BG_SCROLL_VERTICAL_WAVE     30 /* follows BG1 horizontally, vertical wave */
#define BG_SCROLL_WITH_BG1_SWAY     31 /* WITH_BG1, the whole layer sways sideways */
#define BG_SCROLL_WARP_ROOM         36 /* WITH_BG1, fine vertical wave; rooms with a warp */

/* Affine BG2. */
#define BG_SCROLL_FLOOR_AND_CEILING 18 /* perspective of a moving floor and ceiling */
#define BG_SCROLL_SPIN_AFTER_JULIUS 21 /* rotates (realm portal), hidden until Julius is beaten */
#define BG_SCROLL_SPIN_LEGION_ROOM  27 /* rotates and pulses around the middle of Legion's room */
#define BG_SCROLL_SPIN_REALM        32 /* rotates and pulses around a point given by the realm room */

/* Special cases. */
#define BG_SCROLL_UNUSED_17         17 /* stays in place; not used */
#define BG_SCROLL_UNTIL_HEADHUNTER  19 /* WITH_BG1, hidden once Headhunter is beaten */

/* Not moved by Bg_UpdateScrollModes: BG2 belongs to an object of the room. */
#define BG_SCROLL_ROTATING_PLATFORM 22 /* RotatingPlatformUpdate */
#define BG_SCROLL_REALM_VORTEX      33 /* ChaoticRealmVortexUpdate */
#define BG_SCROLL_CHAOS             34 /* ChaosBackground_Update */
#define BG_SCROLL_SAVE_ROOM         35 /* stays in place; rooms with a save point */

#endif /* BG_SCROLL_MODES_CONSTANTS_H */
