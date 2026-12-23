#ifndef ROOM_DISPLAY_CONSTANTS_H
#define ROOM_DISPLAY_CONSTANTS_H

#include "gba/display.h"

/*
 * Display register values used by the room definitions (src/data/rooms_*.c).
 * Every room has its tiles at character block 2 and the maps of BG1..BG3 at
 * screen blocks 29..31. The priority bits stay zero: Bg_SyncPriorities sets them
 * from the layer field of the room layers.
 */
#define ROOM_BGCNT(screenBase) (CREATE_BGCNT(2, screenBase, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256) | BGCNT_MOSAIC)
#define ROOM_BG1CNT ROOM_BGCNT(29)
#define ROOM_BG2CNT ROOM_BGCNT(30)
#define ROOM_BG3CNT ROOM_BGCNT(31)

/* BG2 of the rooms with a rotating or scaling background (mode 1); the size
 * is 256x256 pixels there. WRAP repeats the map outside its area. */
#define ROOM_BG2CNT_AFFINE      (CREATE_BGCNT(0, 30, BGCNT_HIGH_PRIORITY, 1) | BGCNT_MOSAIC | BGCNT_256_COLOR)
#define ROOM_BG2CNT_AFFINE_WRAP (ROOM_BG2CNT_AFFINE | BGCNT_SCREEN_OVERFLOW)

#define ROOM_DISPCNT        (DCNT_BG0 | DCNT_BG1 | DCNT_BG2 | DCNT_BG3 | DCNT_OBJ)
#define ROOM_DISPCNT_AFFINE (DCNT_MODE_1 | ROOM_DISPCNT)

/* One translucent layer over the other two and the sprites. */
#define ROOM_BLDCNT_BG1 (BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG2_SECOND_TARGET_PIXEL | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL)
#define ROOM_BLDCNT_BG2 (BLDCNT_BG2_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG1_SECOND_TARGET_PIXEL | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL)

#endif /* ROOM_DISPLAY_CONSTANTS_H */
