#ifndef FLEAMAN_H
#define FLEAMAN_H

/* Functions of enemy/fleaman.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void Fleaman_DamagePlayerOnContact(struct Entity *entity);
extern void Fleaman_OnHit(struct Entity *entity, s32 attacker, u16 *hit);

#endif /* FLEAMAN_H */
