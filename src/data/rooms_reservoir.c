/*
 * Underground Reservoir (AREA_RESERVOIR): the rooms of sReservoirRooms and their entity lists.
 * Room names: sReservoirNN = room NN of the Underground Reservoir.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0851a518-0x0851e42c). Zero fields are left out.
 */
#include "types.h"
#include "structs/ewram.h"
#include "data/rooms.h"
#include "constants/enemy_ids.h"
#include "constants/areas.h"
#include "constants/item_categories.h"
#include "constants/equipment.h"
#include "constants/item_ids.h"
#include "constants/room_entities.h"
#include "constants/soul_types.h"
#include "constants/bg_scroll_modes.h"
#include "constants/room_display.h"
#include "constants/soul_ids.h"
#include "constants/bg_palette_cycles.h"
#include "constants/event_scenes.h"
#include "constants/game_state_flags.h"
#include "constants/game_flags.h"

extern struct RoomBgDimensions sRoomBgMap_0814213C;
extern struct RoomBgDimensions sRoomBgMap_0814224C;
extern struct RoomBgDimensions sRoomBgMap_0814275C;
extern struct RoomBgDimensions sRoomBgMap_08142C6C;
extern struct RoomBgDimensions sRoomBgMap_0814307C;
extern struct RoomBgDimensions sRoomBgMap_0814318C;
extern struct RoomBgDimensions sRoomBgMap_0814329C;
extern struct RoomBgDimensions sRoomBgMap_0814332C;
extern struct RoomBgDimensions sRoomBgMap_081433BC;
extern struct RoomBgDimensions sRoomBgMap_081434CC;
extern struct RoomBgDimensions sRoomBgMap_081435DC;
extern struct RoomBgDimensions sRoomBgMap_081436EC;
extern struct RoomBgDimensions sRoomBgMap_081438FC;
extern struct RoomBgDimensions sRoomBgMap_08143B0C;
extern struct RoomBgDimensions sRoomBgMap_08143D1C;
extern struct RoomBgDimensions sRoomBgMap_08143DAC;
extern struct RoomBgDimensions sRoomBgMap_08143E3C;
extern struct RoomBgDimensions sRoomBgMap_08143ECC;
extern struct RoomBgDimensions sRoomBgMap_08143F5C;
extern struct RoomBgDimensions sRoomBgMap_08143FEC;
extern struct RoomBgDimensions sRoomBgMap_0814407C;
extern struct RoomBgDimensions sRoomBgMap_0814410C;
extern struct RoomBgDimensions sRoomBgMap_0814419C;
extern struct RoomBgDimensions sRoomBgMap_0814422C;
extern struct RoomBgDimensions sRoomBgMap_081442BC;
extern struct RoomBgDimensions sRoomBgMap_0814434C;
extern struct RoomBgDimensions sRoomBgMap_081443DC;
extern struct RoomBgDimensions sRoomBgMap_081445EC;
extern struct RoomBgDimensions sRoomBgMap_081446FC;
extern struct RoomBgDimensions sRoomBgMap_0814480C;
extern struct RoomBgDimensions sRoomBgMap_08144B9C;
extern struct RoomBgDimensions sRoomBgMap_08144CAC;
extern struct RoomBgDimensions sRoomBgMap_08144EBC;
extern struct RoomBgDimensions sRoomBgMap_081452CC;
extern struct RoomBgDimensions sRoomBgMap_081456DC;
extern struct RoomBgDimensions sRoomBgMap_081459EC;
extern struct RoomBgDimensions sRoomBgMap_08145AFC;
extern struct RoomBgDimensions sRoomBgMap_08145C0C;
extern struct RoomBgDimensions sRoomBgMap_0814611C;
extern struct RoomBgDimensions sRoomBgMap_0814662C;
extern struct RoomBgDimensions sRoomBgMap_08146B3C;
extern struct RoomBgDimensions sRoomBgMap_08146BCC;
extern struct RoomBgDimensions sRoomBgMap_08146C5C;
extern struct RoomBgDimensions sRoomBgMap_08146CEC;
extern struct RoomBgDimensions sRoomBgMap_08146EFC;
extern struct RoomBgDimensions sRoomBgMap_0814710C;
extern struct RoomBgDimensions sRoomBgMap_0814789C;
extern struct RoomBgDimensions sRoomBgMap_0814802C;
extern struct RoomBgDimensions sRoomBgMap_081487BC;
extern struct RoomBgDimensions sRoomBgMap_081488CC;
extern struct RoomBgDimensions sRoomBgMap_081489DC;
extern struct RoomBgDimensions sRoomBgMap_08148CEC;
extern struct RoomBgDimensions sRoomBgMap_08148FFC;
extern struct RoomBgDimensions sRoomBgMap_0814910C;
extern struct RoomBgDimensions sRoomBgMap_0814929C;
extern struct RoomBgDimensions sRoomBgMap_0814942C;
extern struct RoomBgDimensions sRoomBgMap_081495BC;
extern struct RoomBgDimensions sRoomBgMap_0814974C;
extern struct RoomBgDimensions sRoomBgMap_081498DC;
extern struct RoomBgDimensions sRoomBgMap_08149A6C;
extern struct RoomBgDimensions sRoomBgMap_08149AFC;
extern struct RoomBgDimensions sRoomBgMap_08149B8C;
extern struct RoomBgDimensions sRoomBgMap_08149C9C;
extern struct RoomBgDimensions sRoomBgMap_08149DAC;
extern struct RoomBgDimensions sRoomBgMap_08149E3C;
extern struct RoomBgDimensions sRoomBgMap_08149ECC;
extern struct RoomBgDimensions sRoomBgMap_0814A2DC;
extern struct RoomBgDimensions sRoomBgMap_0814A6EC;
extern struct RoomBgDimensions sRoomBgMap_0814A8FC;
extern struct RoomBgDimensions sRoomBgMap_0814A98C;
extern struct RoomBgDimensions sRoomBgMap_0814AA1C;
extern struct RoomBgDimensions sRoomBgMap_0814AAAC;
extern struct RoomBgDimensions sRoomBgMap_0814AB3C;
extern struct RoomBgDimensions sRoomBgMap_0814ABCC;
extern struct RoomBgDimensions sRoomBgMap_0814ACDC;
extern struct RoomBgDimensions sRoomBgMap_0814AD6C;
extern struct RoomBgDimensions sRoomBgMap_0814B1FC;
extern struct RoomBgDimensions sRoomBgMap_0814B68C;
extern struct RoomBgDimensions sRoomBgMap_0814B89C;
extern struct RoomBgDimensions sRoomBgMap_0814B9AC;
extern struct RoomBgDimensions sRoomBgMap_0814BABC;
extern struct RoomBgDimensions sRoomBgMap_0814BB4C;
extern struct RoomBgDimensions sRoomBgMap_0814BC5C;
extern struct RoomBgDimensions sRoomBgMap_0814BD6C;
extern struct RoomBgDimensions sRoomBgMap_0814BDFC;
extern struct RoomBgDimensions sRoomBgMap_0814BE8C;
extern struct RoomBgDimensions sRoomBgMap_0814BF1C;
extern struct RoomBgDimensions sRoomBgMap_0814C42C;
extern struct RoomBgDimensions sRoomBgMap_0814C93C;
extern struct RoomBgDimensions sRoomBgMap_0814CA4C;
extern struct RoomBgDimensions sRoomBgMap_0814CC5C;
extern struct RoomBgDimensions sRoomBgMap_0814CE6C;
extern struct RoomBgDimensions sRoomBgMap_0814CF7C;
extern struct RoomBgDimensions sRoomBgMap_0814D08C;
extern struct RoomBgDimensions sRoomBgMap_0814D11C;
extern struct RoomBgDimensions sRoomBgMap_0814D1AC;
extern struct RoomBgDimensions sRoomBgMap_0814D3BC;
extern struct RoomBgDimensions sRoomBgMap_0814D44C;
extern struct RoomBgDimensions sRoomBgMap_0814D4DC;
extern struct RoomBgDimensions sRoomBgMap_0814D56C;
extern struct RoomBgDimensions sRoomBgMap_0814D77C;
extern struct RoomBgDimensions sRoomBgMap_0814D88C;
extern struct RoomBgDimensions sRoomBgMap_0814D99C;
extern struct RoomBgDimensions sRoomBgMap_0814DAAC;
extern struct RoomBgDimensions sRoomBgMap_0814DBBC;
extern struct RoomBgDimensions sRoomBgMap_0814DECC;
extern struct RoomBgDimensions sRoomBgMap_0814E1DC;
extern struct RoomBgDimensions sRoomBgMap_0814E2EC;
extern struct RoomBgDimensions sRoomBgMap_0814E37C;
extern struct RoomBgDimensions sRoomBgMap_0814E40C;
extern struct RoomBgDimensions sRoomBgMap_0814E61C;
extern struct RoomBgDimensions sRoomBgMap_0814E82C;
extern struct RoomBgDimensions sRoomBgMap_0814E93C;
extern struct RoomBgDimensions sRoomBgMap_0814EA4C;
extern struct RoomBgDimensions sRoomBgMap_0814EB5C;
extern struct RoomBgDimensions sRoomBgMap_0814EBEC;
extern struct RoomBgDimensions sRoomBgMap_0814EC7C;
extern struct RoomBgDimensions sRoomBgMap_0814ED0C;
extern struct RoomBgDimensions sRoomBgMap_0814ED9C;
extern struct RoomBgDimensions sRoomBgMap_0814EE2C;
extern struct RoomBgDimensions sRoomBgMap_0814EEBC;
extern struct RoomBgDimensions sRoomBgMap_0814EFCC;
extern struct RoomBgDimensions sRoomBgMap_0814F0DC;
extern struct RoomBgDimensions sRoomBgMap_0814F2EC;
extern struct RoomBgDimensions sRoomBgMap_0814F4FC;
extern struct RoomBgDimensions sRoomBgMap_0814F70C;
extern struct RoomBgDimensions sRoomBgMap_0814F91C;
extern struct RoomBgDimensions sRoomBgMap_0814F9AC;
extern struct RoomBgDimensions sRoomBgMap_0815D17C;
extern struct RoomBgDimensions sRoomBgMap_0815D20C;
extern struct RoomBgDimensions sRoomBgMap_0815D29C;
extern struct RoomBgDimensions sRoomBgMap_0815D32C;
extern struct RoomBgDimensions sRoomBgMap_0815D3BC;
extern struct RoomBgDimensions sRoomBgMap_0815D44C;
extern struct RoomBgDimensions sRoomBgMap_0815D4DC;
extern struct RoomBgDimensions sRoomBgMap_0815D56C;
extern struct RoomBgDimensions sRoomBgMap_0815D5FC;
extern struct RoomDefinition sArena20;
extern struct RoomDefinition sCorridor04;
extern struct RoomDefinition sCorridor28;
extern struct RoomDefinition sForbidden07;
extern struct RoomDefinition sReservoir00;
extern struct RoomDefinition sReservoir01;
extern struct RoomDefinition sReservoir02;
extern struct RoomDefinition sReservoir03;
extern struct RoomDefinition sReservoir04;
extern struct RoomDefinition sReservoir05;
extern struct RoomDefinition sReservoir06;
extern struct RoomDefinition sReservoir07;
extern struct RoomDefinition sReservoir08;
extern struct RoomDefinition sReservoir09;
extern struct RoomDefinition sReservoir10;
extern struct RoomDefinition sReservoir11;
extern struct RoomDefinition sReservoir12;
extern struct RoomDefinition sReservoir13;
extern struct RoomDefinition sReservoir14;
extern struct RoomDefinition sReservoir15;
extern struct RoomDefinition sReservoir16;
extern struct RoomDefinition sReservoir17;
extern struct RoomDefinition sReservoir18;
extern struct RoomDefinition sReservoir19;
extern struct RoomDefinition sReservoir20;
extern struct RoomDefinition sReservoir21;
extern struct RoomDefinition sReservoir22;
extern struct RoomDefinition sReservoir23;
extern struct RoomDefinition sReservoir24;
extern struct RoomDefinition sReservoir25;
extern struct RoomDefinition sReservoir26;
extern struct RoomDefinition sReservoir27;
extern struct RoomDefinition sReservoir28;
extern struct RoomDefinition sReservoir29;
extern struct RoomDefinition sReservoir30;
extern struct RoomDefinition sReservoir31;
extern struct RoomDefinition sReservoir32;
extern struct RoomDefinition sReservoir33;
extern struct RoomDefinition sReservoir34;
extern struct RoomDefinition sReservoir35;
extern struct RoomDefinition sReservoir36;
extern struct RoomDefinition sReservoir37;
extern struct RoomDefinition sReservoir38;
extern struct RoomDefinition sReservoir39;
extern struct RoomDefinition sReservoir40;
extern struct RoomDefinition sReservoir41;
extern struct RoomDefinition sReservoir42;
extern struct RoomDefinition sReservoir43;
extern struct RoomDefinition sReservoir44;
extern struct RoomDefinition sReservoir45;
extern struct RoomDefinition sReservoir46;
extern struct RoomDefinition sReservoir47;
extern struct RoomDefinition sReservoir48;
extern struct RoomDefinition sReservoir49;
extern struct RoomDefinition sReservoir50;
extern struct RoomDefinition sReservoir51;
extern struct RoomDefinition sReservoir52;
extern struct RoomDefinition sReservoir53;
extern struct RoomDefinition sReservoir54;
extern struct RoomDefinition sReservoir55;
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sReservoir00Entities[];
extern struct RoomEntityRecord sReservoir01Entities[];
extern struct RoomEntityRecord sReservoir02Entities[];
extern struct RoomEntityRecord sReservoir03Entities[];
extern struct RoomEntityRecord sReservoir04Entities[];
extern struct RoomEntityRecord sReservoir05Entities[];
extern struct RoomEntityRecord sReservoir06Entities[];
extern struct RoomEntityRecord sReservoir07Entities[];
extern struct RoomEntityRecord sReservoir08Entities[];
extern struct RoomEntityRecord sReservoir09Entities[];
extern struct RoomEntityRecord sReservoir10Entities[];
extern struct RoomEntityRecord sReservoir11Entities[];
extern struct RoomEntityRecord sReservoir12Entities[];
extern struct RoomEntityRecord sReservoir13Entities[];
extern struct RoomEntityRecord sReservoir14Entities[];
extern struct RoomEntityRecord sReservoir15Entities[];
extern struct RoomEntityRecord sReservoir16Entities[];
extern struct RoomEntityRecord sReservoir17Entities[];
extern struct RoomEntityRecord sReservoir18Entities[];
extern struct RoomEntityRecord sReservoir19Entities[];
extern struct RoomEntityRecord sReservoir20Entities[];
extern struct RoomEntityRecord sReservoir21Entities[];
extern struct RoomEntityRecord sReservoir22Entities[];
extern struct RoomEntityRecord sReservoir23Entities[];
extern struct RoomEntityRecord sReservoir24Entities[];
extern struct RoomEntityRecord sReservoir25Entities[];
extern struct RoomEntityRecord sReservoir26Entities[];
extern struct RoomEntityRecord sReservoir27Entities[];
extern struct RoomEntityRecord sReservoir28Entities[];
extern struct RoomEntityRecord sReservoir29Entities[];
extern struct RoomEntityRecord sReservoir30Entities[];
extern struct RoomEntityRecord sReservoir31Entities[];
extern struct RoomEntityRecord sReservoir32Entities[];
extern struct RoomEntityRecord sReservoir33Entities[];
extern struct RoomEntityRecord sReservoir34Entities[];
extern struct RoomEntityRecord sReservoir35Entities[];
extern struct RoomEntityRecord sReservoir36Entities[];
extern struct RoomEntityRecord sReservoir37Entities[];
extern struct RoomEntityRecord sReservoir38Entities[];
extern struct RoomEntityRecord sReservoir42Entities[];
extern struct RoomEntityRecord sReservoir43Entities[];
extern struct RoomEntityRecord sReservoir44Entities[];
extern struct RoomEntityRecord sReservoir45Entities[];
extern struct RoomEntityRecord sReservoir46Entities[];
extern struct RoomEntityRecord sReservoir47Entities[];
extern struct RoomEntityRecord sReservoir49Entities[];
extern struct RoomEntityRecord sReservoir50Entities[];
extern struct RoomEntityRecord sReservoir51Entities[];
extern struct RoomEntityRecord sReservoir52Entities[];
extern struct RoomEntityRecord sReservoir53Entities[];
extern struct RoomEntityRecord sReservoir54Entities[];
extern struct RoomEntityRecord sReservoir55Entities[];
extern u32 sRoomGfx_08119870[];
extern u32 sRoomGfx_08119878[];
extern u32 sRoomGfx_08119880[];
extern u32 sRoomGfx_08119888[];
extern u32 sRoomGfx_08119AB8[];
extern u32 sRoomGfx_08119AC0[];
extern u32 sRoomGfx_08119AC8[];
extern u32 sRoomGfx_08119AD0[];
extern u32 sRoomGfx_08119AD8[];
extern u32 sRoomGfx_08119AE0[];
extern u32 sRoomGfx_08119AE8[];
extern u32 sRoomGfx_08119AF0[];
extern u32 sRoomGfx_08119AF8[];
extern u32 sRoomGfx_08119B00[];
extern u32 sRoomGfx_08119B08[];
extern u32 sRoomPalette_08119C10[];
extern u32 sRoomPalette_08119F58[];
extern u32 sRoomPalette_0811C4FC[];
extern u32 sRoomPalette_0811CA40[];
extern u32 sWarpRoomPalette[];

/*
 * Room 0: map cell (5, 22), 1 x 2 screens. Enemies: Tiny Devil, Bat,
 * Skeleton. Items: Pendant.
 */
struct RoomBgLayerDefinition sReservoir00Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814213C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 384, .dimensions = &sRoomBgMap_0814224C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sReservoir00Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir00Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir00Exits[] = {
    { .destination = &sCorridor04, .cellX = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir01, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir00 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir00Layers,
    .graphicsLoads = sReservoir00Gfx,
    .paletteLoads = sReservoir00Palettes,
    .entityRecords = sReservoir00Entities,
    .roomParts = sReservoir00Exits,
    .roomPartCount = 0x2,
    .mapX = 5,
    .mapY = 22,
};

/*
 * Room 1: map cell (6, 23), 10 x 1 screens. Enemies: Killer Fish. Items:
 * Tasty Meat.
 */
struct RoomBgLayerDefinition sReservoir01Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 2560, .pixelHeight = 256, .dimensions = &sRoomBgMap_08142C6C },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 2560, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814275C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X_DEEP_WAVE, .control = ROOM_BG3CNT, .pixelWidth = 2048, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814307C },  /* BG3 */
};

struct RoomResourceLoad sReservoir01Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir01Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir01Exits[] = {
    { .destination = &sReservoir00, .cellX = -1, .cameraY = 256 },
    { .destination = &sReservoir02, .cellX = 7, .cellY = -1, .cameraX = 256 },
    { .destination = &sReservoir05, .cellX = 9, .cellY = 1 },
};

struct RoomDefinition sReservoir01 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir01Layers,
    .graphicsLoads = sReservoir01Gfx,
    .paletteLoads = sReservoir01Palettes,
    .entityRecords = sReservoir01Entities,
    .roomParts = sReservoir01Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 6,
    .mapY = 23,
};

/*
 * Room 2: map cell (12, 22), 2 x 1 screens. Enemies: Merman. Items: Elfin
 * Robe.
 */
struct RoomBgLayerDefinition sReservoir02Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814318C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG2CNT, .pixelWidth = 448, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814329C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir02Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir02Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir02Exits[] = {
    { .destination = &sReservoir01, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0, .cameraX = 1792 },
};

struct RoomDefinition sReservoir02 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir02Layers,
    .graphicsLoads = sReservoir02Gfx,
    .paletteLoads = sReservoir02Palettes,
    .entityRecords = sReservoir02Entities,
    .roomParts = sReservoir02Exits,
    .roomPartCount = 0x1,
    .mapX = 12,
    .mapY = 22,
};

/*
 * Room 3: map cell (14, 25), 1 x 1 screen. Enemies: Needles. Items: Rahabs
 * Sword.
 */
struct RoomBgLayerDefinition sReservoir03Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814332C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081433BC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir03Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir03Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir03Exits[] = {
    { .destination = &sReservoir05, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sReservoir03 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir03Layers,
    .graphicsLoads = sReservoir03Gfx,
    .paletteLoads = sReservoir03Palettes,
    .entityRecords = sReservoir03Entities,
    .roomParts = sReservoir03Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 14,
    .mapY = 25,
};

/* Room 4: map cell (14, 31), 1 x 2 screens. Enemies: Fish Head, Needles. */
struct RoomBgLayerDefinition sReservoir04Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081434CC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081435DC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1_WAVE, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081436EC },  /* BG3 */
};

struct RoomResourceLoad sReservoir04Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir04Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir04Exits[] = {
    { .destination = &sReservoir38, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir07, .cellX = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir08, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir04 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir04Layers,
    .graphicsLoads = sReservoir04Gfx,
    .paletteLoads = sReservoir04Palettes,
    .entityRecords = sReservoir04Entities,
    .roomParts = sReservoir04Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 14,
    .mapY = 31,
};

/* Room 5: map cell (15, 24), 2 x 2 screens. Enemies: Man Eater, Needles. */
struct RoomBgLayerDefinition sReservoir05Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_081438FC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08143B0C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_DEEP_WAVE, .control = ROOM_BG3CNT, .pixelWidth = 330, .pixelHeight = 240, .dimensions = &sRoomBgMap_08143D1C },  /* BG3 */
};

struct RoomResourceLoad sReservoir05Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir05Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir05Exits[] = {
    { .destination = &sReservoir01, .cellY = -1, .cameraX = 2304 },
    { .destination = &sReservoir11, .cellX = 2 },
    { .destination = &sReservoir03, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir05 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir05Layers,
    .graphicsLoads = sReservoir05Gfx,
    .paletteLoads = sReservoir05Palettes,
    .entityRecords = sReservoir05Entities,
    .roomParts = sReservoir05Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 15,
    .mapY = 24,
};

/* Room 6: map cell (16, 28), 1 x 1 screen. Enemies: Giant Worm. */
struct RoomBgLayerDefinition sReservoir06Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08143DAC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08143E3C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08143ECC },  /* BG3 */
};

struct RoomResourceLoad sReservoir06Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir06Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir06Exits[] = {
    { .destination = &sReservoir11, .cellX = 1, .cameraY = 1024 },
};

struct RoomDefinition sReservoir06 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir06Layers,
    .graphicsLoads = sReservoir06Gfx,
    .paletteLoads = sReservoir06Palettes,
    .entityRecords = sReservoir06Entities,
    .roomParts = sReservoir06Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 16,
    .mapY = 28,
};

/* Room 7: map cell (15, 31), 1 x 1 screen. */
struct RoomBgLayerDefinition sReservoir07Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08143F5C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08143FEC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814407C },  /* BG3 */
};

struct RoomResourceLoad sReservoir07Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir07Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir07Exits[] = {
    { .destination = &sReservoir04, .cellX = -1 },
    { .destination = &sReservoir10, .cellX = 1 },
};

struct RoomDefinition sReservoir07 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir07Layers,
    .graphicsLoads = sReservoir07Gfx,
    .paletteLoads = sReservoir07Palettes,
    .entityRecords = sReservoir07Entities,
    .roomParts = sReservoir07Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 15,
    .mapY = 31,
};

/* Room 8: map cell (15, 32), 1 x 1 screen. Items: High Mind Up. */
struct RoomBgLayerDefinition sReservoir08Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814410C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814419C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WAVE, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814422C },  /* BG3 */
};

struct RoomResourceLoad sReservoir08Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir08Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir08Exits[] = {
    { .destination = &sReservoir04, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sReservoir08 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir08Layers,
    .graphicsLoads = sReservoir08Gfx,
    .paletteLoads = sReservoir08Palettes,
    .entityRecords = sReservoir08Entities,
    .roomParts = sReservoir08Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 15,
    .mapY = 32,
};

/* Room 9: map cell (15, 34), 1 x 1 screen. Items: Pudding. */
struct RoomBgLayerDefinition sReservoir09Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814434C },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081442BC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081443DC },  /* BG3 */
};

struct RoomResourceLoad sReservoir09Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir09Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir09Exits[] = {
    { .destination = &sReservoir10, .cellX = 1, .cameraY = 768 },
};

struct RoomDefinition sReservoir09 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir09Layers,
    .graphicsLoads = sReservoir09Gfx,
    .paletteLoads = sReservoir09Palettes,
    .entityRecords = sReservoir09Entities,
    .roomParts = sReservoir09Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 15,
    .mapY = 34,
};

/*
 * Room 10: map cell (16, 31), 1 x 4 screens. Enemies: Bat, Ukoback,
 * Gargoyle.
 */
struct RoomBgLayerDefinition sReservoir10Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 1024, .dimensions = &sRoomBgMap_081445EC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_081446FC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0814480C },  /* BG3 */
};

struct RoomResourceLoad sReservoir10Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir10Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir10Exits[] = {
    { .destination = &sReservoir07, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir12, .cellX = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir09, .cellX = -1, .cellY = 3, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir13, .cellX = 1, .cellY = 3, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir10 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir10Layers,
    .graphicsLoads = sReservoir10Gfx,
    .paletteLoads = sReservoir10Palettes,
    .entityRecords = sReservoir10Entities,
    .roomParts = sReservoir10Exits,
    .roomPartCount = 0x4,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 16,
    .mapY = 31,
};

/*
 * Room 11: map cell (17, 24), 1 x 7 screens. Enemies: Bat, Cagnazzo,
 * Ukoback.
 */
struct RoomBgLayerDefinition sReservoir11Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 1792, .dimensions = &sRoomBgMap_08144B9C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_08144CAC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 976, .dimensions = &sRoomBgMap_08144EBC },  /* BG3 */
};

struct RoomResourceLoad sReservoir11Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { sRoomGfx_08119AC0, 25, 1, 1 },
    { NULL },
};

struct RoomResourceLoad sReservoir11Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 4 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir11Exits[] = {
    { .destination = &sReservoir05, .cellX = -1, .cameraX = 272 },
    { .destination = &sReservoir14, .cellX = 1 },
    { .destination = &sReservoir39, .cellX = 1, .cellY = 3, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir06, .cellX = -1, .cellY = 4, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir47, .cellX = 1, .cellY = 6, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir12, .cellY = 7, .entryYOffset = 0xffd0, .cameraX = 16 },
};

struct RoomDefinition sReservoir11 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir11Layers,
    .graphicsLoads = sReservoir11Gfx,
    .paletteLoads = sReservoir11Palettes,
    .entityRecords = sReservoir11Entities,
    .roomParts = sReservoir11Exits,
    .roomPartCount = 0x6,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 17,
    .mapY = 24,
};

/*
 * Room 12: map cell (17, 31), 8 x 1 screens. Enemies: Sky Fish, Triton,
 * Poison Worm, Gorgon. Items: Mana Prism.
 */
struct RoomBgLayerDefinition sReservoir12Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 2048, .pixelHeight = 256, .dimensions = &sRoomBgMap_081456DC },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 2048, .pixelHeight = 256, .dimensions = &sRoomBgMap_081452CC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG3CNT, .pixelWidth = 1536, .pixelHeight = 256, .dimensions = &sRoomBgMap_081459EC },  /* BG3 */
};

struct RoomResourceLoad sReservoir12Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir12Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 4 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir12Exits[] = {
    { .destination = &sReservoir11, .cellY = -1, .entryXOffset = 65520, .entryYOffset = 0x30, .cameraY = 1536 },
    { .destination = &sReservoir10, .cellX = -1 },
    { .destination = &sReservoir19, .cellX = 8, .cameraY = 512 },
};

struct RoomDefinition sReservoir12 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir12Layers,
    .graphicsLoads = sReservoir12Gfx,
    .paletteLoads = sReservoir12Palettes,
    .entityRecords = sReservoir12Entities,
    .roomParts = sReservoir12Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 17,
    .mapY = 31,
};

/*
 * Room 13: map cell (17, 34), 2 x 1 screens. Enemies: Werejaguar, Biphron,
 * Flame Demon.
 */
struct RoomBgLayerDefinition sReservoir13Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08145AFC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08145C0C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir13Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir13Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir13Exits[] = {
    { .destination = &sReservoir10, .cellX = -1, .cameraY = 768 },
    { .destination = &sReservoir16, .cellX = 2, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir13 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir13Layers,
    .graphicsLoads = sReservoir13Gfx,
    .paletteLoads = sReservoir13Palettes,
    .entityRecords = sReservoir13Entities,
    .roomParts = sReservoir13Exits,
    .roomPartCount = 0x2,
    .mapX = 17,
    .mapY = 34,
};

/*
 * Room 14: map cell (18, 24), 5 x 2 screens. Enemies: Triton, Fish Head,
 * Dead Crusader. Items: Super Potion.
 */
struct RoomBgLayerDefinition sReservoir14Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1280, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814611C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1280, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814662C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG3CNT, .pixelWidth = 640, .pixelHeight = 512, .dimensions = &sRoomBgMap_08146B3C },  /* BG3 */
};

struct RoomResourceLoad sReservoir14Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir14Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir14Exits[] = {
    { .destination = &sReservoir11, .cellX = -1 },
    { .destination = &sReservoir18, .cellX = 5, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir14 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir14Layers,
    .graphicsLoads = sReservoir14Gfx,
    .paletteLoads = sReservoir14Palettes,
    .entityRecords = sReservoir14Entities,
    .roomParts = sReservoir14Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 18,
    .mapY = 24,
};

/*
 * Room 15: map cell (32, 27), 1 x 1 screen. Enemies: Flesh Golem. Items:
 * Super Potion.
 */
struct RoomBgLayerDefinition sReservoir15Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08146BCC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08146C5C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08146CEC },  /* BG3 */
};

struct RoomResourceLoad sReservoir15Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir15Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir15Exits[] = {
    { .destination = &sReservoir33, .cellX = -1, .cameraX = 272, .cameraY = 512 },
};

struct RoomDefinition sReservoir15 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir15Layers,
    .graphicsLoads = sReservoir15Gfx,
    .paletteLoads = sReservoir15Palettes,
    .entityRecords = sReservoir15Entities,
    .roomParts = sReservoir15Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 32,
    .mapY = 27,
};

/* Room 16: map cell (19, 34), 4 x 1 screens. Enemies: Biphron. */
struct RoomBgLayerDefinition sReservoir16Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08146EFC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814710C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir16Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir16Palettes[] = {
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir16Exits[] = {
    { .destination = &sReservoir13, .cellX = -1, .entryYOffset = 0xffd0, .cameraX = 272 },
    { .destination = &sReservoir35, .cellX = 4, .cameraY = 256 },
};

struct RoomDefinition sReservoir16 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir16Layers,
    .graphicsLoads = sReservoir16Gfx,
    .paletteLoads = sReservoir16Palettes,
    .entityRecords = sReservoir16Entities,
    .roomParts = sReservoir16Exits,
    .roomPartCount = 0x2,
    .mapX = 19,
    .mapY = 34,
};

/*
 * Room 17: map cell (23, 22), 5 x 3 screens. Enemies: Fish Head, Imp. Items:
 * Milicans Sword.
 */
struct RoomBgLayerDefinition sReservoir17Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1280, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814789C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1280, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814802C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 640, .dimensions = &sRoomBgMap_081487BC },  /* BG3 */
};

struct RoomResourceLoad sReservoir17Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir17Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir17Exits[] = {
    { .destination = &sCorridor28, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir23, .cellX = 5, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir18, .cellX = 1, .cellY = 3, .entryYOffset = 0xffd0, .cameraX = 256 },
};

struct RoomDefinition sReservoir17 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir17Layers,
    .graphicsLoads = sReservoir17Gfx,
    .paletteLoads = sReservoir17Palettes,
    .entityRecords = sReservoir17Entities,
    .roomParts = sReservoir17Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 23,
    .mapY = 22,
};

/* Room 18: map cell (23, 25), 2 x 1 screens. Enemies: Needles. */
struct RoomBgLayerDefinition sReservoir18Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081488CC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081489DC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir18Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir18Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir18Exits[] = {
    { .destination = &sReservoir14, .cellX = -1, .cameraX = 1040, .cameraY = 256 },
    { .destination = &sReservoir17, .cellX = 1, .cellY = -1, .entryYOffset = 0x30, .cameraX = 256, .cameraY = 512 },
    { .destination = &sReservoir42, .cellX = 2, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir18 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir18Layers,
    .graphicsLoads = sReservoir18Gfx,
    .paletteLoads = sReservoir18Palettes,
    .entityRecords = sReservoir18Entities,
    .roomParts = sReservoir18Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 23,
    .mapY = 25,
};

/*
 * Room 19: map cell (25, 29), 2 x 3 screens. Enemies: Medusa Head, Merman,
 * Arc Demon.
 */
struct RoomBgLayerDefinition sReservoir19Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_08148CEC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_08148FFC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 240, .pixelHeight = 464, .dimensions = &sRoomBgMap_0814910C },  /* BG3 */
};

struct RoomResourceLoad sReservoir19Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir19Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir19Exits[] = {
    { .destination = &sReservoir40, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir20, .cellX = 2, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir46, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir12, .cellX = -1, .cellY = 2, .entryYOffset = 0xffd0, .cameraX = 1808 },
    { .destination = &sReservoir21, .cellX = 2, .cellY = 2, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir19 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir19Layers,
    .graphicsLoads = sReservoir19Gfx,
    .paletteLoads = sReservoir19Palettes,
    .entityRecords = sReservoir19Entities,
    .roomParts = sReservoir19Exits,
    .roomPartCount = 0x5,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 25,
    .mapY = 29,
};

/*
 * Room 20: map cell (27, 29), 3 x 1 screens. Enemies: Ukoback, Dryad, Poison
 * Worm.
 */
struct RoomBgLayerDefinition sReservoir20Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814942C },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814929C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG3CNT, .pixelWidth = 576, .pixelHeight = 256, .dimensions = &sRoomBgMap_081495BC },  /* BG3 */
};

struct RoomResourceLoad sReservoir20Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir20Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 4 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir20Exits[] = {
    { .destination = &sReservoir19, .cellX = -1, .cameraX = 272 },
    { .destination = &sReservoir33, .cellX = 3, .cameraY = 1024 },
};

struct RoomDefinition sReservoir20 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir20Layers,
    .graphicsLoads = sReservoir20Gfx,
    .paletteLoads = sReservoir20Palettes,
    .entityRecords = sReservoir20Entities,
    .roomParts = sReservoir20Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 27,
    .mapY = 29,
};

/*
 * Room 21: map cell (27, 31), 3 x 1 screens. Enemies: Merman, Man Eater.
 * Items: Armor Of Water.
 */
struct RoomBgLayerDefinition sReservoir21Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_081498DC },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814974C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG3CNT, .pixelWidth = 576, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149A6C },  /* BG3 */
};

struct RoomResourceLoad sReservoir21Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir21Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 4 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir21Exits[] = {
    { .destination = &sReservoir19, .cellX = -1, .cameraX = 272, .cameraY = 512 },
};

struct RoomDefinition sReservoir21 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir21Layers,
    .graphicsLoads = sReservoir21Gfx,
    .paletteLoads = sReservoir21Palettes,
    .entityRecords = sReservoir21Entities,
    .roomParts = sReservoir21Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 27,
    .mapY = 31,
};

/* Room 22: map cell (33, 34), 1 x 1 screen. Items: Ability soul 6. */
struct RoomBgLayerDefinition sReservoir22Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149AFC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149B8C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir22Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir22Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir22Exits[] = {
    { .destination = &sReservoir55, .cellX = -1, .entryYOffset = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sReservoir22 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir22Layers,
    .graphicsLoads = sReservoir22Gfx,
    .paletteLoads = sReservoir22Palettes,
    .entityRecords = sReservoir22Entities,
    .roomParts = sReservoir22Exits,
    .roomPartCount = 0x1,
    .mapX = 33,
    .mapY = 34,
};

/*
 * Room 23: map cell (28, 22), 2 x 1 screens. Enemies: Nightmare, Flesh
 * Golem.
 */
struct RoomBgLayerDefinition sReservoir23Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149C9C },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT_X, .control = ROOM_BG3CNT, .pixelWidth = 448, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149DAC },  /* BG3 */
};

struct RoomResourceLoad sReservoir23Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir23Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir23Exits[] = {
    { .destination = &sReservoir17, .cellX = -1, .cameraX = 1040 },
    { .destination = &sReservoir25, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sReservoir23 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir23Layers,
    .graphicsLoads = sReservoir23Gfx,
    .paletteLoads = sReservoir23Palettes,
    .entityRecords = sReservoir23Entities,
    .roomParts = sReservoir23Exits,
    .roomPartCount = 0x2,
    .mapX = 28,
    .mapY = 22,
};

/* Room 24: map cell (29, 25), 1 x 1 screen. Items: Ronginus Spear. */
struct RoomBgLayerDefinition sReservoir24Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149E3C },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08149ECC },  /* BG3 */
};

struct RoomResourceLoad sReservoir24Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir24Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir24Exits[] = {
    { .destination = &sReservoir33, .cellX = 1 },
};

struct RoomDefinition sReservoir24 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir24Layers,
    .graphicsLoads = sReservoir24Gfx,
    .paletteLoads = sReservoir24Palettes,
    .entityRecords = sReservoir24Entities,
    .roomParts = sReservoir24Exits,
    .roomPartCount = 0x1,
    .mapX = 29,
    .mapY = 25,
};

/*
 * Room 25: map cell (30, 21), 2 x 4 screens. Enemies: Arc Demon, Triton.
 * Items: gold, Handgun.
 */
struct RoomBgLayerDefinition sReservoir25Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0814A2DC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0814A6EC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814A8FC },  /* BG3 */
};

struct RoomResourceLoad sReservoir25Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { sRoomGfx_08119AE8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir25Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 6 },
    { sRoomPalette_0811C4FC, 6, 36, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir25Exits[] = {
    { .destination = &sReservoir23, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0, .cameraX = 272 },
    { .destination = &sReservoir26, .cellX = 2, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir33, .cellX = 1, .cellY = 4, .cameraX = 256 },
};

struct RoomDefinition sReservoir25 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir25Layers,
    .graphicsLoads = sReservoir25Gfx,
    .paletteLoads = sReservoir25Palettes,
    .entityRecords = sReservoir25Entities,
    .roomParts = sReservoir25Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 30,
    .mapY = 21,
};

/* Room 26: map cell (32, 22), 1 x 1 screen. Enemies: Slime. */
struct RoomBgLayerDefinition sReservoir26Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814A98C },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814AA1C },  /* BG3 */
};

struct RoomResourceLoad sReservoir26Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir26Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir26Exits[] = {
    { .destination = &sReservoir25, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sReservoir29, .cellX = 1 },
};

struct RoomDefinition sReservoir26 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir26Layers,
    .graphicsLoads = sReservoir26Gfx,
    .paletteLoads = sReservoir26Palettes,
    .entityRecords = sReservoir26Entities,
    .roomParts = sReservoir26Exits,
    .roomPartCount = 0x2,
    .mapX = 32,
    .mapY = 22,
};

/* Room 27: map cell (32, 29), 1 x 1 screen. */
struct RoomBgLayerDefinition sReservoir27Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814AAAC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814AB3C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814ABCC },  /* BG3 */
};

struct RoomResourceLoad sReservoir27Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir27Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 4, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir27Exits[] = {
    { .destination = &sReservoir33, .cellX = -1, .cameraX = 272, .cameraY = 1024 },
    { .destination = &sForbidden07, .cellX = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir27 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir27Layers,
    .graphicsLoads = sReservoir27Gfx,
    .paletteLoads = sReservoir27Palettes,
    .entityRecords = sReservoir27Entities,
    .roomParts = sReservoir27Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 32,
    .mapY = 29,
};

/*
 * Room 28: map cell (34, 20), 1 x 2 screens. Enemies: Slime. Items: Ancient
 * Book 3.
 */
struct RoomBgLayerDefinition sReservoir28Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814ACDC },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814AD6C },  /* BG3 */
};

struct RoomResourceLoad sReservoir28Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir28Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir28Exits[] = {
    { .destination = &sReservoir29, .cellY = 2, .cameraX = 272 },
};

struct RoomDefinition sReservoir28 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir28Layers,
    .graphicsLoads = sReservoir28Gfx,
    .paletteLoads = sReservoir28Palettes,
    .entityRecords = sReservoir28Entities,
    .roomParts = sReservoir28Exits,
    .roomPartCount = 0x1,
    .mapX = 34,
    .mapY = 20,
};

/*
 * Room 29: map cell (33, 22), 3 x 3 screens. Enemies: Needles, Fish Head,
 * Triton. Items: gold.
 */
struct RoomBgLayerDefinition sReservoir29Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814B1FC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814B68C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 240, .pixelHeight = 464, .dimensions = &sRoomBgMap_0814B89C },  /* BG3 */
};

struct RoomResourceLoad sReservoir29Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir29Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir29Exits[] = {
    { .destination = &sReservoir26, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir28, .cellX = 1, .cellY = -1, .entryXOffset = 65520, .entryYOffset = 0x30, .cameraY = 256 },
    { .destination = &sReservoir31, .cellX = 3, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir49, .cellY = 3, .entryYOffset = 0xffd0, .cameraX = 256 },
    { .destination = &sReservoir30, .cellX = 2, .cellY = 3, .entryXOffset = 65520 },
};

struct RoomDefinition sReservoir29 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir29Layers,
    .graphicsLoads = sReservoir29Gfx,
    .paletteLoads = sReservoir29Palettes,
    .entityRecords = sReservoir29Entities,
    .roomParts = sReservoir29Exits,
    .roomPartCount = 0x5,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 33,
    .mapY = 22,
};

/* Room 30: map cell (35, 25), 1 x 2 screens. Enemies: Fish Head. */
struct RoomBgLayerDefinition sReservoir30Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814B9AC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814BABC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814BB4C },  /* BG3 */
};

struct RoomResourceLoad sReservoir30Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir30Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir30Exits[] = {
    { .destination = &sReservoir29, .cellY = -1, .entryYOffset = 0x30, .cameraX = 528, .cameraY = 512 },
    { .destination = &sReservoir32, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir30 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir30Layers,
    .graphicsLoads = sReservoir30Gfx,
    .paletteLoads = sReservoir30Palettes,
    .entityRecords = sReservoir30Entities,
    .roomParts = sReservoir30Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 35,
    .mapY = 25,
};

/*
 * Room 31: map cell (36, 22), 2 x 1 screens. Enemies: Giant Worm. Items:
 * Rune Ring.
 */
struct RoomBgLayerDefinition sReservoir31Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814BC5C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814BD6C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814BDFC },  /* BG3 */
};

struct RoomResourceLoad sReservoir31Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir31Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir31Exits[] = {
    { .destination = &sReservoir29, .cellX = -1, .cameraX = 528 },
};

struct RoomDefinition sReservoir31 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir31Layers,
    .graphicsLoads = sReservoir31Gfx,
    .paletteLoads = sReservoir31Palettes,
    .entityRecords = sReservoir31Entities,
    .roomParts = sReservoir31Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 36,
    .mapY = 22,
};

/* Room 32: map cell (36, 26), 1 x 1 screen. Items: Osafune. */
struct RoomBgLayerDefinition sReservoir32Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814BE8C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814BF1C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir32Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir32Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir32Exits[] = {
    { .destination = &sReservoir30, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sReservoir32 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir32Layers,
    .graphicsLoads = sReservoir32Gfx,
    .paletteLoads = sReservoir32Palettes,
    .entityRecords = sReservoir32Entities,
    .roomParts = sReservoir32Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 36,
    .mapY = 26,
};

/* Room 33: map cell (30, 25), 2 x 5 screens. Items: Super Potion, Eversing. */
struct RoomBgLayerDefinition sReservoir33Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_BG1_SKEW_WAVE, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 1280, .dimensions = &sRoomBgMap_0814C42C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 1280, .dimensions = &sRoomBgMap_0814C93C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 240, .pixelHeight = 464, .dimensions = &sRoomBgMap_0814CA4C },  /* BG3 */
};

struct RoomResourceLoad sReservoir33Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir33Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir33Exits[] = {
    { .destination = &sReservoir24, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir25, .cellX = 1, .cellY = -1, .entryYOffset = 0x30, .cameraX = 256, .cameraY = 768 },
    { .destination = &sReservoir49, .cellX = 2, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir15, .cellX = 2, .cellY = 2, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir20, .cellX = -1, .cellY = 4, .entryYOffset = 0xffd0, .cameraX = 528 },
    { .destination = &sReservoir27, .cellX = 2, .cellY = 4, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir33 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir33Layers,
    .graphicsLoads = sReservoir33Gfx,
    .paletteLoads = sReservoir33Palettes,
    .entityRecords = sReservoir33Entities,
    .roomParts = sReservoir33Exits,
    .roomPartCount = 0x6,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 30,
    .mapY = 25,
};

/*
 * Room 34: map cell (19, 33), 4 x 1 screens. Enemies: Werejaguar. Items:
 * gold.
 */
struct RoomBgLayerDefinition sReservoir34Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814CC5C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814CE6C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir34Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir34Palettes[] = {
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir34Exits[] = {
    { .destination = &sReservoir35, .cellX = 4 },
};

struct RoomDefinition sReservoir34 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir34Layers,
    .graphicsLoads = sReservoir34Gfx,
    .paletteLoads = sReservoir34Palettes,
    .entityRecords = sReservoir34Entities,
    .roomParts = sReservoir34Exits,
    .roomPartCount = 0x1,
    .mapX = 19,
    .mapY = 33,
};

/* Room 35: map cell (23, 33), 1 x 2 screens. */
struct RoomBgLayerDefinition sReservoir35Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814CF7C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814D08C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sReservoir35Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir35Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir35Exits[] = {
    { .destination = &sReservoir34, .cellX = -1, .entryYOffset = 0xffd0, .cameraX = 784 },
    { .destination = &sReservoir41, .cellX = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir16, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0, .cameraX = 784 },
    { .destination = &sReservoir36, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir35 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir35Layers,
    .graphicsLoads = sReservoir35Gfx,
    .paletteLoads = sReservoir35Palettes,
    .entityRecords = sReservoir35Entities,
    .roomParts = sReservoir35Exits,
    .roomPartCount = 0x4,
    .mapX = 23,
    .mapY = 33,
};

/* Room 36: map cell (24, 34), 1 x 1 screen. */
struct RoomBgLayerDefinition sReservoir36Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D11C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D1AC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir36Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir36Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir36Exits[] = {
    { .destination = &sReservoir35, .cellX = -1, .cameraY = 256 },
    { .destination = &sReservoir37, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sReservoir36 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir36Layers,
    .graphicsLoads = sReservoir36Gfx,
    .paletteLoads = sReservoir36Palettes,
    .entityRecords = sReservoir36Entities,
    .roomParts = sReservoir36Exits,
    .roomPartCount = 0x2,
    .mapX = 24,
    .mapY = 34,
};

/* Room 37: map cell (25, 33), 2 x 2 screens. Enemies: Legion. */
struct RoomBgLayerDefinition sReservoir37Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814D3BC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SPIN_LEGION_ROOM, .control = ROOM_BG2CNT_AFFINE, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814F9AC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sReservoir37Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { sRoomGfx_08119B00, 24, 0, 4 },
    { sRoomGfx_08119B08, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sReservoir37Palettes[] = {
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 0, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 3 },
    { sRoomPalette_0811CA40, 0, 0, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir37Exits[] = {
    { .destination = &sReservoir36, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir52, .cellX = 2, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir37 = {
    .displayControl = ROOM_DISPCNT_AFFINE,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir37Layers,
    .graphicsLoads = sReservoir37Gfx,
    .paletteLoads = sReservoir37Palettes,
    .entityRecords = sReservoir37Entities,
    .roomParts = sReservoir37Exits,
    .roomPartCount = 0x2,
    .mapX = 25,
    .mapY = 33,
};

/* Room 38: map cell (13, 31), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sReservoir38Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sReservoir38Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir38Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir38Exits[] = {
    { .destination = &sArena20, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir04, .cellX = 1 },
};

struct RoomDefinition sReservoir38 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir38Layers,
    .graphicsLoads = sReservoir38Gfx,
    .paletteLoads = sReservoir38Palettes,
    .entityRecords = sReservoir38Entities,
    .roomParts = sReservoir38Exits,
    .roomPartCount = 0x2,
    .mapX = 13,
    .mapY = 31,
};

/* Room 39: map cell (18, 27), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sReservoir39Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SAVE_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sReservoir39Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir39Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sReservoir39Exits[] = {
    { .destination = &sReservoir11, .cellX = -1, .cameraY = 768 },
};

struct RoomDefinition sReservoir39 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir39Layers,
    .graphicsLoads = sReservoir39Gfx,
    .paletteLoads = sReservoir39Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sReservoir39Exits,
    .roomPartCount = 0x1,
    .mapX = 18,
    .mapY = 27,
};

/* Room 40: map cell (24, 29), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sReservoir40Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WARP_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sReservoir40Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir40Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sReservoir40Exits[] = {
    { .destination = &sReservoir19, .cellX = 1 },
};

struct RoomDefinition sReservoir40 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir40Layers,
    .graphicsLoads = sReservoir40Gfx,
    .paletteLoads = sReservoir40Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sReservoir40Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 24,
    .mapY = 29,
};

/* Room 41: map cell (24, 33), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sReservoir41Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SAVE_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sReservoir41Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir41Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sReservoir41Exits[] = {
    { .destination = &sReservoir35, .cellX = -1 },
};

struct RoomDefinition sReservoir41 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir41Layers,
    .graphicsLoads = sReservoir41Gfx,
    .paletteLoads = sReservoir41Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sReservoir41Exits,
    .roomPartCount = 0x1,
    .mapX = 24,
    .mapY = 33,
};

/* Room 42: map cell (25, 25), 1 x 1 screen. Enemies: Slime. */
struct RoomBgLayerDefinition sReservoir42Layers[] = {
    { .layer = 6, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D44C },  /* BG1 */
    { .layer = 22, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D4DC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D56C },  /* BG3 */
};

struct RoomResourceLoad sReservoir42Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { sRoomGfx_08119AE8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir42Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 6 },
    { sRoomPalette_0811C4FC, 6, 36, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir42Exits[] = {
    { .destination = &sReservoir18, .cellX = -1, .entryYOffset = 0xffd0, .cameraX = 272 },
    { .destination = &sReservoir43, .cellX = 1 },
};

struct RoomDefinition sReservoir42 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir42Layers,
    .graphicsLoads = sReservoir42Gfx,
    .paletteLoads = sReservoir42Palettes,
    .entityRecords = sReservoir42Entities,
    .roomParts = sReservoir42Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 25,
    .mapY = 25,
};

/*
 * Room 43: map cell (26, 25), 1 x 4 screens. Enemies: Slime, Bomber Armor,
 * Une.
 */
struct RoomBgLayerDefinition sReservoir43Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0814D77C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_FIT_Y, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 432, .dimensions = &sRoomBgMap_0814D88C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 1024 },  /* BG3 */
};

struct RoomResourceLoad sReservoir43Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { sRoomGfx_08119AE8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir43Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 6 },
    { sRoomPalette_0811C4FC, 6, 36, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir43Exits[] = {
    { .destination = &sReservoir42, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir50, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir44, .cellX = -1, .cellY = 3, .entryYOffset = 0xffd0, .cameraX = 272 },
    { .destination = &sReservoir48, .cellX = 1, .cellY = 3, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir43 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir43Layers,
    .graphicsLoads = sReservoir43Gfx,
    .paletteLoads = sReservoir43Palettes,
    .entityRecords = sReservoir43Entities,
    .roomParts = sReservoir43Exits,
    .roomPartCount = 0x4,
    .mapX = 26,
    .mapY = 25,
};

/* Room 44: map cell (24, 28), 2 x 1 screens. Enemies: Sky Fish, Big Golem. */
struct RoomBgLayerDefinition sReservoir44Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814D99C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814DAAC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814DBBC },  /* BG3 */
};

struct RoomResourceLoad sReservoir44Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir44Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir44Exits[] = {
    { .destination = &sReservoir45, .cellX = -1, .cameraX = 272 },
    { .destination = &sReservoir43, .cellX = 2, .cameraY = 768 },
};

struct RoomDefinition sReservoir44 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir44Layers,
    .graphicsLoads = sReservoir44Gfx,
    .paletteLoads = sReservoir44Palettes,
    .entityRecords = sReservoir44Entities,
    .roomParts = sReservoir44Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 24,
    .mapY = 28,
};

/*
 * Room 45: map cell (22, 28), 2 x 3 screens. Enemies: Disc Armor, Slime,
 * Merman.
 */
struct RoomBgLayerDefinition sReservoir45Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814DECC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0814E1DC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 340, .dimensions = &sRoomBgMap_0814E2EC },  /* BG3 */
};

struct RoomResourceLoad sReservoir45Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir45Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir45Exits[] = {
    { .destination = &sReservoir44, .cellX = 2, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir47, .cellX = -1, .cellY = 2, .entryYOffset = 0xffd0, .cameraX = 784 },
    { .destination = &sReservoir46, .cellX = 2, .cellY = 2, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir45 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir45Layers,
    .graphicsLoads = sReservoir45Gfx,
    .paletteLoads = sReservoir45Palettes,
    .entityRecords = sReservoir45Entities,
    .roomParts = sReservoir45Exits,
    .roomPartCount = 0x3,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 22,
    .mapY = 28,
};

/* Room 46: map cell (24, 30), 1 x 1 screen. Enemies: Slime, Mandragora. */
struct RoomBgLayerDefinition sReservoir46Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814E37C },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814E40C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir46Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { sRoomGfx_08119B00, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir46Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir46Exits[] = {
    { .destination = &sReservoir45, .cellX = -1, .cameraX = 272, .cameraY = 512 },
    { .destination = &sReservoir19, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sReservoir46 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir46Layers,
    .graphicsLoads = sReservoir46Gfx,
    .paletteLoads = sReservoir46Palettes,
    .entityRecords = sReservoir46Entities,
    .roomParts = sReservoir46Exits,
    .roomPartCount = 0x2,
    .mapX = 24,
    .mapY = 30,
};

/*
 * Room 47: map cell (18, 30), 4 x 1 screens. Enemies: Nightmare, Une, Giant
 * Worm.
 */
struct RoomBgLayerDefinition sReservoir47Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814E61C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814E82C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir47Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { sRoomGfx_08119B00, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir47Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir47Exits[] = {
    { .destination = &sReservoir11, .cellX = -1, .cameraY = 1536 },
    { .destination = &sReservoir45, .cellX = 4, .cameraY = 512 },
};

struct RoomDefinition sReservoir47 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir47Layers,
    .graphicsLoads = sReservoir47Gfx,
    .paletteLoads = sReservoir47Palettes,
    .entityRecords = sReservoir47Entities,
    .roomParts = sReservoir47Exits,
    .roomPartCount = 0x2,
    .mapX = 18,
    .mapY = 30,
};

/* Room 48: map cell (27, 28), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sReservoir48Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SAVE_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sReservoir48Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir48Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sReservoir48Exits[] = {
    { .destination = &sReservoir43, .cellX = -1, .cameraY = 768 },
};

struct RoomDefinition sReservoir48 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir48Layers,
    .graphicsLoads = sReservoir48Gfx,
    .paletteLoads = sReservoir48Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sReservoir48Exits,
    .roomPartCount = 0x1,
    .mapX = 27,
    .mapY = 28,
};

/* Room 49: map cell (32, 25), 2 x 1 screens. */
struct RoomBgLayerDefinition sReservoir49Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814E93C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EA4C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EB5C },  /* BG3 */
};

struct RoomResourceLoad sReservoir49Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir49Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir49Exits[] = {
    { .destination = &sReservoir33, .cellX = -1, .cameraX = 272 },
    { .destination = &sReservoir29, .cellX = 1, .cellY = -1, .entryYOffset = 0x30, .cameraY = 512 },
};

struct RoomDefinition sReservoir49 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir49Layers,
    .graphicsLoads = sReservoir49Gfx,
    .paletteLoads = sReservoir49Palettes,
    .entityRecords = sReservoir49Entities,
    .roomParts = sReservoir49Exits,
    .roomPartCount = 0x2,
    .blendControl = ROOM_BLDCNT_BG1,
    .mapX = 32,
    .mapY = 25,
};

/* Room 50: map cell (27, 26), 1 x 1 screen. Enemies: Killer Fish. */
struct RoomBgLayerDefinition sReservoir50Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EBEC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EC7C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir50Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir50Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sReservoir50Exits[] = {
    { .destination = &sReservoir43, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sReservoir50 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir50Layers,
    .graphicsLoads = sReservoir50Gfx,
    .paletteLoads = sReservoir50Palettes,
    .entityRecords = sReservoir50Entities,
    .roomParts = sReservoir50Exits,
    .roomPartCount = 0x1,
    .mapX = 27,
    .mapY = 26,
};

/* Room 51: map cell (27, 33), 1 x 1 screen. Items: High Potion. */
struct RoomBgLayerDefinition sReservoir51Layers[] = {
    { .layer = 6, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814ED0C },  /* BG1 */
    { .layer = 22, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814ED9C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir51Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir51Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir51Exits[] = {
    { .destination = &sReservoir53, .cellX = 1 },
};

struct RoomDefinition sReservoir51 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir51Layers,
    .graphicsLoads = sReservoir51Gfx,
    .paletteLoads = sReservoir51Palettes,
    .entityRecords = sReservoir51Entities,
    .roomParts = sReservoir51Exits,
    .roomPartCount = 0x1,
    .mapX = 27,
    .mapY = 33,
};

/* Room 52: map cell (27, 34), 1 x 1 screen. */
struct RoomBgLayerDefinition sReservoir52Layers[] = {
    { .layer = 6, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EE2C },  /* BG1 */
    { .layer = 22, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814EEBC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir52Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir52Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir52Exits[] = {
    { .destination = &sReservoir37, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sReservoir53, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sReservoir52 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir52Layers,
    .graphicsLoads = sReservoir52Gfx,
    .paletteLoads = sReservoir52Palettes,
    .entityRecords = sReservoir52Entities,
    .roomParts = sReservoir52Exits,
    .roomPartCount = 0x2,
    .mapX = 27,
    .mapY = 34,
};

/* Room 53: map cell (28, 33), 1 x 2 screens. */
struct RoomBgLayerDefinition sReservoir53Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814EFCC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814F0DC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sReservoir53Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir53Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir53Exits[] = {
    { .destination = &sReservoir51, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir54, .cellX = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir52, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sReservoir55, .cellX = 1, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir53 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir53Layers,
    .graphicsLoads = sReservoir53Gfx,
    .paletteLoads = sReservoir53Palettes,
    .entityRecords = sReservoir53Entities,
    .roomParts = sReservoir53Exits,
    .roomPartCount = 0x4,
    .mapX = 28,
    .mapY = 33,
};

/*
 * Room 54: map cell (29, 33), 4 x 1 screens. Enemies: Cagnazzo, Flame Demon.
 * Items: Gold Ring.
 */
struct RoomBgLayerDefinition sReservoir54Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814F2EC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814F4FC },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir54Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir54Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir54Exits[] = {
    { .destination = &sReservoir53, .cellX = -1 },
};

struct RoomDefinition sReservoir54 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir54Layers,
    .graphicsLoads = sReservoir54Gfx,
    .paletteLoads = sReservoir54Palettes,
    .entityRecords = sReservoir54Entities,
    .roomParts = sReservoir54Exits,
    .roomPartCount = 0x1,
    .mapX = 29,
    .mapY = 33,
};

/* Room 55: map cell (29, 34), 4 x 1 screens. Enemies: Ripper. */
struct RoomBgLayerDefinition sReservoir55Layers[] = {
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814F70C },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814F91C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sReservoir55Gfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sReservoir55Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 3, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sReservoir55Exits[] = {
    { .destination = &sReservoir53, .cellX = -1, .cameraY = 256 },
    { .destination = &sReservoir22, .cellX = 4, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sReservoir55 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sReservoir55Layers,
    .graphicsLoads = sReservoir55Gfx,
    .paletteLoads = sReservoir55Palettes,
    .entityRecords = sReservoir55Entities,
    .roomParts = sReservoir55Exits,
    .roomPartCount = 0x2,
    .mapX = 29,
    .mapY = 34,
};

struct RoomEntityRecord sReservoir00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 232, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 96, .y = 192, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 112, .y = 288, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 128, .y = 288, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 144, .y = 288, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 128, .y = 336, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 112, .y = 416, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 64, .y = 440, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x42, .spawnParam1 = ARMOR_INDEX(ITEM_ID_PENDANT) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir01Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 240, .y = 96, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 384, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 432, .y = 96, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 512, .y = 168, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 624, .y = 96, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 768, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 816, .y = 96, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_MANA, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 1008, .y = 96, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_GOLD, .spawnParam1 = GOLD_DROP_10 },
    { .x = 1024, .y = 168, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 1056, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 1184, .y = 168, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 1200, .y = 96, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_MANA, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 1296, .y = 144, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 1392, .y = 96, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1408, .y = 168, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 1584, .y = 96, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1600, .y = 144, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 1776, .y = 96, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1792, .y = 168, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 1872, .y = 96, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1968, .y = 96, .spawnIndex = 22, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 2160, .y = 96, .spawnIndex = 23, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 2208, .y = 144, .spawnIndex = 24, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    { .x = 2384, .y = 120, .spawnIndex = 25, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x82, .spawnParam1 = ITEM_ID_TASTY_MEAT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir02Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 48, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x3b, .spawnParam1 = ARMOR_INDEX(ITEM_ID_ELFIN_ROBE) },
    { .x = 96, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 128, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 144, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 160, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 192, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 224, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 256, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 288, .y = 176, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 320, .y = 176, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir03Entities[] = {
    { .x = 16, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .x = 16, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 80, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 112, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x1b, .spawnParam1 = WEAPON_INDEX(ITEM_ID_RAHABS_SWORD) },
    { .x = 112, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 144, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 168, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 8, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 144, .y = 304, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 6 },
    { .x = 80, .y = 344, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 48, .y = 376, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 96, .y = 392, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 120, .y = 400, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 146, .y = 400, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 160, .y = 374, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 179, .y = 388, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 112, .y = 384, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MAN_EATER },
    { .x = 304, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 304, .y = 256, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 304, .y = 384, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 336, .y = 192, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 336, .y = 320, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 336, .y = 704, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 400, .y = 192, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 400, .y = 320, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 432, .y = 256, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .x = 136, .y = 136, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_WORM },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir07Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = EVENT_SCENE_RESCUE_YOKO },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 208, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x6b, .spawnParam1 = ITEM_ID_HIGH_MIND_UP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 48, .y = 120, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x86, .spawnParam1 = ITEM_ID_PUDDING },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .x = 184, .y = 224, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 200, .y = 240, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 112, .y = 256, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 48, .y = 416, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 112, .y = 624, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 48, .y = 672, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 16, .y = 904, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 17, .spawnParam1 = OBJECT_FLAG_PARAM(FLAG_BLOCK_GONE_RESERVOIR_10) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir11Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .x = 184, .y = 224, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 200, .y = 240, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 64, .y = 384, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 48, .y = 640, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 64, .y = 896, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 160, .y = 1088, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 192, .y = 1152, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 152, .y = 1232, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 160, .y = 1232, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 168, .y = 1232, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 80, .y = 1296, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 64, .y = 1408, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir12Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKY_FISH, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 256, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 496, .y = 72, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x76, .spawnParam1 = ITEM_ID_MANA_PRISM },
    { .x = 512, .y = 120, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 688, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 816, .y = 128, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_POISON_WORM },
    { .x = 1120, .y = 144, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 1280, .y = 120, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0xd, .spawnParam1 = GOLD_DROP_100 },
    { .x = 1376, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    { .x = 1536, .y = 120, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 1680, .y = 160, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 1792, .y = 144, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 1904, .y = 160, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir13Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 176, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 256, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BIPHRON },
    { .x = 384, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLAME_DEMON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 144, .y = 96, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 160, .y = 432, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 240, .y = 96, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 272, .y = 256, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_MANA, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 288, .y = 432, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 6 },
    { .x = 336, .y = 96, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 336, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 480, .y = 440, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x6f, .spawnParam1 = ITEM_ID_SUPER_POTION },
    { .x = 560, .y = 144, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 656, .y = 96, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 864, .y = 400, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 896, .y = 176, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 928, .y = 400, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 3 },
    { .x = 976, .y = 96, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 992, .y = 400, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 1024, .y = 176, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 1056, .y = 400, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 3 },
    { .x = 1136, .y = 96, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1232, .y = 160, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1232, .y = 256, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir15Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .x = 120, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLESH_GOLEM },
    { .x = 192, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x6e, .spawnParam1 = ITEM_ID_SUPER_POTION },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir16Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_16, .spawnParam1 = LEGION_CORPSE_SPAWNER },
    { .x = 112, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 240, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 256, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ENEMY_ID_ALURA_UNE, .spawnParam1 = BOSS_EVENT_LEGION },
    { .x = 368, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 512, .y = 152, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 4, .spawnParam1 = PROP_DROP_LARGE_MANA },
    { .x = 592, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 768, .y = 160, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ENEMY_ID_RIPPER, .spawnParam1 = BOSS_EVENT_LEGION },
    { .x = 768, .y = 160, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BIPHRON },
    { .x = 896, .y = 160, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ENEMY_ID_RIPPER, .spawnParam1 = BOSS_EVENT_LEGION },
    { .x = 944, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir17Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_3 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_TRIGGER_ZONE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x1 },
    { .x = 8, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 144, .y = 352, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 144, .y = 608, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 160, .y = 432, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 208, .y = 688, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 256, .y = 400, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER },
    { .x = 272, .y = 88, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 320, .y = 144, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER },
    { .x = 496, .y = 344, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 560, .y = 184, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 640, .y = 688, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 640, .y = 208, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 672, .y = 120, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x19, .spawnParam1 = WEAPON_INDEX(ITEM_ID_MILICANS_SWORD) },
    { .x = 720, .y = 184, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_GOLD, .spawnParam1 = GOLD_DROP_500 },
    { .x = 816, .y = 352, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 896, .y = 640, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 944, .y = 384, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 976, .y = 352, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1136, .y = 88, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1136, .y = 352, .spawnIndex = 22, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 1136, .y = 512, .spawnIndex = 23, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_MANA, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 1232, .y = 416, .spawnIndex = 24, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir18Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_3 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 68, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 80, .y = 153, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 104, .y = 168, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 114, .y = 132, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 128, .y = 168, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 148, .y = 135, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 160, .y = 179, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 182, .y = 144, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 195, .y = 162, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 208, .y = 124, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir19Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 2, .spawnParam1 = MEDUSA_HEAD_SPAWNER | MEDUSA_HEAD_PETRIFIES },
    { .x = 256, .y = 224, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 400, .spawnParam1 = PLATFORM_RESERVOIR },
    { .x = 416, .y = 248, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 112, .y = 280, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 76, .y = 464, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_HORIZONTAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 436, .spawnParam1 = PLATFORM_RESERVOIR },
    { .x = 256, .y = 528, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARC_DEMON },
    { .x = 420, .y = 544, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 656, .spawnParam1 = PLATFORM_RESERVOIR },
    { .x = 256, .y = 680, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 128, .y = 696, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 384, .y = 696, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir20Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 192, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UKOBACK },
    { .x = 320, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    { .x = 400, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    { .x = 496, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_POISON_WORM },
    { .x = 512, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 608, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir21Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 208, .y = 168, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 240, .y = 168, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 400, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MAN_EATER },
    { .x = 688, .y = 152, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x3d, .spawnParam1 = ARMOR_INDEX(ITEM_ID_ARMOR_OF_WATER) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir22Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 192, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_ABILITY, .spawnParam0 = 0x9, .spawnParam1 = ABILITY_SOUL_GALAMOTH },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir23Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 48, .y = 88, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 144, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 192, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NIGHTMARE, .spawnParam0 = NIGHTMARE_RIDERLESS },
    { .x = 256, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLESH_GOLEM },
    { .x = 320, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NIGHTMARE, .spawnParam0 = NIGHTMARE_WITH_RIDER },
    { .x = 368, .y = 88, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 464, .y = 88, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir24Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 48, .y = 120, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2d, .spawnParam1 = WEAPON_INDEX(ITEM_ID_RONGINUS_SPEAR) },
    { .x = 112, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd, .spawnParam1 = MANA_DROP_LARGE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir25Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_15 },
    { .x = 48, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = ITEM_CATEGORY_GOLD, .spawnParam1 = GOLD_DROP_100 },
    { .x = 208, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARC_DEMON },
    { .x = 128, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 1 },
    { .x = 288, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 1 },
    { .x = 464, .y = 192, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 80, .y = 440, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x1 },
    { .x = 464, .y = 576, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 240, .y = 728, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x94, .spawnParam1 = GOLD_DROP_1000 },
    { .x = 304, .y = 848, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 256, .y = 952, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x30, .spawnParam1 = WEAPON_INDEX(ITEM_ID_HANDGUN) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir26Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 88, .y = 104, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 152, .y = 104, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_CEILING, .spawnParam1 = 1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir27Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_6 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_7 },
    { .x = 232, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir28Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 160, .y = 216, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x50, .spawnParam1 = ITEM_ID_ANCIENT_BOOK_3 },
    { .x = 112, .y = 312, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_FLOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir29Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 48, .y = 216, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x95, .spawnParam1 = GOLD_DROP_2000 },
    { .x = 64, .y = 528, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 128, .y = 384, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 128, .y = 448, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_STILL },
    { .x = 208, .y = 656, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 256, .y = 272, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 272, .y = 536, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 336, .y = 384, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 368, .y = 688, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 384, .y = 80, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 128, .spawnParam1 = PLATFORM_RESERVOIR },
    { .x = 416, .y = 336, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 512, .y = 656, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 624, .y = 352, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 640, .y = 528, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 656, .y = 400, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES, .spawnParam0 = NEEDLES_BOBBING },
    { .x = 672, .y = 240, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir30Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 160, .y = 208, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 2 },
    { .x = 224, .y = 392, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 1, .spawnParam1 = OBJECT_FLAG_PARAM(FLAG_BLOCK_GONE_RESERVOIR_30) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir31Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 240, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_WORM },
    { .x = 400, .y = 88, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x49, .spawnParam1 = ARMOR_INDEX(ITEM_ID_RUNE_RING) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir32Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 176, .y = 120, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x26, .spawnParam1 = WEAPON_INDEX(ITEM_ID_OSAFUNE) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir33Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_12 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_13 },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_14 },
    { .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_TRIGGER_ZONE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 472, .y = 152, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x71, .spawnParam1 = ITEM_ID_SUPER_POTION },
    { .x = 418, .y = 160, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPARK_EMITTER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 80, .y = 768, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 400, .y = 1088, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPARK_EMITTER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x1 },
    { .x = 184, .y = 1136, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 416, .y = 1176, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x38, .spawnParam1 = ARMOR_INDEX(ITEM_ID_EVERSING) },
    { .x = 368, .y = 1184, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPARK_EMITTER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x2 },
    { .x = 208, .y = 1184, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROLLER, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir34Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_34, .spawnParam1 = LEGION_CORPSE_SPAWNER },
    { .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_34, .spawnParam1 = LEGION_CORPSE_WALKING },
    { .x = 48, .y = 136, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x96, .spawnParam1 = GOLD_DROP_2000 },
    { .x = 192, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 320, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 432, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 512, .y = 152, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 4 },
    { .x = 624, .y = 144, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 704, .y = 160, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 832, .y = 160, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 944, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir35Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_35, .spawnParam1 = LEGION_CORPSE_SPAWNER },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_35, .spawnParam1 = LEGION_CORPSE_WALKING },
    { .x = 80, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 160, .y = 256, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir36Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 64, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_36, .spawnParam1 = LEGION_CORPSE_WALKING },
    { .x = 120, .y = 168, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEGION_WALKING_CORPSE, .spawnParam0 = LEGION_CORPSE_PATH_RESERVOIR_36, .spawnParam1 = LEGION_CORPSE_SPAWNER },
    { .x = 232, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = BOSS_DOOR_OPEN, .spawnParam1 = BOSS_EVENT_LEGION },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir37Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 56, .y = 416, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = BOSS_DOOR_LOCKED, .spawnParam1 = BOSS_EVENT_LEGION },
    { .x = 256, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LEGION, .spawnParam0 = ENEMY_PARAM_BOSS },
    { .x = 456, .y = 416, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = BOSS_DOOR_LOCKED, .spawnParam1 = BOSS_EVENT_LEGION },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir38Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir42Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_15 },
    { .x = 144, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_FLOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir43Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_15 },
    { .x = 208, .y = 96, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 112, .y = 312, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 192, .y = 312, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_FLOOR },
    { .x = 160, .y = 312, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 6 },
    { .x = 128, .y = 440, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR },
    { .x = 144, .y = 536, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 5, .spawnParam1 = ENEMY_PARAM_SPAWNER },
    { .x = 112, .y = 632, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 5, .spawnParam1 = ENEMY_PARAM_SPAWNER },
    { .x = 64, .y = 672, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 144, .y = 760, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 5, .spawnParam1 = ENEMY_PARAM_SPAWNER },
    { .x = 48, .y = 792, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 6 },
    { .x = 112, .y = 872, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 128, .y = 952, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir44Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKY_FISH, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 192, .y = 184, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BIG_GOLEM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir45Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .x = 304, .y = 216, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR, .spawnParam0 = 2 },
    { .x = 112, .y = 280, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 384, .y = 328, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING, .spawnParam1 = 1 },
    { .x = 320, .y = 488, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 256, .y = 568, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 320, .y = 568, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 256, .y = 616, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = SLIME_ON_CEILING, .spawnParam1 = 1 },
    { .x = 192, .y = 696, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 192, .y = 696, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 288, .y = 696, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    { .x = 384, .y = 696, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .spawnParam0 = MERMAN_LEAPS_OUT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir46Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 64, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 88, .y = 104, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 120, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MANDRAGORA },
    { .x = 152, .y = 104, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = SLIME_ON_CEILING },
    { .x = 176, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir47Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 128, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 224, .y = 184, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NIGHTMARE, .spawnParam0 = NIGHTMARE_WITH_RIDER },
    { .x = 288, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 448, .y = 152, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 5, .spawnParam1 = ENEMY_PARAM_SPAWNER },
    { .x = 528, .y = 128, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_WORM },
    { .x = 664, .y = 168, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 5, .spawnParam1 = ENEMY_PARAM_SPAWNER },
    { .x = 736, .y = 152, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    { .x = 800, .y = 184, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NIGHTMARE, .spawnParam0 = NIGHTMARE_RIDERLESS },
    { .x = 896, .y = 152, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xd },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir49Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_9 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_10 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_11 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_12 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_13 },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_14 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir50Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_2 },
    { .x = 128, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir51Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 48, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x68, .spawnParam1 = ITEM_ID_HIGH_POTION },
    { .x = 120, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 12 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir52Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 120, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 12 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir53Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir54Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 112, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 192, .y = 112, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 208, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 304, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 320, .y = 112, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 720, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 768, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLAME_DEMON },
    { .x = 816, .y = 144, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 976, .y = 136, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x4b, .spawnParam1 = ARMOR_INDEX(ITEM_ID_GOLD_RING) },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sReservoir55Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_RESERVOIR_16 },
    { .x = 80, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 160, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 192, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 256, .y = 168, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 12 },
    { .x = 256, .y = 168, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 288, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 320, .y = 168, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 432, .y = 144, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 512, .y = 152, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 4, .spawnParam1 = PROP_DROP_LARGE_MANA },
    { .x = 656, .y = 144, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 672, .y = 160, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 704, .y = 160, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 768, .y = 168, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 784, .y = 144, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    { .x = 800, .y = 144, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 808, .y = 168, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 12 },
    { .x = 832, .y = 168, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RIPPER },
    { .x = 912, .y = 144, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xb },
    ROOM_ENTITY_LIST_END,
};
