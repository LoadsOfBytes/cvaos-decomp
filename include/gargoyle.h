#ifndef GARGOYLE_H
#define GARGOYLE_H

/* Functions of enemy/gargoyle.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void EnemyGargoyleCreate(struct Entity *entity);
extern void EnemyGargoyleUpdate(struct Entity *entity);

#endif /* GARGOYLE_H */
