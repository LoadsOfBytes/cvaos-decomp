#ifndef PLATFORMS_H
#define PLATFORMS_H

/* Functions of object/platforms.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void InputChallengePlatformCreate(struct Entity *entity);
extern void InputChallengePlatformUpdate(struct Entity *entity);
extern void VerticalPlatformCreate(struct Entity *entity);
extern void VerticalPlatformUpdate(struct Entity *entity);
extern void HorizontalPlatformCreate(struct Entity *entity);
extern void HorizontalPlatformUpdate(struct Entity *entity);

#endif /* PLATFORMS_H */
