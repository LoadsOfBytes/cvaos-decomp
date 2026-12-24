#ifndef DOORS_H
#define DOORS_H

/* Functions of object/doors.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

struct WarpRoomEntry {
    s16 mapX;
    s16 mapY;
    void *roomDefinition;
};

extern void GateCreate(struct Entity *entity);
extern void GateUpdate(struct Entity *entity);
extern void BossDoorCreate(struct Entity *entity);
extern void BossDoorUpdate(struct Entity *entity);
extern void LinkPlayDoorCreate(struct Entity *entity);
extern void LinkPlayDoorUpdate(struct Entity *entity);
extern void OneWayBossDoorCreate(struct Entity *entity);
extern void OneWayBossDoorUpdate(struct Entity *entity);
extern void BarrierDoorCreate(struct Entity *entity);
extern void BarrierDoorUpdate(struct Entity *entity);
extern void ProximityDoorCreate(struct Entity *entity);
extern void ProximityDoorUpdate(struct Entity *entity);
extern void RoomEffectCreate(struct Entity *entity);
extern void RoomEffectUpdate(struct Entity *entity);
extern void Warp_ActivateCurrentRoom(void);
extern const struct WarpRoomEntry *Warp_GetRoomEntry(u8 index);
extern s32 Warp_FindRoomIndex(u16 x, u16 y); // return s32 or s8?

#endif /* DOORS_H */
