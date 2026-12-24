#ifndef BAEL_H
#define BAEL_H

/* Functions of enemy/bael.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

/* The same function for callers that were compiled without a prototype
 * (implicit int): the arguments are not narrowed. */
extern void Bael_SpawnChargeEffectWide(s32 x, s32 y, s32 kind, s32 flip) asm("Bael_SpawnChargeEffect");

#endif /* BAEL_H */
