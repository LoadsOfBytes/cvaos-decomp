#ifndef IMP_H
#define IMP_H

/* Functions of enemy/imp.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void Imp_OnContact(struct Entity *entity);
extern void Imp_ResetFlight(struct Entity *entity);
extern void Imp_OnHit(struct Entity *entity, s32 attacker, u16 *hit);
extern s32 Imp_CreateGrabIndicator(struct Entity *entity);

#endif /* IMP_H */
