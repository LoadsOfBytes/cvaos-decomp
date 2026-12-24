#ifndef SWITCH_DOORS_H
#define SWITCH_DOORS_H

/* Functions of object/switch_doors.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void FloorSwitchGateCreate(struct Entity *entity);
extern void FloorSwitchGateUpdate(struct Entity *entity);
extern void RotatingPlatformUpdate(struct Entity *entity);
extern void RotatingPlatformCreate(struct Entity *entity);
extern void SwingDoorCreate(struct Entity *entity);
extern void SwingDoorUpdate(struct Entity *entity);

#endif /* SWITCH_DOORS_H */
