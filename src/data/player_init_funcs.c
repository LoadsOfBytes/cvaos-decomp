/*
 * Create function of each playable character (Soma, Julius), from the ROM.
 */
#include "types.h"
#include "data/player_data.h"

void Julius_InitEntity(struct EwramData_EntityData *entity);
void Soma_InitEntity(struct EwramData_EntityData *entity);

void (*const sPlayerInitFuncs[])(struct EwramData_EntityData *) = {
    Soma_InitEntity,
    Julius_InitEntity,
};
