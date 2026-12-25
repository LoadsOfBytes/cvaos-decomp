#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

/* States of MainMenu (entity->state). */
enum {
    MAIN_MENU_STATE_HIDDEN = 0,
    MAIN_MENU_STATE_CHOICE = 1,
    MAIN_MENU_STATE_GAME_START = 2,
    MAIN_MENU_STATE_DATA_COPY = 4,
    MAIN_MENU_STATE_DATA_DELETE = 5,
    MAIN_MENU_STATE_NAME_ENTRY = 6,
    MAIN_MENU_STATE_SAVE_SELECT = 7,
};

/* Entries of the main menu (entity->subState), index of the submenu functions. */
enum {
    MAIN_MENU_CHOICE_GAME_START = 0,
    MAIN_MENU_CHOICE_DATA_COPY = 1,
    MAIN_MENU_CHOICE_DATA_DELETE = 2,
    MAIN_MENU_CHOICE_COUNT = 3,
};

void MainMenu_SetHighlightWindow(u8 left, u8 right, u8 top, u8 bottom);
void MainMenu_PrintMessage(s32 entry);
void MainMenu_DrawSlotList(struct Entity *entity);
void MainMenu_DrawCopySlotList(struct Entity *entity);
void MainMenu_DrawNameEntry(struct Entity *entity);
void SaveSelect_Draw(struct Entity *entity);
void MainMenu_DrawSelectionMarkers(struct Entity *entity, s16 x, s16 y);
void MainMenu_Draw(struct Entity *entity);
void MainMenu_InitEntity(struct Entity *entity);
void MainMenu_FreeEntity(struct Entity *entity);
void MainMenu_DrawSlotSummary(struct Entity *entity, struct SaveHeader *header, s32 tileX, s32 tileY, s32 panel);
void MainMenu_ShowSlotInfo(struct Entity *entity, s32 slot);
void MainMenu_ShowCopySlots(struct Entity *entity, s32 srcSlot, s32 dstSlot);
void MainMenu_InitGameStart(struct Entity *entity);
s32 MainMenu_UpdateGameStart(struct Entity *entity);
void MainMenu_InitDataCopy(struct Entity *entity);
s32 MainMenu_UpdateDataCopy(struct Entity *entity);
s32 MainMenu_UpdateDataDelete(struct Entity *entity);
void SaveSelect_ShowSlot(struct Entity *entity, s32 slot);
void SaveSelect_SetupMessageWindow(s32 choice);
void SaveSelect_InitScreen(struct Entity *entity);
s32 SaveSelect_Update(struct Entity *entity);
void MainMenu_InitDataDelete(struct Entity *entity);
void SaveSelect_Open(struct Entity *entity);
void SaveSelect_Close(struct Entity *entity);
void MainMenu_OpenNameEntry(struct Entity *entity);
s32 MainMenu_UpdateNameEntry(struct Entity *entity);
void GameFlags_SetAllExceptWord1(void);

#endif /* MAIN_MENU_H */
