#ifndef BESTIARY_H
#define BESTIARY_H

/* Functions of menu/bestiary.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern s32 BestiaryMenu_MoveCursor(struct Entity *page, s32 input);
extern void BestiaryMenu_ReleaseResources(void);
extern void BestiaryMenu_DrawList(struct Entity *page);
extern s32 Bestiary_IsEnemyDefeated(s32 id);

extern void BestiaryMenu_UpdateDetailScreen(struct Entity *entity);
extern void BestiaryMenu_UpdateDetail(struct Entity *page);
extern void BestiaryMenu_Close(struct Entity *page);

#endif /* BESTIARY_H */
