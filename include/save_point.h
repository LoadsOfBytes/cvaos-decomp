#ifndef SAVE_POINT_H
#define SAVE_POINT_H

/* Functions of object/save_point.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern s32 SavePoint_SpawnOrbitLights(struct Entity *parent);
extern void SaveWarpRoomWallCreate(struct Entity *entity);
extern void SaveWarpRoomWallUpdate(struct Entity *entity);
extern void EmptyObject1ECreate(struct Entity *entity);
extern void EmptyObject1EUpdate(struct Entity *entity);
extern s32 SavePoint_SpawnAnimParts(struct Entity *parent);
extern void SavePointCreate(struct Entity *entity);
extern void SavePointUpdate(struct Entity *entity);

#endif /* SAVE_POINT_H */
