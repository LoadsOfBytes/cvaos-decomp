#ifndef SPINNING_BLADE_H
#define SPINNING_BLADE_H

/* Functions of object/spinning_blade.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void SpinningBladeUpdate(struct Entity *entity);
extern void SpinningBladeCreate(struct Entity *entity);
extern void SpinningBlade_OnHit(struct Entity *entity);
extern void SpinningBlade_Draw(struct Entity *entity);
extern void ConveyorSwitchCreate(struct Entity *entity);
extern void ConveyorSwitchUpdate(struct Entity *entity);
extern void EmptyObject1ACreate(struct Entity *entity);
extern void EmptyObject1AUpdate(struct Entity *entity);

#endif /* SPINNING_BLADE_H */
