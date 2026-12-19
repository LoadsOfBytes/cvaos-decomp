/*
 * Generated from the ROM: sWarpRoomEntries
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"
#include "doors.h"

extern u8 sCorridor01[];
extern u8 sDanceHall17[];
extern u8 sQuarters21[];
extern u8 sTopFloor25[];
extern u8 sClockTower16[];
extern u8 sChapel12[];
extern u8 sReservoir40[];
extern u8 sArena22[];

const struct WarpRoomEntry sWarpRoomEntries[] = {
    { .mapX = 2, .mapY = 0x14, .roomDefinition = sCorridor01 },
    { .mapX = 4, .mapY = 0xF, .roomDefinition = sDanceHall17 },
    { .mapX = 0x11, .mapY = 0xC, .roomDefinition = sQuarters21 },
    { .mapX = 0x1F, .mapY = 0xB, .roomDefinition = sTopFloor25 },
    { .mapX = 0x27, .mapY = 0xF, .roomDefinition = sClockTower16 },
    { .mapX = 0x2A, .mapY = 0x12, .roomDefinition = sChapel12 },
    { .mapX = 0x18, .mapY = 0x1D, .roomDefinition = sReservoir40 },
    { .mapX = 0xB, .mapY = 0x1C, .roomDefinition = sArena22 },
    { 0 },
};

