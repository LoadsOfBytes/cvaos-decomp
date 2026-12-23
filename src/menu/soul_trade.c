#include "core.h"
#include "main_menu.h"
#include "soul_trade.h"
#include "save_data.h"
#include "soul_inventory.h"
#include "gameplay.h"
#include "sound.h"
#include "agb_multi_sio_sync.h"
#include "gba.h"

#include "constants/main.h"
#include "constants/songs.h"
#include "constants/languages.h"
#include "constants/text_ids.h"

#include "data/interrupt_table.h"
#include "data/debug_font.h"

#include "structs/agb_sram.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "math_anim.h"
#include "menu_common.h"
#include "obj_gfx.h"
#include "palette.h"
#include "soul_menu.h"
#include "text12.h"
#include "data/graphics.h"
#include "data/player_data.h"
#include "entity_inline.h"

u32 sSoulTypeCounts[4] = {
    0x37, 0x18, 0x23, 0x8
};

/**
 * @brief Fill the list at entityScratchBuffer with the owned souls of the kind,
 * skipping the five untradeable entries of sKeySouls, and pad it with 0xFF.
 * Return 1 when the list is not empty.
 */
s16 SoulTrade_BuildSoulList(s32 soulType)
{
    s16 any;
    s32 j;
    s32 i;
    s32 count;
    const struct SoulKey *excluded;
    s32 soulCount;
    s32 keep;

    soulCount = sSoulTypeCounts[soulType];
    count = 0;
    any = 1;

    for (i = 0; i < soulCount;)
    {
        if (SoulInventory_GetSoulTotal(soulType, i) == 0)
        {
            i++;
        }
        else
        {
            excluded = sKeySouls;
            j = 0;

            do
            {
                if (((soulType == excluded->soulType) && (i == (excluded->oneBasedSoulId - 1))))
                {
                    keep = 0;
                    break;
                }
                j += 1;
                excluded += 1;
                keep = 1;
            } while (j < 5);

            if (keep)
            {
                count[gEwramData->entityScratchBuffer] = i;
                i++;
                count++;
            }
            else
            {
                i++;
            }
        }
    }

    if (count == 0)
    {
        any = 0;
    }

    for (; count < 0x80; count++)
    {
        count[gEwramData->entityScratchBuffer] = 0xFF;
    }
    return any;
}

/* One cursor helper for all three moves; it negates its own parameter in the
 * backward branch and walks an explicit byte pointer in the forward one. */
static inline u8 SlotAt(s32 i)
{
    return i[gEwramData->entityScratchBuffer];
}

static inline s16 MoveCursor(s32 cursor, s32 delta)
{
    s32 count;

    count = 0;
    if (delta >= 0)
    {
        while (count < delta)
        {
            cursor++;
            count++;
            if (cursor[gEwramData->entityScratchBuffer] == 0xFF)
                return cursor - 1;
        }
    }
    else
    {
        delta = -delta;
        while (count < delta)
        {
            cursor--;
            count++;
            if (cursor < 0)
                return cursor + 1;
        }
    }
    return cursor;
}

static inline s32 FindSlot(s32 top, u8 id)
{
    s32 i;

    for (i = 0; i < 0x80; i++)
    {
        if (i[gEwramData->entityScratchBuffer] == id)
        {
            i -= top;
            if (i < 0)
                i = 0;
            return i;
        }
    }
    return -1;
}

/**
 * @brief Move the soul list cursor by delta entries, scrolling the eight-row
 * window when needed; select the soul under it. Return 1 when the
 * window scrolled.
 */
s32 SoulTrade_MoveListCursor(struct EwramData_EntityData *entity, s32 delta)
{
    s16 pos;

    if (delta > 0)
    {
        pos = MoveCursor(entity->ext.soulTrade.listRow + entity->ext.soulTrade.listTop, delta);
        if (pos >= 0)
        {
            entity->ext.soulTrade.selected.value = SlotAt(pos);
            if (pos >= entity->ext.soulTrade.listTop + 8)
            {
                pos = MoveCursor(entity->ext.soulTrade.listTop, delta);
                if (pos >= 0)
                {
                    entity->ext.soulTrade.listTop = pos;
                    entity->ext.soulTrade.listRow = FindSlot(entity->ext.soulTrade.listTop, entity->ext.soulTrade.selected.low);
                    return 1;
                }
            }
            else
            {
                entity->ext.soulTrade.listRow = FindSlot(entity->ext.soulTrade.listTop, entity->ext.soulTrade.selected.value);
            }
        }
    }
    else if (delta < 0)
    {
        pos = MoveCursor(entity->ext.soulTrade.listRow + entity->ext.soulTrade.listTop, delta);
        if (pos >= 0)
        {
            entity->ext.soulTrade.selected.value = SlotAt(pos);
            if (pos < entity->ext.soulTrade.listTop)
            {
                pos = MoveCursor(entity->ext.soulTrade.listTop, delta);
                if (pos >= 0)
                {
                    entity->ext.soulTrade.listTop = pos;
                    entity->ext.soulTrade.listRow = FindSlot(entity->ext.soulTrade.listTop, entity->ext.soulTrade.selected.low);
                    return 1;
                }
            }
            else
            {
                entity->ext.soulTrade.listRow = FindSlot(entity->ext.soulTrade.listTop, entity->ext.soulTrade.selected.value);
            }
        }
    }
    return 0;
}

static inline void SoulTrade_SetOffer(s32 val_0, s32 val_1)
{
    (&gEwramData->ownTradePacket)->offeredSoulKind = val_0;
    (&gEwramData->ownTradePacket)->offeredSoul = val_1;
}

static inline void SoulTrade_SetAcknowledge(s32 val_0, s32 val_1)
{
    u8 *soulIds;
    (&gEwramData->ownTradePacket)->acknowledgedSoulKind = val_0;
    soulIds = &gEwramData->ownTradePacket.offeredSoul;
    soulIds[1] = val_1;
}

/* Print the multi-line text at the given cell unless entry is already shown. */
static inline void SoulTrade_PrintLines(struct EwramData_EntityData *entity, s32 entry, u8 *text, s32 col, s32 baseRow)
{
    u8 *script;
    s32 code;
    s32 more;
    s32 pos;

    more = 0;
    pos = -1;
    if (entity->ext.soulTrade.shownText != entry)
    {
        entity->ext.soulTrade.shownText = entry;
        Text12_SetRegion(0U, 1U, 0x20U, 4U);
        Text12_ClearRegion();
        Text12_SetRegion(0U, 1U, 0x1EU, 4U);
        Text12_SetCursor(0, 1);

        do
        {
            script = text;
            script += 2;
            Text12_SetCursor(col, baseRow + more);
            pos = Text12_Print(text, pos + 1);
            code = script[pos];
            more += 1;
            if (code != 6)
            {
                more = 0;
            }
        } while (more != 0);
    }
}

static inline void SoulTrade_DrawTextEntry(struct EwramData_EntityData *menu, s32 entry)
{
    SoulTrade_PrintLines(menu, entry, Text_GetLocalizedEntry(entry), 0, 1);
}

/* Steps of SoulTrade_UpdateSelection. */
enum {
    SOUL_TRADE_SELECT_DRAW_KINDS = 0,
    SOUL_TRADE_SELECT_KIND = 1,
    SOUL_TRADE_SELECT_SOUL = 2,
    SOUL_TRADE_SELECT_CONFIRM = 3,
};

/* Steps of GameModeSoulTradeMenu. */
enum {
    SOUL_TRADE_STAGE_INIT = 0,
    SOUL_TRADE_STAGE_FADE_IN = 1,
    SOUL_TRADE_STAGE_SELECT_SLOT = 3,
    SOUL_TRADE_STAGE_HIDE_SLOTS = 4,
    SOUL_TRADE_STAGE_SHOW_TRADE = 5,
    SOUL_TRADE_STAGE_PREPARE_LINK = 6,
    SOUL_TRADE_STAGE_START_LINK = 7,
    SOUL_TRADE_STAGE_WAIT_LINK = 8,
    SOUL_TRADE_STAGE_CANCEL = 9,
    SOUL_TRADE_STAGE_SELECT_OFFER = 10,
    SOUL_TRADE_STAGE_WAIT_ACCEPT = 12,
    SOUL_TRADE_STAGE_WAIT_PARTNER = 13,
    SOUL_TRADE_STAGE_ACKNOWLEDGE = 14,
    SOUL_TRADE_STAGE_WAIT_ACKNOWLEDGE = 15,
    SOUL_TRADE_STAGE_SHOW_RECEIVED = 16,
    SOUL_TRADE_STAGE_APPLY = 17,
    SOUL_TRADE_STAGE_SHOW_RESULT = 18,
    SOUL_TRADE_STAGE_FINISH = 19,
    SOUL_TRADE_STAGE_LINK_ERROR = 20,
    SOUL_TRADE_STAGE_WAIT_LINK_ERROR = 21,
};

/**
 * @brief Play the cancel sound, return to trade stage 0xA, clear the own offer,
 * send status 2 and delete entity 6.
 */
void SoulTrade_ResetOffers(struct EwramData_EntityData *entity)
{
    PlaySong(SE_MENU_BACK);
    gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SELECT_OFFER;
    gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_DRAW_KINDS;

    SoulTrade_SetOffer(0, 0);

    SoulTrade_ExchangeStatus(2);
    entity->ext.soulTrade.partnerKind = 0;
    entity->ext.soulTrade.partnerSoul = 0;
    entity->ext.soulTrade.ownKind = 0;
    entity->ext.soulTrade.ownSoul = 0;

    EntityDelete(&gEwramData->entityData[6]);
}

u32 sSoulDescriptionTextBases[3] = {
    TEXT_RED_SOUL_DESCRIPTIONS, TEXT_BLUE_SOUL_DESCRIPTIONS, TEXT_YELLOW_SOUL_DESCRIPTIONS
};

/**
 * @brief Reset the offers, reprint the description of the selected soul and
 * continue with the soul list (selection step 2).
 */
void SoulTrade_ReturnToSoulList(struct EwramData_EntityData *entity)
{
    u32 baseEntry;

    baseEntry = sSoulDescriptionTextBases[entity->ext.soulTrade.listKind];
    SoulTrade_ResetOffers(entity);
    SoulTrade_PrintDescription(entity, baseEntry + entity->ext.soulTrade.selected.value);
    gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_SOUL;
    SoulTrade_SetOffer(0, 0);
    Text8_SetRegion(0, 0x12, 0xE, 1);
    Text8_ClearRegion();
}

/**
 * @brief Draw the kind icons of the own and the partner offer.
 */
void SoulTrade_DrawOfferIcons(struct EwramData_EntityData *entity)
{
    entity->posX.split.pixel = 0xF;

    if (entity->ext.soulTrade.ownKind != 0)
    {
        entity->animFrame = entity->ext.soulTrade.ownKind + 0xC;
        entity->posY.split.pixel = 0x38;
        Sprite_Draw(entity);
    }

    if (entity->ext.soulTrade.partnerKind != 0)
    {
        entity->animFrame = entity->ext.soulTrade.partnerKind + 0xC;
        entity->posY.split.pixel = 0x60;
        Sprite_Draw(entity);
    }
}

u32 sSoulNameTextBases[] = {
    TEXT_RED_SOUL_NAMES, TEXT_BLUE_SOUL_NAMES, TEXT_YELLOW_SOUL_NAMES
};

/**
 * @brief Print the names of the own and the partner offered souls when they
 * change; clear the partner line when the partner withdraws.
 */
void SoulTrade_UpdateOfferNames(struct EwramData_EntityData *entity)
{
    s32 theirKind;
    s32 myKind;

    if ((&gEwramData->ownTradePacket)->offeredSoulKind)
    {
        myKind = (&gEwramData->ownTradePacket)->offeredSoulKind;
        if ((entity->ext.soulTrade.ownKind != myKind) || (entity->ext.soulTrade.ownSoul != (&gEwramData->ownTradePacket)->offeredSoul))
        {
            entity->ext.soulTrade.ownKind = myKind;
            entity->ext.soulTrade.ownSoul = (&gEwramData->ownTradePacket)->offeredSoul;
            Text8_SetRegion(0, 0x12, 0xE, 1);
            Text8_ClearRegion();
            Text8_Print((void *)Text_GetLocalizedEntry(sSoulNameTextBases[myKind - 1] + (&gEwramData->ownTradePacket)->offeredSoul), 0);
        }
    }

    if ((&gEwramData->partnerTradePacket)->offeredSoulKind)
    {
        theirKind = (&gEwramData->partnerTradePacket)->offeredSoulKind;
        if ((entity->ext.soulTrade.partnerKind != theirKind) || (entity->ext.soulTrade.partnerSoul != (&gEwramData->partnerTradePacket)->offeredSoul))
        {
            entity->ext.soulTrade.partnerKind = theirKind;
            entity->ext.soulTrade.partnerSoul = (&gEwramData->partnerTradePacket)->offeredSoul;
            Text8_SetRegion(0, 0x13, 0xE, 1);
            Text8_ClearRegion();
            Text8_Print((void *)Text_GetLocalizedEntry(sSoulNameTextBases[theirKind - 1] + (&gEwramData->partnerTradePacket)->offeredSoul), 0);
            entity->ext.soulTrade.partnerShown = 1;
        }
    }
    else if (entity->ext.soulTrade.partnerShown != 0)
    {
        entity->ext.soulTrade.partnerShown = entity->ext.soulTrade.partnerKind = 0;
        Text8_SetRegion(0, 0x13, 0xE, 1);
        Text8_ClearRegion();
    }
}

/**
 * @brief Clear the windows and print the three soul kind entries (texts
 * TEXT_SOUL_KIND_*) and the offer frames.
 */
s32 SoulTrade_DrawKindMenu(struct EwramData_EntityData *entity)
{
    s32 i;

    Text12_SetRegion(0, 1, 0x20, 4);
    Text12_ClearRegion();
    Text12_SetRegion(0, 1, 0x1E, 4);

    HudMap_ZeroTiles(0, 0x11, 0x40);
    Text8_SetRegion(0, 8, 0xE, 8);
    Text8_ClearRegion();

    for (i = 0; i < 8; i++)
    {
        Text8_SetRegion(0, i + 0x8, 0xE, 1);
        Text8_ClearRegion();
        HudMap_ZeroTiles(0x10, i + 4, 0xD);
    }

    for (i = 0; i < 3; i++)
    {
        Text8_SetRegion(0, i + 0x6, 0xE, 1);
        Text8_ClearRegion();
        Text8_Print((void *)Text_GetLocalizedEntry(i + TEXT_SOUL_KIND_RED), 0);
    }

    Text8_SetRegion(0, 0x12, 0xE, 1);
    Text8_ClearRegion();
    HudMap_WriteTilesWide(3, 7, 0xF240, 0xA);

    Text8_SetRegion(0, 0x13, 0xE, 1);
    Text8_ClearRegion();
    HudMap_WriteTilesWide(3, 0xC, 0xF260, 0xA);
}

static inline s32 SoulTrade_FindSoulIndex(s32 soul)
{
    s32 index;

    for (index = 0; index < 0x80; index++)
    {
        if (index[gEwramData->entityScratchBuffer] == soul)
        {
            if (index < 0)
            {
                index = 0;
            }
            return index;
        }
    }
    return -1;
}

/**
 * @brief Choose a soul kind with Up/Down; A opens its soul list when it has
 * tradeable souls (return 1), B cancels (return -1).
 */
s32 SoulTrade_HandleKindMenuInput(struct EwramData_EntityData *entity)
{
    s32 i;
    u8 firstSoul;
    s32 kind;
    struct EwramData *ewram;
    s32 cursorX;
    s32 cursorY;

    if (gEwramData->inputData.repeatedInput & KEY_DOWN)
    {
        PlaySong(SE_MENU_CURSOR);
        entity->ext.soulTrade.listKind += 1;
        if (entity->ext.soulTrade.listKind > 2)
        {
            entity->ext.soulTrade.listKind = 0;
        }
    }
    else if (gEwramData->inputData.repeatedInput & KEY_UP)
    {
        PlaySong(SE_MENU_CURSOR);
        entity->ext.soulTrade.listKind -= 1;
        if (entity->ext.soulTrade.listKind < 0)
        {
            entity->ext.soulTrade.listKind = 2;
        }
    }

    if (gEwramData->inputData.repeatedInput & KEY_A)
    {
        if (SoulTrade_BuildSoulList(entity->ext.soulTrade.listKind) != 0)
        {
            entity->ext.soulTrade.listRow = 0;
            entity->ext.soulTrade.listTop = 0;
            firstSoul = entity->ext.soulTrade.selected.value = gEwramData->entityScratchBuffer[0];
            entity->ext.soulTrade.listRow = SoulTrade_FindSoulIndex(firstSoul);

            SoulTrade_ClearMessageWindow(entity);
            SoulTrade_OpenSoulList(entity);
            PlaySong(SE_MENU_SELECT);
            return 1;
        }
    }
    else if (gEwramData->inputData.repeatedInput & KEY_B)
    {
        PlaySong(SE_MENU_BACK);
        return -1;
    }

    kind = entity->ext.soulTrade.listKind;
    ewram = gEwramData;
    cursorX = 0x7C;
    cursorY = (kind * 8) + 0x24;
    ewram->entityData[3].posX.split.pixel = cursorX;
    ewram->entityData[3].posY.split.pixel = cursorY;

    for (i = 0; i < 3; i++)
    {
        if (entity->ext.soulTrade.listKind != i)
        {
            HudMap_WriteTilesWide(0x10, i + 4, i * 0x20 + 0xE0C0, 0xA);
        }
        else
        {
            HudMap_WriteTilesWide(0x10, i + 4, i * 0x20 + 0xF0C0, 0xA);
        }
    }
    return 0;
}

/**
 * @brief Print the description of the selected soul and draw the soul list.
 */
void SoulTrade_OpenSoulList(struct EwramData_EntityData *entity)
{
    s32 i;
    s32 baseEntry;

    baseEntry = sSoulDescriptionTextBases[entity->ext.soulTrade.listKind];

    SoulTrade_DrawTextEntry(entity, baseEntry + entity->ext.soulTrade.selected.value);

    for (i = 0; i < 8; i++)
    {
        Text8_SetRegion(0, i + 8, 0xE, 1);
        Text8_ClearRegion();
        HudMap_WriteTilesWide(0x10, i + 4, i * 0x20 + 0xF100, 0xA);
    }
    SoulTrade_DrawSoulList(entity->ext.soulTrade.listKind, entity->ext.soulTrade.listRow);
}

/**
 * @brief Draw up to eight soul names with their counts from list row top, with
 * the scroll arrows.
 */
void SoulTrade_DrawSoulList(s32 soulType, s32 first)
{
    s32 row;
    u32 baseEntry;

    row = 0;
    baseEntry = soulType[sSoulNameTextBases];
    if (first > 0)
    {
        HudMap_WriteTilesWide(0x1B, 4, 0xF24D, 1);
    }
    else
    {
        HudMap_ZeroTiles(0x1B, 4, 1);
    }

    for (row; row < 9; row++)
    {
        if ((first + row)[gEwramData->entityScratchBuffer] == 0xFF)
        {
            break;
        }
    }

    if (row == 9)
    {
        HudMap_WriteTilesWide(0x1B, 0xB, 0xF24E, 1);
    }
    else
    {
        HudMap_ZeroTiles(0x1B, 0xB, 1);
    }

    for (row = 0; row < 8; row++)
    {
        if (first[gEwramData->entityScratchBuffer] == 0xFF)
        {
            break;
        }
        Text8_SetRegion(0, row + 8, 0xE, 1);
        Text8_ClearRegion();
        Text8_Print((void *)Text_GetLocalizedEntry(first[gEwramData->entityScratchBuffer] + baseEntry), 0);
        HudMap_PrintNumberAttr(0x1A, row + 4, SoulInventory_GetSoulTotal(soulType, first[gEwramData->entityScratchBuffer]), 1, 0xF200, 0);
        first++;
    }

    for (row; row < 8; row++)
    {
        Text8_SetRegion(0, row + 0x8, 0xE, 1);
        Text8_ClearRegion();
        HudMap_ZeroTiles(0x1A, row + 4, 1);
    }
}

/**
 * @brief Set up the BG0 text layer and window frame and print trade message
 * the description of a main menu choice.
 */
void SoulTrade_SetupMessageWindow(s32 choice)
{
    s32 i;

    DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
    gDisplayRegisters.bgCnt[0] = CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256);
    BgPalette_LoadRange((u8 *)sSaveSelectBgPalette, 4, 2, 0xD);
    BgPalette_LoadRange((u8 *)sSaveSelectBgPalette, 3, 1, 0xF);
    Text_SetTileBuffer(VRAM_BASE + 0x8000);
    Text_SetForegroundColor(1);
    Text_SetBackgroundColor(0);

    switch (gEwramData->gameState.language)
    {
    case LANGUAGE_FRENCH:
        Gfx_CopyResource((u8 *)sLocalizedWindowGfxLanguage2, VRAM_BASE + 0xC000, 0);
        break;

    case LANGUAGE_GERMAN:
        Gfx_CopyResource((u8 *)sLocalizedWindowGfxLanguage3, VRAM_BASE + 0xC000, 0);
        break;

    default:
        Gfx_CopyResource((u8 *)sLocalizedWindowGfx, VRAM_BASE + 0xC000, 0);
        break;
    }

    Text12_SetRegion(0, 1, 0x20, 4);
    Text12_ClearRegion();
    Text12_SetRegion(0, 1, 0x1E, 4);
    Text12_SetCursor(0, 1);

    for (i = 0; i < 4; i++)
    {
        HudMap_WriteTilesWide(3, i + 0xF, i * 0x20 + 0xF020, 0x17);
    }

    Text12_Print(Text_GetLocalizedEntry(choice + TEXT_MAIN_MENU_START), 0);
}

/**
 * @brief Move through the soul list (Up/Down, Left/Right/L/R by eight); A
 * offers the soul (return 1), B goes back (return -1), Select accepts
 * when an offer exists.
 */
s32 SoulTrade_HandleSoulListInput(struct EwramData_EntityData *entity)
{
    s32 scrolled;
    s16 prevSoul;
    u32 baseEntry;
    s32 row;
    struct EwramData *ewram;
    s32 cursorX;
    s32 cursorY;

    baseEntry = sSoulDescriptionTextBases[entity->ext.soulTrade.listKind];
    prevSoul = entity->ext.soulTrade.selected.value;
    scrolled = 0;

    if (gEwramData->inputData.repeatedInput & KEY_DOWN)
    {
        scrolled = SoulTrade_MoveListCursor(entity, 1);
    }
    else if (gEwramData->inputData.repeatedInput & KEY_UP)
    {
        scrolled = SoulTrade_MoveListCursor(entity, -1);
    }
    else if (gEwramData->inputData.repeatedInput & (KEY_RIGHT | KEY_R))
    {
        scrolled = SoulTrade_MoveListCursor(entity, 8);
    }
    else if (gEwramData->inputData.repeatedInput & (KEY_LEFT | KEY_L))
    {
        scrolled = SoulTrade_MoveListCursor(entity, -8);
    }

    if (prevSoul != entity->ext.soulTrade.selected.value)
    {
        PlaySong(SE_MENU_CURSOR);
        SoulTrade_DrawTextEntry(entity, baseEntry + entity->ext.soulTrade.selected.value);
    }
    if (scrolled != 0)
    {
        SoulTrade_DrawSoulList(entity->ext.soulTrade.listKind, entity->ext.soulTrade.listTop);
    }

    row = entity->ext.soulTrade.listRow;
    ewram = gEwramData;
    cursorX = 0x7C;
    cursorY = (row * 8) + 0x24;
    ewram->entityData[3].posX.split.pixel = cursorX;
    ewram->entityData[3].posY.split.pixel = cursorY;

    if (gEwramData->inputData.repeatedInput & KEY_A)
    {
        SoulTrade_SetOffer(entity->ext.soulTrade.listKind + 1, entity->ext.soulTrade.selected.value);
        return 1;
    }
    else if (gEwramData->inputData.repeatedInput & KEY_B)
    {
        SoulTrade_DrawKindMenu(entity);
        PlaySong(SE_MENU_BACK);
        return -1;
    }
    else if ((entity->ext.soulTrade.ownKind != 0) && (gEwramData->inputData.repeatedInput & KEY_SELECT))
    {
        return 1;
    }
    return 0;
}

/**
 * @brief Selection steps: kind menu, soul list, then store both offers and
 * return 1; return -1 when cancelled.
 */
s32 SoulTrade_UpdateSelection(struct EwramData_EntityData *entity)
{
    s32 kindResult;
    s32 listResult;

    switch (gEwramData->gameModeSubStage)
    {
    case SOUL_TRADE_SELECT_DRAW_KINDS:
        SoulTrade_DrawKindMenu(entity);
        gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_KIND;
        break;

    case SOUL_TRADE_SELECT_KIND:
        kindResult = SoulTrade_HandleKindMenuInput(entity);
        if (kindResult != 1)
        {
            if (kindResult == -1)
            {
                return -1;
            }
        }
        else
        {
            gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_SOUL;
        }
        SoulTrade_UpdateOfferNames(entity);
        break;

    case SOUL_TRADE_SELECT_SOUL:
        listResult = SoulTrade_HandleSoulListInput(entity);
        if (listResult == 1)
        {
            gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_CONFIRM;
        }
        else if (listResult == -1)
        {
            entity->ext.soulTrade.ownKind = 0;
            entity->ext.soulTrade.partnerKind = 0;
            gEwramData->gameModeSubStage = SOUL_TRADE_SELECT_KIND;
        }
        SoulTrade_UpdateOfferNames(entity);
        break;

    case SOUL_TRADE_SELECT_CONFIRM:
        SoulTrade_SetOffer(entity->ext.soulTrade.ownKind, entity->ext.soulTrade.ownSoul);
        SoulTrade_SetAcknowledge(entity->ext.soulTrade.partnerKind, entity->ext.soulTrade.partnerSoul);
        PlaySong(SE_MENU_SELECT);
        SoulTrade_UpdateOfferNames(entity);
        return 1;
    }
    return 0;
}

static inline void SoulTrade_ExchangeStatusInline(u8 status)
{
    (&gEwramData->ownTradePacket)->packetTag = 0xD;
    (&gEwramData->ownTradePacket)->handshakeFlags = status;
    Link_QueueSendBytes(&gEwramData->ownTradePacket, 4);
    Link_CopyReceivedBytes(&gEwramData->partnerTradePacket, 4);
}

/**
 * @brief Count frames without the peer's answer (waitCounter, reset when it
 * arrives); returns 0 once six frames have passed without it.
 */
static inline s32 SoulTrade_WaitForPeer(struct EwramData_EntityData *trade, s32 ready)
{
    if (!ready)
    {
        if (trade->ext.soulTrade.waitCounter >= 6)
            return 0;
        trade->ext.soulTrade.waitCounter += 1;
        return 1;
    }
    trade->ext.soulTrade.waitCounter = 0;
    return 1;
}

s32 GameModeSoulTradeMenu(void)
{
    s32 result;
    s32 gfx;
    s32 ready8;
    s32 ready10;
    s32 ready12;
    s32 ready13;
    s32 ready14;
    s32 ready15;
    s32 status;
    s32 i;
    s32 j;
    s32 k;
    struct EwramData_EntityData *saveSelect;
    struct EwramData_EntityData *trade;
    u16 fadeIn;
    u16 fadeOut;
    u32 linked12;
    u32 linked13;
    u32 linked14;
    u32 linked15;
    s32 linked8;
    u32 linked10;
    s32 choice;
    struct EwramData_EntityData *cursor;
    s32 peerReady;

    saveSelect = &gEwramData->entityData[4];
    trade = &gEwramData->entityData[5];
    result = -1;
    gEwramData->softResetSkipOnce = 1;
    switch (gEwramData->gameModeUpdateStage)
    {
    case SOUL_TRADE_STAGE_INIT:
        DMA_FILL_32(3, 0, &gEwramData->ownTradePacket, 4);
        DMA_FILL_32(3, 0, &gEwramData->partnerTradePacket, 4);
        gIwramData.dispCnt = DCNT_BG0 | DCNT_BG1 | DCNT_BG2 | DCNT_BG3 | DCNT_OBJ;
        gDisplayRegisters.bldCnt = BLDCNT_BG2_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL;
        gDisplayRegisters.bldAlpha = 0xA06;
        gDisplayRegisters.bldY = 0x10;
        gEwramData->gameState.bossRushMode = 0;
        SaveSelect_Open(saveSelect);
        BgPalette_StartColorFade(0U, 0U, 0U, 0, 0x10000, 0x10);
        ObjPalette_StartColorFade(0U, 0U, 0U, 0, 0x10000, 0x10);
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_FADE_IN;
        gEwramData->gameModeSubStage = 0;
        break;

    case SOUL_TRADE_STAGE_FADE_IN:
        Entity_UpdateAll();
        status = BgPalette_GetPendingFades();
        if (status == 0)
        {
            ObjPalette_StopColorFade();
            BgPalette_StopColorFade();
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SELECT_SLOT;
            gEwramData->gameModeSubStage = 0;
        }
        break;

    case SOUL_TRADE_STAGE_SELECT_SLOT:
        status = SaveSelect_Update(saveSelect);
        if (status == -1)
        {
            PlaySong(0xF0U);
            EntityDelete(&gEwramData->entityData[3]);
            EntityDelete(&gEwramData->entityData[6]);
            EntityDelete(&gEwramData->entityData[5]);
            SaveSelect_Close(&gEwramData->entityData[4]);
            gDisplayRegisters.bldCnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT;
            gDisplayRegisters.bldY = 0x10;
            result = 1;
        }
        else if (status != 0)
        {
            PlaySong(0xF4U);
            gIwramData.dispCnt &= ~DCNT_BG2;
            gDisplayRegisters.bldCnt = BLDCNT_BG0_FIRST_TARGET_PIXEL | BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_OBJ_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL;
            gDisplayRegisters.bldAlpha = 0x10;
            gEwramData->gameModeTimer = 0;
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_HIDE_SLOTS;
            gEwramData->gameModeSubStage = 0;
        }
        break;

    case SOUL_TRADE_STAGE_HIDE_SLOTS:
        if (gDisplayRegisters.bldAlpha < 0x1000)
        {
            gEwramData->gameModeTimer += 2;
            fadeIn = gEwramData->gameModeTimer;
            gDisplayRegisters.bldAlpha = (fadeIn << 8) | (0x10 - fadeIn);
            if (gEwramData->gameModeTimer >= 0xD)
            {
                saveSelect->state = 0;
            }
        }
        else
        {
            gEwramData->hBlankEffect.requestStop = 1;
            SaveSelect_Close(&gEwramData->entityData[4]);
            gDisplayRegisters.bldCnt = BLDCNT_BG0_FIRST_TARGET_PIXEL | BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_OBJ_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL;
            gIwramData.dispCnt &= ~DCNT_BG2;
            SoulTrade_SetupMessageWindow(0);
            EntityDelete(&gEwramData->entityData[3]);
            EntityDelete(&gEwramData->entityData[6]);
            EntityDelete(trade);
            switch (gEwramData->gameState.language)
            {
            default:
                gfx = ObjGfx_LoadResource((u8 *)sMenuCursorGfx, 0);
                break;
            case LANGUAGE_FRENCH:
                gfx = ObjGfx_LoadResource((u8 *)sMenuCursorGfxLanguage2, 0);
                break;
            case LANGUAGE_GERMAN:
                gfx = ObjGfx_LoadResource((u8 *)sMenuCursorGfxLanguage3, 0);
                break;
            }
            ObjPalette_LoadRange((u8 *)sMainMenuPalette, 6U, 1U, 0xDU);
            Sprite_Attach(trade, (u8 *)sSaveMenuSpriteSheet0, gfx, 0xD);
            trade->updateFunc = SoulTrade_DrawOfferIcons;
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
            CursorSprite_Create(&gEwramData->entityData[3], 0xEU);
            BgMap_Setup(1U, (struct BgMapMetadata *)sSoulTradeMenuBgMap2, 0U, 0U);
            BgMap_Setup(2U, (struct BgMapMetadata *)sSoulTradeMenuBgMap, 0U, 0U);
            gDisplayRegisters.bgCnt[1] = CREATE_BGCNT(0, 29, BGCNT_HIGH_MID_PRIORITY, BGCNT_SIZE_256x256);
            gDisplayRegisters.bgCnt[2] = CREATE_BGCNT(0, 30, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_256x256);
            gDisplayRegisters.bgCnt[3] = CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256);
            Text12_SetRegion(0U, 1U, 0x20U, 4U);
            Text12_ClearRegion();
            Text12_SetRegion(0U, 1U, 0x1EU, 4U);
            Text12_SetCursor(0, 1);
            for (i = 0; i < 4; i++)
            {
                HudMap_WriteTilesWide(3, i + 0xF, i * 0x20 + 0xF020, 0x17);
            }
            SoulTrade_DrawTextEntry(trade, TEXT_LINK_PREPARING);
            gEwramData->gameModeTimer = 0x10;
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SHOW_TRADE;
            gEwramData->gameModeSubStage = 0;
        }
        Entity_UpdateAll();
        break;

    case SOUL_TRADE_STAGE_SHOW_TRADE:
        if (gEwramData->gameModeTimer != 0)
        {
            gEwramData->gameModeTimer -= 2;
            fadeOut = gEwramData->gameModeTimer;
            gDisplayRegisters.bldAlpha = (fadeOut << 8) | (0x10 - fadeOut);
        }
        else
        {
            gIwramData.dispCnt |= DCNT_BG0 | DCNT_BG1 | DCNT_BG2 | DCNT_BG3;
            gDisplayRegisters.bldCnt = BLDCNT_BG2_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL;
            gDisplayRegisters.bldAlpha = 0xA06;
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_PREPARE_LINK;
            gEwramData->gameModeSubStage = 0;
        }
        break;

    case SOUL_TRADE_STAGE_PREPARE_LINK:
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_START_LINK;
        gEwramData->gameModeSubStage = 0;
        break;

    case SOUL_TRADE_STAGE_START_LINK:
        Link_Init();
        Link_Start();
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_WAIT_LINK;
        gEwramData->gameModeSubStage = 0;
        break;

    case SOUL_TRADE_STAGE_WAIT_LINK:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_PREPARING);
        if (gEwramData->inputData.repeatedInput & KEY_B)
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_CANCEL;
            gEwramData->gameModeSubStage = 0;
        }
        else
        {
            SoulTrade_ExchangeStatusInline(0);
            linked8 = 0;
            if (Link_IsConnected() != 0)
            {
                linked8 = (Link_IsPeerActive() != linked8);
            }
            if (linked8 != 0)
            {
                if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
                {
                    ready8 = 0;
                }
                else
                {
                    ready8 = 1;
                }
            }
            else
            {
                ready8 = 0;
            }
            if (ready8 != 0)
            {
                if ((&gEwramData->partnerTradePacket)->handshakeFlags == 0)
                {
                    if (++gEwramData->gameModeSubStage > 4)
                    {
                        if (MultiSioSyncGetId() < 2)
                        {
                            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SELECT_OFFER;
                            gEwramData->gameModeSubStage = 0;
                        }
                        else
                        {
                            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
                            gEwramData->gameModeSubStage = 0;
                        }
                    }
                }
            }
        }
        break;

    case SOUL_TRADE_STAGE_LINK_ERROR:
        EntityDelete(&gEwramData->entityData[3]);
        EntityDelete(&gEwramData->entityData[6]);
        Text8_SetRegion(0U, 8U, 0xEU, 8U);
        Text8_ClearRegion();
        for (j = 0; j < 8; j++)
        {
            Text8_SetRegion(0U, j + 8, 0xE, 1);
            Text8_ClearRegion();
            HudMap_ZeroTiles(0x10, j + 4, 0xD);
        }
        Link_Stop();
        Text12_SetRegion(0U, 1U, 0x20U, 4U);
        Text12_ClearRegion();
        Text12_SetRegion(0U, 1U, 0x1EU, 4U);
        Text12_SetCursor(0, 1);
        for (k = 0; k < 4; k++)
        {
            HudMap_WriteTilesWide(3, k + 0xF, k * 0x20 + 0xF020, 0x17);
        }
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_INTERRUPTED);
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_WAIT_LINK_ERROR;
        gEwramData->gameModeSubStage = 0;
        gEwramData->gameModeTimer = 0;
        /* fallthrough */
    case SOUL_TRADE_STAGE_WAIT_LINK_ERROR:
        if (!(gEwramData->gameModeTimer & 0xF))
        {
            if (gEwramData->gameModeTimer & 0x10)
            {
                HudMap_WriteTilesWide(0x1A, 0x11, 0xF22FU, 1);
                HudMap_WriteTilesWide(0x1A, 0x12, 0xF23FU, 1);
            }
            else
            {
                HudMap_WriteTilesWide(0x1A, 0x11, 0xF22EU, 1);
                HudMap_WriteTilesWide(0x1A, 0x12, 0xF23EU, 1);
            }
        }
        gEwramData->gameModeTimer += 1;
        if (gEwramData->inputData.repeatedInput & (KEY_A | KEY_B))
        {
            gEwramData->gameModeTimer = 0;
            PlaySong(0xF0U);
            EntityDelete(&gEwramData->entityData[5]);
            SaveSelect_Close(&gEwramData->entityData[4]);
            gDisplayRegisters.bldCnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT;
            gDisplayRegisters.bldY = 0x10;
            result = 1;
        }
        break;

    case SOUL_TRADE_STAGE_CANCEL:
        Link_Stop();
        PlaySong(0xF0U);
        EntityDelete(&gEwramData->entityData[3]);
        EntityDelete(&gEwramData->entityData[6]);
        EntityDelete(&gEwramData->entityData[5]);
        gDisplayRegisters.bldCnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT;
        gDisplayRegisters.bldY = 0x10;
        result = 1;
        break;

    case SOUL_TRADE_STAGE_SELECT_OFFER:
        status = SoulTrade_UpdateSelection(trade);
        SoulTrade_ExchangeStatusInline(0);
        linked10 = 0;
        if (Link_IsConnected() != 0)
        {
            linked10 = (Link_IsPeerActive() != linked10);
        }
        if (linked10 != 0)
        {
            if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
            {
                ready10 = 0;
            }
            else
            {
                ready10 = 1;
            }
        }
        else
        {
            ready10 = 0;
        }

        if (!SoulTrade_WaitForPeer(trade, ready10))
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
            gEwramData->gameModeSubStage = 0;
            break;
        }
        if (status == -1)
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_CANCEL;
            gEwramData->gameModeSubStage = 0;
        }
        else if (status != 0)
        {
            CursorSprite_Create(&gEwramData->entityData[6], 0xEU);
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_WAIT_ACCEPT;
            gEwramData->gameModeSubStage = 0;
        }
        Entity_UpdateAll();
        break;

    case SOUL_TRADE_STAGE_WAIT_ACCEPT:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_CONFIRM);
        SoulTrade_UpdateOfferNames(trade);
        SoulTrade_ExchangeStatusInline(0);
        linked12 = 0;
        if (Link_IsConnected() != 0)
        {
            linked12 = (Link_IsPeerActive() != linked12);
        }
        if (linked12 != 0)
        {
            if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
            {
                ready12 = 0;
            }
            else
            {
                ready12 = 1;
            }
        }
        else
        {
            ready12 = 0;
        }

        if (!SoulTrade_WaitForPeer(trade, ready12))
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
            gEwramData->gameModeSubStage = 0;
            break;
        }
        Entity_UpdateAll();
        if (gEwramData->inputData.repeatedInput & (KEY_LEFT | KEY_RIGHT))
        {
            PlaySong(0xF1U);
            gEwramData->gameModeSubStage ^= 1;
        }

        choice = gEwramData->gameModeSubStage;
        cursor = &gEwramData->entityData[6];
        Entity_SetScreenPos(cursor, choice * 0x3C + 0x50, 0x8E);

        if (gEwramData->inputData.repeatedInput & KEY_A)
        {
            if (gEwramData->gameModeSubStage == 0)
            {
                EntityDelete(cursor);
                gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_WAIT_PARTNER;
                gEwramData->gameModeSubStage = 0;
            }
            else
            {
                SoulTrade_ReturnToSoulList(trade);
            }
        }
        else if (gEwramData->inputData.repeatedInput & KEY_B)
        {
            SoulTrade_ReturnToSoulList(trade);
        }
        break;

    case SOUL_TRADE_STAGE_WAIT_PARTNER:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_PREPARING);
        Entity_UpdateAll();
        if (gEwramData->inputData.repeatedInput & KEY_B)
        {
            SoulTrade_ResetOffers(trade);
        }
        else
        {
            SoulTrade_SetOffer(trade->ext.soulTrade.ownKind, trade->ext.soulTrade.ownSoul);
            SoulTrade_SetAcknowledge(trade->ext.soulTrade.partnerKind, trade->ext.soulTrade.partnerSoul);
            SoulTrade_ExchangeStatusInline(1);
            linked13 = 0;
            if (Link_IsConnected() != 0)
            {
                linked13 = Link_IsPeerActive() != linked13;
            }
            if (linked13 != 0)
            {
                if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
                {
                    ready13 = 0;
                }
                else
                {
                    ready13 = 1;
                }
            }
            else
            {
                ready13 = 0;
            }

            if (ready13 == 0)
            {
                if (trade->ext.soulTrade.waitCounter < 6)
                {
                    trade->ext.soulTrade.waitCounter += 1;
                    linked13 = 2;
                }
                else
                {
                    status = 0;
                    gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
                    gEwramData->gameModeSubStage = status;
                    break;
                }
            }
            else
            {
                trade->ext.soulTrade.waitCounter = 0;
                linked13 = 1;
            }

            if (linked13 == 1)
            {
                SoulTrade_UpdateOfferNames(trade);
            }
            if ((&gEwramData->partnerTradePacket)->handshakeFlags & 1)
            {
                gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_ACKNOWLEDGE;
                gEwramData->gameModeSubStage = 0;
                trade->ext.soulTrade.waitCounter = 0;
            }
        }
        break;

    case SOUL_TRADE_STAGE_ACKNOWLEDGE:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_TRANSMITTING);
        gEwramData->gameModeSubStage += 1;
        if (gEwramData->gameModeSubStage > 0x10)
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
            gEwramData->gameModeSubStage = 0;
        }
        else
        {
            SoulTrade_SetOffer(trade->ext.soulTrade.ownKind, trade->ext.soulTrade.ownSoul);
            SoulTrade_SetAcknowledge(trade->ext.soulTrade.partnerKind, trade->ext.soulTrade.partnerSoul);
            SoulTrade_ExchangeStatusInline(1);
            linked14 = 0;
            if (Link_IsConnected() != 0)
            {
                linked14 = Link_IsPeerActive() != linked14;
            }
            if (linked14 != 0)
            {
                if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
                {
                    ready14 = 0;
                }
                else
                {
                    ready14 = 1;
                }
            }
            else
            {
                ready14 = 0;
            }

            if (ready14 == 0)
            {
                if (trade->ext.soulTrade.waitCounter <= 5)
                {
                    trade->ext.soulTrade.waitCounter += 1;
                    status = 2;
                }
                else
                {
                    status = 0;
                    gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
                    gEwramData->gameModeSubStage = status;
                    break;
                }
            }
            else
            {
                trade->ext.soulTrade.waitCounter = 0;
                status = 1;
            }

            if (status == 1)
            {
                peerReady = (u8)((&gEwramData->partnerTradePacket)->handshakeFlags & status);
                if (!peerReady)
                {
                    gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
                    gEwramData->gameModeSubStage = peerReady;
                }
                else if ((trade->ext.soulTrade.listKind + 1) != (&gEwramData->partnerTradePacket)->acknowledgedSoulKind)
                {
                }
                else if (trade->ext.soulTrade.selected.value != (&gEwramData->partnerTradePacket)->acknowledgedSoul)
                {
                }
                else if (MultiSioSyncGetId() == 1)
                {
                    if ((&gEwramData->partnerTradePacket)->handshakeFlags & 4)
                    {
                        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SHOW_RECEIVED;
                        gEwramData->gameModeSubStage = 0;
                    }
                }
                else
                {
                    if (!MultiSioSyncGetId())
                    {
                        if (++trade->ext.soulTrade.syncCount > 4)
                        {
                            trade->ext.soulTrade.waitCounter = 0;
                            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_WAIT_ACKNOWLEDGE;
                            gEwramData->gameModeSubStage = 0;
                        }
                    }
                }
            }
        }
        break;

    case SOUL_TRADE_STAGE_WAIT_ACKNOWLEDGE:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_TRANSMITTING);
        SoulTrade_SetOffer(trade->ext.soulTrade.ownKind, trade->ext.soulTrade.ownSoul);
        SoulTrade_SetAcknowledge(trade->ext.soulTrade.partnerKind, trade->ext.soulTrade.partnerSoul);
        SoulTrade_ExchangeStatusInline(5);
        linked15 = 0;
        if (Link_IsConnected() != 0)
        {
            linked15 = Link_IsPeerActive() != linked15;
        }
        if (linked15 != 0)
        {
            if ((&gEwramData->partnerTradePacket)->packetTag != 0xD)
            {
                ready15 = 0;
            }
            else
            {
                ready15 = 1;
            }
        }
        else
        {
            ready15 = 0;
        }

        if (!SoulTrade_WaitForPeer(trade, ready15))
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_LINK_ERROR;
            gEwramData->gameModeSubStage = 0;
            break;
        }
        if (++gEwramData->gameModeSubStage > 0x10)
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SHOW_RECEIVED;
            gEwramData->gameModeSubStage = 0;
        }
        break;

    case SOUL_TRADE_STAGE_SHOW_RECEIVED:
        if (trade->ext.soulTrade.partnerKind != 0)
        {
            SoulTrade_DrawTextEntry(trade, sSoulDescriptionTextBases[trade->ext.soulTrade.partnerKind - 1] + trade->ext.soulTrade.partnerSoul);
        }
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_APPLY;
        gEwramData->gameModeSubStage = 0;
        break;

    case SOUL_TRADE_STAGE_APPLY:
        if (trade->ext.soulTrade.partnerKind != 0)
        {
            SoulInventory_AddAmountToSoulTotal(trade->ext.soulTrade.partnerKind - 1, trade->ext.soulTrade.partnerSoul, 1);
            SaveData_SaveSlotToSram(gEwramData->gameState.currentSaveSlot);
        }
        if (trade->ext.soulTrade.ownKind != 0)
        {
            SaveData_GiveAwaySoul(gEwramData->gameState.currentSaveSlot, trade->ext.soulTrade.ownKind - 1, trade->ext.soulTrade.ownSoul);
        }
        else
        {
            SaveData_SaveSlotToSram(gEwramData->gameState.currentSaveSlot);
        }
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SHOW_RESULT;
        gEwramData->gameModeSubStage = 0;
        break;

    case SOUL_TRADE_STAGE_SHOW_RESULT:
        SoulTrade_DrawTextEntry(trade, TEXT_LINK_TRADE_COMPLETED);
        if (gEwramData->gameModeSubStage++ > 0x2F)
        {
            gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_FINISH;
            gEwramData->gameModeSubStage = 0;
        }
        break;

    case SOUL_TRADE_STAGE_FINISH:
        trade->ext.soulTrade.ownKind = 0;
        trade->ext.soulTrade.partnerKind = 0;
        SoulTrade_SetOffer(0, 0);
        gDisplayRegisters.bldCnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT | BLDCNT_SCREEN_SECOND_TARGET;
        SaveSelect_Open(saveSelect);
        EntityDelete(&gEwramData->entityData[3]);
        EntityDelete(&gEwramData->entityData[6]);
        gEwramData->gameModeTimer = 0;
        Link_Stop();
        gEwramData->gameModeUpdateStage = SOUL_TRADE_STAGE_SELECT_SLOT;
        gEwramData->gameModeSubStage = 0;
        break;
    }
    return result;
}

/**
 * @brief Clear the message window and redraw its frame.
 */
void SoulTrade_ClearMessageWindow(struct EwramData_EntityData *entity)
{
    s32 i;

    Text12_SetRegion(0U, 1U, 0x20U, 4U);
    Text12_ClearRegion();

    Text12_SetRegion(0U, 1U, 0x1EU, 4U);
    Text12_SetCursor(0U, 1U);

    for (i = 0; i < 4; i++)
    {
        HudMap_WriteTilesWide(3, i + 0xF, i * 0x20 + 0xF020, 0x17);
    }
}

/**
 * @brief Print the multi-line text id in the message window unless it is
 * already shown.
 */
void SoulTrade_PrintDescription(struct EwramData_EntityData *entity, s32 entry)
{
    SoulTrade_PrintLines(entity, entry, Text_GetLocalizedEntry(entry), 0, 1);
}

/**
 * @brief Set the own trade status byte, queue the 4-byte trade record for
 * sending and copy the partner record.
 */
void SoulTrade_ExchangeStatus(u8 status)
{
    /* Same code as SoulTrade_ExchangeStatusInline. */
    (&gEwramData->ownTradePacket)->packetTag = 0xD;
    (&gEwramData->ownTradePacket)->handshakeFlags = status;
    Link_QueueSendBytes(&gEwramData->ownTradePacket, 4);
    Link_CopyReceivedBytes(&gEwramData->partnerTradePacket, 4);
}
