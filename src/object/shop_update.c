/*
 * Shop backgrounds, open and update, room object 0x20 and the object table helpers (creation from the object table, interactions, animation).
 */
#include "shop_update.h"
#include "core.h"
#include "in_game.h"
#include "bg_effects.h"
#include "room_entities.h"
#include "map_flags.h"
#include "sound.h"
#include "gba/dma.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "player_core.h"
#include "blue_souls.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "switch_doors.h"
#include "pause_menu.h"
#include "scenes_talk_ending.h"
#include "soul_menu.h"
#include "text12.h"
#include "text_window.h"
#include "entity_common.h"
#include "shop.h"
#include "data/graphics.h"
#include "data/object_data.h"
#include "syscalls.h"
#include "menu_common.h"
#include "constants/game_flags.h"
#include "constants/songs.h"
#include "constants/languages.h"
#include "constants/text_ids.h"
#include "structs/entity_render_flags.h"
#include "bg_and_collision.h"
#include "hitbox.h"
#include "palette.h"
#include "math_inline.h"

extern void (*const sEventSceneCreateFuncs[])(struct EwramData_EntityData *entity);
extern u32 (*const sEventSceneUpdateFuncs[])(struct EwramData_EntityData *entity);

void ObjectTable_UpdateAnimation(struct EwramData_EntityData *entity);

/* States of ShopMenu (entity->state). */
enum {
    SHOP_MENU_STATE_CATEGORY = 0,
    SHOP_MENU_STATE_SELL = 2,
};

/**
 * @brief Set up the shop BG layers, palette and language-specific graphics
 * and the text window.
 */
void Shop_SetupBackgrounds(void)
{
    u8 *localizedGfx;

    gIwramData.dispCnt &= ~(DCNT_BG2 | DCNT_BG3 | DCNT_WIN0 | DCNT_WIN1 | DCNT_WINOBJ);
    gDisplayRegisters.bgCnt[0] = CREATE_BGCNT(1, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256);
    gDisplayRegisters.bgCnt[1] = CREATE_BGCNT(0, 29, BGCNT_HIGH_MID_PRIORITY, BGCNT_SIZE_256x256);
    gDisplayRegisters.bgOfs[0].hOfs = 0;
    gDisplayRegisters.bgOfs[0].vOfs = 0;
    BgPalette_Load(sShopBgPalette);
    switch (gEwramData->gameState.language)
    {
    case LANGUAGE_FRENCH:
        Gfx_CopyResource(sShopBgGfxLanguage2, (void *)VRAM_BASE, 0);
        localizedGfx = sLocalizedWindowGfxLanguage2;
        break;
    case LANGUAGE_GERMAN:
        Gfx_CopyResource(sShopBgGfxLanguage3, (void *)VRAM_BASE, 0);
        Gfx_CopyResource(sShopBgGfxLanguage3Extra, (void *)(VRAM_BASE + 0x2000), 0);
        localizedGfx = sLocalizedWindowGfxLanguage3;
        break;
    default:
        Gfx_CopyResource(sShopBgGfx, (void *)VRAM_BASE, 0);
        localizedGfx = sLocalizedWindowGfx;
        break;
    }
    Gfx_CopyResource(localizedGfx, (void *)(VRAM_BASE + 0xA000), 0);
    Text_SetTileBuffer((void *)(VRAM_BASE + 0x4000));
    BgPalette_LoadRange(sTextBgPalette, 0, 1, 0xF);
    Text_SetForegroundColor(8);
    Text_SetBackgroundColor(0);
    Text12_SetRegion(0, 0, 0x29, 4);
    Text12_ClearRegion();
    Text12_SetRegion(0, 1, 0x25, 3);
    Text12_SetCursor(0, 1);
}

/**
 * @brief Save the display, palette and BG1 map state, pause the game and
 * enter in-game sub-mode 9 (the shop) at step 0.
 */
void Shop_Open(void)
{
    struct GameState *gameState = &gEwramData->gameState;

    Display_SaveState();
    Palette_SaveState();
    BgMap_SaveSelection(1);
    gEwramData->bgControlMinWriteLevel = gEwramData->unusedWriteLevel = 3;
    gDisplayRegisters.bldCnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT;
    gEwramData->paused = 1;
    gameState->subMode = SUB_MODE_SHOP;
    gameState->subModeStep = 0;
}

/* Steps of Shop_Update. */
enum {
    SHOP_STEP_OPEN = 0,
    SHOP_STEP_FADE_IN = 1,
    SHOP_STEP_SELECT_CATEGORY = 2,
    SHOP_STEP_CLOSE = 3,
    SHOP_STEP_FADE_BACK = 4,
    SHOP_STEP_OPEN_LIST = 10,
    SHOP_STEP_LIST_FADE_IN = 11,
    SHOP_STEP_LIST = 12,
    SHOP_STEP_CLOSE_LIST = 13,
};

/**
 * @brief In-game sub-mode 9: shop entry, category selection (buy/sell), the
 * item list and the return to the room. Return nonzero when done.
 */
s32 Shop_Update(struct GameState *context)
{
    struct EwramData_EntityData *menu = &gEwramData->entityData[18];
    s32 repeated = gEwramData->inputData.repeatedInput;
    s32 pressed = gEwramData->inputData.newInput;
    s32 result = 0;
    switch (context->subModeStep)
    {
    case SHOP_STEP_OPEN:
        Entity_UpdateAll();
        if (++gDisplayRegisters.bldY == 16)
        {
            s32 i;
            void *bg;
            ItemIconCache_Save();
            ObjGfx_SaveState();
            ObjAffine_SaveState();
            Shop_SetupBackgrounds();
            MenuCursor_LoadGraphics(menu);
            Cursor_StartAnimation();
            menu->state = SHOP_MENU_STATE_CATEGORY;
            menu->subState = 0;
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
            Text12_SetRegion(0, 2, 37, 3);
            Text12_ClearRegion();
            for (i = 0; i < 4; i++)
                HudMap_WriteTiles(2, i + 16, 0xF060 + i * 32, 29);
            Text12_PrintTwoLineEntryAt(menu->subState + TEXT_SHOP_BUY, 2);
            switch (gEwramData->gameState.language)
            {
            case LANGUAGE_FRENCH:
                bg = (void *)sShopBgMap3;
                break;
            case LANGUAGE_GERMAN:
                bg = (void *)sShopBgMap2;
                break;
            default:
                bg = (void *)sShopBgMap;
                break;
            }
            BgMap_Setup(1, bg, 0, 0);
            context->subModeStep++;
            PlaySong(48);
        }
        break;
    case SHOP_STEP_FADE_IN:
        if (--gDisplayRegisters.bldY == 0)
            context->subModeStep++;
        break;
    case SHOP_STEP_SELECT_CATEGORY:
        if (pressed & (KEY_A | KEY_B))
        {
            if ((pressed & KEY_B) || menu->subState == 2)
            {
                PlaySong(SE_MENU_BACK);
                context->subModeStep++;
            }
            else
            {
                menu->ext.menuPage.cursor = 0;
                PlaySong(SE_MENU_CONFIRM);
                context->subModeStep = SHOP_STEP_OPEN_LIST;
            }
        }
        else if (repeated & (KEY_UP | KEY_DOWN))
        {
            s32 choice = menu->subState;
            s32 direction = repeated & KEY_UP;
            s32 next = choice + 1;
            if (direction)
                next = choice + 2;
            menu->subState = Mod(next, 3);
            Text12_ClearRegion();
            Text12_PrintTwoLineEntryAt(menu->subState + TEXT_SHOP_BUY, 2);
            PlaySong(SE_MENU_CURSOR);
        }
        break;
    case SHOP_STEP_CLOSE:
        if (++gDisplayRegisters.bldY == 16)
        {
            u8 *gfx;
            struct RoomDefinition *room;
            EntityDelete(menu);
            MenuItemIcon_Delete();
            switch (gEwramData->gameState.language)
            {
            case LANGUAGE_FRENCH:
                gfx = (void *)sMenuCursorGfxLanguage2;
                break;
            case LANGUAGE_GERMAN:
                gfx = (void *)sMenuCursorGfxLanguage3;
                break;
            default:
                gfx = (void *)sMenuCursorGfx;
                break;
            }
            ObjGfx_Unload(ObjGfx_Find(gfx));
            ItemIconCache_Restore();
            room = context->currentRoomDefinition;
            Room_LoadGraphics(room);
            ObjGfx_RestoreState();
            ObjAffine_RestoreState();
            Room_LoadPalettes(room);
            Palette_RestoreState();
            Hud_Init();
            BgMap_Setup(1, gEwramData->savedBgMetadata, gEwramData->savedBgScrollX, gEwramData->savedBgScrollY);
            context->subModeStep++;
        }
        break;
    case SHOP_STEP_FADE_BACK:
        Entity_UpdateAll();
        Display_RestoreState();
        if (--gDisplayRegisters.bldY == 0)
        {
            struct EwramData *updated;

            gDisplayRegisters.bldCnt |= BLDCNT_SCREEN_SECOND_TARGET;
            gEwramData->paused = 0;
            updated = gEwramData;
            updated->unusedWriteLevel = 0;
            updated->bgControlMinWriteLevel = 0;
            result = 1;
        }
        break;
    case SHOP_STEP_OPEN_LIST:
        if (++gDisplayRegisters.bldY == 16)
        {
            menu->state = menu->subState + 1;
            switch (gEwramData->gameState.language)
            {
            case LANGUAGE_FRENCH:
                BgMap_Setup(1, sShopBgMaps[menu->subState + 2], 0, 0);
                break;
            case LANGUAGE_GERMAN:
                BgMap_Setup(1, sShopBgMaps[menu->subState + 4], 0, 0);
                break;
            default:
                BgMap_Setup(1, sShopBgMaps[menu->subState], 0, 0);
                break;
            }
            gDisplayRegisters.bgOfs[0].hOfs = 0;
            menu->subState = 0;
            menu->stage = 0;
            context->subModeStep++;
        }
        break;
    case SHOP_STEP_LIST_FADE_IN:
        if (gDisplayRegisters.bldY == 16)
            Shop_OpenList(context, menu);
        if (--gDisplayRegisters.bldY == 0)
            context->subModeStep++;
        break;
    case SHOP_STEP_LIST:
        if (Shop_UpdateList(context, menu))
            context->subModeStep++;
        break;
    case SHOP_STEP_CLOSE_LIST:
        if (++gDisplayRegisters.bldY == 16)
        {
            s32 i;
            void *bg;
            menu->subState = menu->state - 1;
            menu->state = SHOP_MENU_STATE_CATEGORY;
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
            Text12_SetRegion(0, 2, 37, 3);
            Text12_ClearRegion();
            for (i = 0; i < 4; i++)
                HudMap_WriteTiles(2, i + 16, 0xF060 + i * 32, 29);
            Text12_PrintTwoLineEntryAt(menu->subState + TEXT_SHOP_BUY, 2);
            switch (gEwramData->gameState.language)
            {
            case LANGUAGE_FRENCH:
                bg = (void *)sShopBgMap3;
                break;
            case LANGUAGE_GERMAN:
                bg = (void *)sShopBgMap2;
                break;
            default:
                bg = (void *)sShopBgMap;
                break;
            }
            BgMap_Setup(1, bg, 0, 0);
            context->subModeStep = SHOP_STEP_FADE_IN;
        }
        break;
    }
    if (context->subModeStep != SHOP_STEP_OPEN)
        Shop_DrawCursors(menu);
    UpdateInGameTimer();
    return result;
}

/**
 * @brief 5B42C | Object 0x20 create. Deleted unless (HP > 0 or stateFlags bit
 * 0x200000), eventScenesDisabled clear and (Soma or STATE_ENDING_JULIUS); runs the
 * create of its variant, then (unless deleteRequested is set) sets stateFlags bit
 * 0x200, stores itself in sceneController and releases the player input.
 */
void EventSceneControllerCreate(struct EwramData_EntityData *entity)
{
    if (gEwramData->playerStatus.currentHP <= 0 && !(gEwramData->gameState.stateFlags & STATE_CHAOS_FIGHT))
    {
        EntityDelete(entity);
        return;
    }
    if (gEwramData->gameState.eventScenesDisabled
        || (gEwramData->playerStatus.currentCharacter && !(gEwramData->gameState.stateFlags & STATE_ENDING_JULIUS)))
    {
        EntityDelete(entity);
        return;
    }
    sEventSceneCreateFuncs[entity->spawnParam0](entity);
    if (entity->deleteRequested)
    {
        EntityDelete(entity);
        return;
    }
    gEwramData->gameState.stateFlags |= STATE_HUD_MESSAGES_BLOCKED;
    Hud_CloseMessageWindow();
    RedSoul_CancelAll();
    BlueSoul_StopAll();
    Game_SetMenusEnabled(0);
    gEwramData->gameState.sceneController = entity;
    if (gEwramData->gameState.stateFlags & STATE_EVENT_RUNNING)
        SetPlayerInput(INPUT_PRIORITY_HIGH, KEY_NONE);
    Conversation_Reset();
}

/**
 * @brief 5B510 | Object 0x20 update: run the update of its variant and feed
 * its result to SetPlayerInput while STATE_EVENT_RUNNING is set.
 */
void EventSceneControllerUpdate(struct EwramData_EntityData *entity)
{
    u32 playerInputs;
    struct EwramData *ewram = gEwramData;

    if (ewram->gameState.stateFlags & STATE_AREA_NAME_SHOWN)
        ewram->hBlankEffect.requestStop = 1;
    if ((s8)entity->state < 0)
    {
        if (ewram->gameState.textWindowOpening)
            TextWindow_AdjustOpening(-3);
    }
    else if ((gEwramData->inputData.newInput & KEY_START) && (ewram->gameState.systemFlags & 2)
        && !(gEwramData->gameState.stateFlags & STATE_ENDING_SEQUENCE))
    {
        ewram->gameState.textWindowState = TEXT_WINDOW_STATE_HIDE;
    }
    playerInputs = sEventSceneUpdateFuncs[entity->spawnParam0](entity);
    if (gEwramData->gameState.stateFlags & STATE_EVENT_RUNNING)
    {
        SetPlayerInput(INPUT_PRIORITY_HIGH, playerInputs);
        Game_SetMenusEnabled(0);
    }
    else
    {
        Game_SetMenusEnabled(1);
    }
}

/**
 * @brief 5B5E8 | Create an entity running ObjectTable_UpdateAnimation, set up
 * from entry kind of sObjectTableGraphics (layer 0x11, scrollWithBg); NULL on
 * failure (the entity is then deleted twice, as in the original).
 */
struct EwramData_EntityData *Entity_CreateFromObjectTable(s32 kind)
{
    struct ObjectTableGraphics table[12];
    struct EwramData_EntityData *child = Entity_CreateObject(ObjectTable_UpdateAnimation);

    if (child == NULL)
        return NULL;
    memcpy(table, sObjectTableGraphics, sizeof(table));
    if (Entity_LoadGraphics(child, table[kind].graphics, table[kind].palette, 0, table[kind].spriteSheet))
    {
        child->spriteLayer = 0x11;
        child->scrollWithBg = 1;
        return child;
    }
    EntityDelete(child);
    EntityDelete(child);
    return NULL;
}

/**
 * @brief Clear interaction flags, restore the existing input gate, store the
 * deletion request, close text for a negative signed state and reset
 * rendering/conversation state.
 */
void Interaction_End(struct EwramData_EntityData *entity, s32 deleteEntity)
{
    struct EwramData *ewram;

    gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
    gEwramData->gameState.stateFlags &= ~STATE_HUD_MESSAGES_BLOCKED;
    Game_SetMenusEnabled(1);
    entity->deleteRequested = deleteEntity;
    if ((s8)entity->state < 0)
        TextWindow_Close();
    ewram = gEwramData;
    ewram->unusedWriteLevel = 0;
    ewram->bgControlMinWriteLevel = 0;
    Display_SetDefaultBlend();
    Conversation_Reset();
}

/**
 * @brief Reset interaction progress, set interaction flag 1, begin the text
 * window and clear the existing input gate; return one.
 */
s32 Interaction_BeginText(s32 textId)
{
    struct GameState *gameState = &gEwramData->gameState;

    gameState->subModeStep = 0;
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
    TextWindow_Begin(textId);
    Game_SetMenusEnabled(0);
    return 1;
}

/**
 * @brief Clear interaction flag 1, set the existing input gate and mark caller
 * record byte 4 as one; return the gate setter result.
 */
s32 Interaction_EndAndMarkRecord(u8 *record)
{
    s32 result;

    gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
    result = Game_SetMenusEnabled(1);
    record[4] = 1;
    return result;
}

/**
 * @brief Advance animation only; used as the update callback by
 * Entity_CreateFromObjectTable.
 */
void ObjectTable_UpdateAnimation(struct EwramData_EntityData *entity)
{
    Anim_Update(entity);
}

/**
 * @brief 5B754 | Set up entity from entry kind of sObjectTableGraphics
 * (layer 0x11, scrollWithBg); delete it and return 0 on failure.
 */
s32 Entity_SetupFromObjectTable(struct EwramData_EntityData *entity, s32 kind)
{
    struct ObjectTableGraphics table[12];

    memcpy(table, sObjectTableGraphics, sizeof(table));
    if (!Entity_LoadGraphics(entity, table[kind].graphics, table[kind].palette, 0, table[kind].spriteSheet))
    {
        EntityDelete(entity);
        return 0;
    }
    entity->spriteLayer = 0x11;
    entity->scrollWithBg = 1;
    return 1;
}

/**
 * @brief 5B7BC | 1 when the player (playerState.player) faces target: the
 * player is left of it and not flipped, or right of/level with it and flipped.
 */
u8 Player_IsFacingEntity(struct EwramData_EntityData *target)
{
    u8 facing = 0;
    struct EwramData_EntityData *player = gEwramData->playerState.player;

    if ((s16)player->posX.split.pixel < (s16)target->posX.split.pixel)
    {
        if (!player->flipX)
            facing = 1;
    }
    else
    {
        u8 flipBit = *ENTITY_RENDER_FLAGS_ADDRESS(player) & ENTITY_RENDER_FLIP_X;
        facing = flipBit != 0;
    }
    return facing;
}

/**
 * @brief 5B814 | Horizontal position of the player relative to the window
 * [centerX - outerWidth / 2, +outerWidth): 1 outside it; inside it -1 when
 * within innerWidth / 2 of centerX's left side, else 0. (Hypothesis from the
 * arithmetic.)
 */
s32 Player_GetZoneAroundX(u16 centerX, u16 innerWidth, u16 outerWidth)
{
    if ((u16)(gEwramData->playerState.player->posX.split.pixel - (centerX - (outerWidth >> 1))) < outerWidth)
    {
        if ((u16)(gEwramData->playerState.player->posX.split.pixel - (centerX - (innerWidth >> 1))) < innerWidth)
            return -1;
        return 0;
    }
    return 1;
}

/**
 * @brief Return 1 when FLAG_SOMA_AWAKENED is set.
 */
u32 GameFlag_IsSomaAwakened(void)
{
    u32 result = 0;
    if (GameFlag_GetMask(FLAG_SOMA_AWAKENED))
        result = 1;
    return result;
}

/**
 * @brief 5B878 | PlaySong(song).
 */
void Sound_Play(u16 song)
{
    PlaySong(song);
}
