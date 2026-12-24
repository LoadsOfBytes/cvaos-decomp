#ifndef TRITON_H
#define TRITON_H

/* Functions of enemy/triton.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void Triton_UpdateMove(struct Entity *entity);
extern void Triton_UpdateAttack(struct Entity *entity);
extern struct Entity *Triton_CreateSpear(struct Entity *owner);
extern u8 Triton_LoadGraphics(struct Entity *entity);
extern void Triton_DamagePlayerOnContact(struct Entity *entity);
extern void Triton_OnHit(struct Entity *entity, s32 attacker, u16 *hit);

#endif /* TRITON_H */
