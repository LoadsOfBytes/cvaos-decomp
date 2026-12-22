#ifndef EQUIPMENT_CONSTANTS_H
#define EQUIPMENT_CONSTANTS_H

#include "constants/item_ids.h"

/* Equipment kinds of Player_EquipItem, Player_GetEquippedItem and EquipmentList_WriteValue. */
#define EQUIP_KIND_ARMOR     0
#define EQUIP_KIND_ACCESSORY 1
#define EQUIP_KIND_WEAPON    2

/* Value of equippedWeapon / equippedArmor / equippedAccessory when the slot is empty. */
#define EQUIP_NONE 0xFF

/*
 * Equipped items are stored as an index into sWeaponInfo (weapons) or
 * sArmorInfo (armor and accessories), not as the global item id.
 */
#define WEAPON_INDEX(itemId) ((itemId) - ITEM_ID_FIRST_WEAPON)
#define ARMOR_INDEX(itemId)  ((itemId) - ITEM_ID_FIRST_ARMOR)

#endif /* EQUIPMENT_CONSTANTS_H */
