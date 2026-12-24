/*
 * Update function of each roller variant (object 0x14, spawnParam0), from the ROM.
 */
#include "types.h"
#include "data/object_data.h"

void RollerVariant0_Update(struct Entity *entity);
void RollerVariant1_Update(struct Entity *entity);
void RollerVariant2_Update(struct Entity *entity);

void (*const sRollerVariantFuncs[])(struct Entity *entity) = {
    RollerVariant0_Update,
    RollerVariant1_Update,
    RollerVariant2_Update,
};
