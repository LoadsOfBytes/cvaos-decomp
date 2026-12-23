#ifndef ENEMY_VARIANT_B7E80_H
#define ENEMY_VARIANT_B7E80_H

#include "types.h"
#include "constants/attack_attributes.h"
#include "constants/hit_reactions.h"

/* Variants selected by SkullMillioneFamily_Init: Skull Millione, Cagnazzo, Lubicant.
 * Layout is established by the effect, graphics and movement helpers. */
struct SkullMillioneFamilyVariant {
    void *sprites;
    u8 palette;
    u8 behaviorFlags;
    s8 swayMultiplier;
    u8 activationDelay;
    u16 attackAttributes; /* ATTACK_ATTR_* of the dive */
    u16 reaction; /* HIT_REACTION_* */
    s32 approachSpeed;
    s32 diveSpeed;
}; /* size = 0x14 */

extern const struct SkullMillioneFamilyVariant sSkullMillioneFamilyVariants[];

#endif
