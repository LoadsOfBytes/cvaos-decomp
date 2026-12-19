/*
 * Update function of each roller variant (object 0x14, spawnParam0), from the ROM.
 */
#include "types.h"
#include "data/object_data.h"

void RollerVariant0_Update(struct EwramData_EntityData *entity);
void RollerVariant1_Update(struct EwramData_EntityData *entity);
void RollerVariant2_Update(struct EwramData_EntityData *entity);

void (*const sRollerVariantFuncs[])(struct EwramData_EntityData *entity) = {
    RollerVariant0_Update,
    RollerVariant1_Update,
    RollerVariant2_Update,
};
