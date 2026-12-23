#ifndef ITEM_CATEGORIES_CONSTANTS_H
#define ITEM_CATEGORIES_CONSTANTS_H

/*
 * Item categories as used by Item_GetInfo and the shop: the category selects
 * the record table, the index is relative to that table.
 */
#define ITEM_CATEGORY_MANA       0 /* kind of a collected pickup only: mana, the index is the amount in percent */
#define ITEM_CATEGORY_GOLD       1 /* Pickup_CreateItem only: gold, the index selects sGoldDrops */
#define ITEM_CATEGORY_CONSUMABLE 2 /* sConsumableInfo */
#define ITEM_CATEGORY_WEAPON     3 /* sWeaponInfo */
#define ITEM_CATEGORY_ARMOR      4 /* sArmorInfo */
#define ITEM_CATEGORY_BY_ITEM_ID 0xFF /* Pickup_CreateItem only: the index is ITEM_ID_* + 1 */

/* Index of ITEM_CATEGORY_MANA: Pickup_CreateMana. */
#define MANA_DROP_SMALL 0
#define MANA_DROP_LARGE 1

/* Index of ITEM_CATEGORY_GOLD: sGoldDrops, named after the amount. */
#define GOLD_DROP_1    0
#define GOLD_DROP_10   1
#define GOLD_DROP_50   2
#define GOLD_DROP_100  3
#define GOLD_DROP_500  4
#define GOLD_DROP_1000 5
#define GOLD_DROP_2000 6

#endif
