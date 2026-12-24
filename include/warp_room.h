#ifndef WARP_ROOM_H
#define WARP_ROOM_H

/* Functions of object/warp_room.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void WarpRoom_UpdateFadeExit(struct Entity *entity);
extern void WarpRoomCreate(struct Entity *entity);
extern void CrusherCreate(struct Entity *entity);
extern void CrusherUpdate(struct Entity *entity);

#endif /* WARP_ROOM_H */
