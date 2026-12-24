#ifndef EFFECTS_H
#define EFFECTS_H

/* Functions of engine/effects.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern struct Entity *Effect_CreateFromTable(s32 x, s32 y, s32 ax, s32 ay, s32 index, u8 palette); // TODO: verify param types
extern s32 SoulAcquisition_CreateEffect(s32 kind);
extern struct Entity *Effect_CreateSharedFrame(s32 x, s32 y, s32 frame, u32 palette);
extern void Entity_EndIfActive(struct Entity *entity);
extern void PickupSource_Update(struct Entity *entity);
extern void PickupSource_Init(struct Entity *entity);
extern void PickupSource_Draw(struct Entity *entity);
extern struct Entity *Effect_SpawnShared(s32 x, s32 y, s32 script, u32 palette);
extern struct Entity *Afterimage_Create(struct Entity *entity, u16 delay, u8 count, s32 flags);
extern void Effect_SpawnAttachedAnimation(struct Entity *parent, u8 anim, u8 palette, s32 offsetX, s32 offsetY);
extern void Effect_SpawnParticleTemplateList(s16 x, s16 y, s32 index);
extern struct Entity *Effect_CreatePlayerFlash(s32 kind);
extern s32 Pickup_TrySpawnOnHit(struct Entity *entity, s32 offsetY, u8 kind, s32 amount);
/* The same function for callers that were compiled without a prototype
 * (implicit int): the arguments are not narrowed. */
extern s32 Pickup_TrySpawnOnHitWide(struct Entity *entity, s32 offsetY, s32 kind, s32 amount) asm("Pickup_TrySpawnOnHit");

#endif /* EFFECTS_H */
