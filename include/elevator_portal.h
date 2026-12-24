#ifndef ELEVATOR_PORTAL_H
#define ELEVATOR_PORTAL_H

/* Functions of object/elevator_portal.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void ChaoticRealmPortalCreate(struct Entity *entity);
extern void ChaoticRealmPortalUpdate(struct Entity *entity);
extern void ChaoticRealmVortexUpdate(struct Entity *entity);
extern void ChaoticRealmVortexCreate(struct Entity *entity);
extern void ElevatorCreate(struct Entity *entity);
extern void ElevatorUpdate(struct Entity *entity);
extern void BreakableCoinContainerCreate(struct Entity *entity);
extern void BreakableCoinContainerUpdate(struct Entity *entity);

#endif /* ELEVATOR_PORTAL_H */
