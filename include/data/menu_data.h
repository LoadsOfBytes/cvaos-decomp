#ifndef DATA_MENU_DATA_H
#define DATA_MENU_DATA_H

/* Menu and game mode tables: button config, bestiary, shop, title and save screens (src/menu/, src/mode/). */

#include "types.h"
#include "structs/ewram.h"

struct BestiaryUnusedWords {
    s32 values[4]; /* copied by BestiaryMenu_DrawList, never read */
};

struct BestiaryAttributeIcon {
    s32 tileColumn; // low four bits of the tile coordinate
    s32 tileRow; // row in the 16-column tile layout
};

struct ShopStockEntry {
    u8 type;
    u8 id;
    u8 pad_2[2];
};

struct ShopList {
    u8 count;
    u8 items[1];
};

struct WindowGfx {
    void *tiles;
    u8 *palette;
    void *layer;
};

extern const s32 sHudMapTiles[3];
extern const s32 sHudMapPalettes[3];
extern const struct BestiaryUnusedWords sBestiaryUnusedWords;
extern struct BgMapMetadata *const sPauseMenuBgMaps[];
/* Cursor frames indexed by the four ext.menu.pageButtons entries (ButtonConfigMenu_DrawCursor). */
extern const u8 sButtonConfigCursorFrames[];
extern const u16 sButtonConfigButtons[];
extern const u8 sButtonConfigDefaultChoices[4];
extern const u8 sButtonConfigChoiceSlots[4];
extern const struct BestiaryAttributeIcon sBestiaryAttributeIcons[];
extern const struct ShopStockEntry sShopStock[];
extern struct ShopList *const sShopLists[];
extern struct WindowGfx sTextWindowGfx[];
// Not const: the original code reloads it after stores (agbcc CSEs const reads).
extern u8 sTextWindowScrollOffsets[];
typedef s32 (*MenuPageFunc)(struct Entity *ent);
extern const MenuPageFunc sPauseMenuPageOpenFuncs[];
extern const MenuPageFunc sPauseMenuPageUpdateFuncs[];

#endif /* DATA_MENU_DATA_H */
