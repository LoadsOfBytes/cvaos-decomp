#ifndef ANIM_FLAGS_CONSTANTS_H
#define ANIM_FLAGS_CONSTANTS_H

/*
 * Values of entity->animMode (Anim_Start*, Anim_Update): how the animation
 * steps and updates VRAM tile frames.
 */
#define ANIM_MODE_SCRIPT        0 /* RunAnimationScript (all frames resident in VRAM) */
#define ANIM_MODE_GFX_FRAME_0   1 /* Anim_UpdateGfxFrame0 (frame buffer 0 tile upload) */
#define ANIM_MODE_GFX_FRAME_1   2 /* Anim_UpdateGfxFrame1 (frame buffer 1 tile upload) */
#define ANIM_MODE_STREAMED      3 /* Anim_UpdateStreamed (streamed frames from ROM) */

/*
 * Bits of entity->animFlags (see the animation script notes in
 * structs/ewram.h): set by Anim_Start* and the Anim_Update* steppers.
 */
#define ANIM_FLAG_NONE          0 /* play once and stop at the end */
#define ANIM_FLAG_LOOP          1 /* restart the script at its end */
#define ANIM_FLAG_PAUSED        2 /* Anim_Update* do not advance */
#define ANIM_FLAG_FINISHED      4 /* the script reached its end */
#define ANIM_FLAG_DIRECT_SCRIPT 8 /* animScript given directly, not by index into the sheet */

#endif /* ANIM_FLAGS_CONSTANTS_H */
