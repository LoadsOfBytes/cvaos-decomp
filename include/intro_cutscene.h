#ifndef INTRO_CUTSCENE_H
#define INTRO_CUTSCENE_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

s32 GameModeBossRushMenuUpdate(void);
s32 GameModeEmpty9Update(void);
s32 GameModeIntroCutsceneUpdate(void);
void Game_SetStartPosition(s32 index);
void IntroCutscene_UpdateRisingSprite(struct Entity *entity);
void IntroCutscene_DrawMirrored(struct Entity *entity);
void IntroCutscene_UpdateDriftingSprite(struct Entity *entity);
void IntroCutscene_UpdateShrinkingSprite(struct Entity *entity);
void IntroCutscene_UpdateFloatingSprite(struct Entity *entity);
s32 IntroCutsceneText_PrintNextLine(struct Entity *entity);
void IntroCutscene_CreateEntities(struct Entity *entity);
struct Entity *IntroCutscene_CreateSprite(EntityFunc updateFunc, u8 palette);
void IntroCutsceneText_Update(struct Entity *entity);

#endif /* INTRO_CUTSCENE_H */
