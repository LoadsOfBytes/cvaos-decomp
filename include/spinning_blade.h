#ifndef SPINNING_BLADE_H
#define SPINNING_BLADE_H

/* Functions of object/spinning_blade.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void SpinningBladeUpdate(struct EwramData_EntityData *entity);
extern void SpinningBladeCreate(struct EwramData_EntityData *entity);
extern void SpinningBlade_OnHit(struct EwramData_EntityData *entity);
extern void SpinningBlade_Draw(struct EwramData_EntityData *entity);
extern void ConveyorSwitchCreate(struct EwramData_EntityData *entity);
extern void ConveyorSwitchUpdate(struct EwramData_EntityData *entity);
extern void EmptyObject1ACreate(struct EwramData_EntityData *entity);
extern void EmptyObject1AUpdate(struct EwramData_EntityData *entity);

#endif /* SPINNING_BLADE_H */
