/*
 * Create function of each playable character (Soma, Julius), from the ROM.
 */
#include "types.h"
#include "data/player_data.h"

void Julius_InitEntity(struct Entity *entity);
void Soma_InitEntity(struct Entity *entity);

void (*const sPlayerInitFuncs[])(struct Entity *) = {
    Soma_InitEntity,
    Julius_InitEntity,
};
