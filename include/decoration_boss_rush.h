#ifndef DECORATION_BOSS_RUSH_H
#define DECORATION_BOSS_RUSH_H

/* Functions of object/decoration_boss_rush.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void BossRushResultCreate(struct Entity *entity);
extern void BossRushResultUpdate(struct Entity *entity);
extern void BossRushTimerStarterCreate(struct Entity *entity);
extern void BossRushTimerStarterUpdate(struct Entity *entity);
extern void RoomDecorationCreate(struct Entity *entity);
extern void RoomDecorationUpdate(struct Entity *entity);
extern void WreckingBallCreate(struct Entity *entity);
extern void WreckingBallUpdate(struct Entity *entity);

#endif /* DECORATION_BOSS_RUSH_H */
