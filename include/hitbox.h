#ifndef HITBOX_H
#define HITBOX_H

/* Functions of engine/hitbox.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "constants/hit_flags.h"

struct HitResult;

/* Hit box passed to HitBox_SetAttack / HitBox_SetBody: offset from the entity
 * position and size in pixels. */
struct HitBoxBytes {
    s8 x;
    s8 y;
    s8 w;
    s8 h;
};

/* The same box packed into one word (built with bit-field stores). */
struct HitBoxBits {
    s32 x:8;
    s32 y:8;
    u32 w:8;
    u32 h:8;
};

extern u32 HitBox_Overlap(struct Entity *e1, struct SpriteBox *hb1, struct Entity *e2, struct SpriteBox *hb2);
extern u32 Hit_Check(struct Entity *a, struct Entity *b);
extern u32 Hit_CheckPlayerAttack(struct Entity *entity);
extern u32 Hit_CheckPlayerHurt(struct Entity *entity);
extern s32 HitBox_GetBoxes(struct SpriteBox *attack, struct SpriteBox *body, struct Entity *entity); // param types?
extern u32 Hit_CheckPair(struct HitResult *res, struct Entity *a, struct Entity *b);
extern void HitBox_UpdatePlayerRects(void);
extern void Hit_UpdateTimers(struct Entity *entity);
extern void HitBox_ClearAll(void);
extern void Hit_Disable(struct Entity *entity);
extern s32 HitBox_SetAttack(struct Entity *entity, const void *box);
extern s32 HitBox_SetBody(struct Entity *entity, void *box);
/* Box packed in one word: offset from the entity position, width and height. */
#define HITBOX(x, y, width, height)     ((u8)(x) | (u8)(y) << 8 | (u8)(width) << 16 | (u8)(height) << 24)

extern s32 HitBox_SetBodyRaw(struct Entity *entity, s32 box);
extern u16 Hit_CheckWithPlayer(struct HitResult *res, struct Entity *entity);
extern s32 HitBox_SetAttackRaw(struct Entity *entity, s32 box);
extern s32 Hit_EnableContact(struct Entity *entity, s32 type, void *onHit, void *onHurt);
extern s32 Hit_Enable(struct Entity *entity, s32 type, void *onHit, void *onHurt);

static inline void Hit_AddFlags(struct Entity *entity, u16 flags)
{
    entity->hit.flags |= flags;
}

/* The entity hurts others but cannot be hurt itself. */
static inline void Hit_SetAttackOnly(struct Entity *entity, u16 extraFlags)
{
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->hit.flags |= extraFlags;
    entity->hit.flags &= ~HIT_NO_ATTACK;
}

extern u16 Hit_CheckWithPlayerSharedHistory(struct HitResult *res, struct Entity *entity, struct Entity *owner);
extern void Hit_SetTimerOverride(s32 index, s32 value);
extern struct EntityBoxes *Hit_GetEntityBoxes(struct Entity *entity);

#endif /* HITBOX_H */
