#ifndef NEMESIS_H
#define NEMESIS_H

/* Functions of enemy/nemesis.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void Nemesis_UpdatePositioning(struct Entity *entity);
extern void Nemesis_UpdateAttackSelection(struct Entity *entity);
extern void Nemesis_UpdateTurningAttack(struct Entity *entity);
extern void Nemesis_UpdateScriptedAttack(struct Entity *entity);
extern void Nemesis_UpdateSpinLunge(struct Entity *entity);
extern void Nemesis_UpdatePartnerFlight(struct Entity *entity);
extern void Nemesis_UpdateDeath(struct Entity *entity);
extern s32 Nemesis_CreatePartner(struct Entity *parent);
extern void Nemesis_SetAfterimagesHidden(struct Entity *entity, s32 hidden);
extern void Nemesis_UpdateBestiaryPreview(struct Entity *entity);
extern void Nemesis_OnContact(struct Entity *entity);
extern void Nemesis_CreateAfterimages(struct Entity *entity);
extern void Nemesis_OnHit(struct Entity *entity, s32 hit, u16 *data);

#endif /* NEMESIS_H */
