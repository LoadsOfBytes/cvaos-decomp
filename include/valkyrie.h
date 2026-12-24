#ifndef VALKYRIE_H
#define VALKYRIE_H

/* Functions of enemy/valkyrie.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void EnemyValkyrieCreate(struct Entity *entity);
extern void EnemyValkyrieUpdate(struct Entity *entity);

#endif /* VALKYRIE_H */
