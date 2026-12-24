#ifndef ENTITY_HIT_H
#define ENTITY_HIT_H

#include "gba.h"
#include "structs/ewram.h"
#include "structs/entity_boxes.h"
#include "player_level.h"

struct Box8 {
    u32 w0;
    u32 w1;
};

/* Output of the collision checks Hit_CheckPair / Hit_CheckWithPlayer. */
struct HitResult {
    u16 flags;      /* bit 0: first entity was hit, bit 1/2/3/4: second entity hit by ... */
    u16 typeA;
    u16 typeB;
    u8 resA;
    u8 resB;
    struct Box8 box; /* copy of the overlap rectangle */
};

u16 Hit_CheckWithPlayer(struct HitResult *res, struct Entity *entity);

#endif
