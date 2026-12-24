#ifndef BUER_H
#define BUER_H

/* Functions of enemy/buer.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void BuerChargeEffect_Update(struct Entity *entity);
extern void Buer_MoveAndRotate(struct Entity *entity, s32 mode);
extern void Buer_DamagePlayerOnContact(struct Entity *entity);
extern void Buer_OnHit(struct Entity *entity, s32 attacker, u16 *hit);

#endif /* BUER_H */
