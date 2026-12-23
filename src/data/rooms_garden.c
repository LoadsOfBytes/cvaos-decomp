/*
 * Floating Garden (AREA_GARDEN): the rooms of sGardenRooms and their entity lists.
 * Room names: sGardenNN = room NN of the Floating Garden.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08517214-0x0851838c). Zero fields are left out.
 */
#include "types.h"
#include "structs/ewram.h"
#include "data/rooms.h"
#include "constants/enemy_ids.h"
#include "constants/areas.h"
#include "constants/item_categories.h"
#include "constants/item_ids.h"
#include "constants/room_entities.h"
#include "constants/soul_types.h"
#include "constants/bg_scroll_modes.h"
#include "constants/room_display.h"
#include "constants/bg_palette_cycles.h"
#include "constants/event_scenes.h"
#include "constants/game_state_flags.h"

extern struct RoomBgDimensions sRoomBgMap_081397CC;
extern struct RoomBgDimensions sRoomBgMap_08139ADC;
extern struct RoomBgDimensions sRoomBgMap_08139DEC;
extern struct RoomBgDimensions sRoomBgMap_0813A0FC;
extern struct RoomBgDimensions sRoomBgMap_0813A40C;
extern struct RoomBgDimensions sRoomBgMap_0813A71C;
extern struct RoomBgDimensions sRoomBgMap_0813AA2C;
extern struct RoomBgDimensions sRoomBgMap_0813AD3C;
extern struct RoomBgDimensions sRoomBgMap_0813ADCC;
extern struct RoomBgDimensions sRoomBgMap_0813B0DC;
extern struct RoomBgDimensions sRoomBgMap_0813B3EC;
extern struct RoomBgDimensions sRoomBgMap_0813B47C;
extern struct RoomBgDimensions sRoomBgMap_0813BC8C;
extern struct RoomBgDimensions sRoomBgMap_0813C49C;
extern struct RoomBgDimensions sRoomBgMap_0813C52C;
extern struct RoomBgDimensions sRoomBgMap_0813C83C;
extern struct RoomBgDimensions sRoomBgMap_0813CB4C;
extern struct RoomBgDimensions sRoomBgMap_0813CBDC;
extern struct RoomBgDimensions sRoomBgMap_0813CCEC;
extern struct RoomBgDimensions sRoomBgMap_0813CD7C;
extern struct RoomBgDimensions sRoomBgMap_0813CE0C;
extern struct RoomBgDimensions sRoomBgMap_0813CE9C;
extern struct RoomBgDimensions sRoomBgMap_0813CF2C;
extern struct RoomBgDimensions sRoomBgMap_0813CFBC;
extern struct RoomBgDimensions sRoomBgMap_0813D44C;
extern struct RoomBgDimensions sRoomBgMap_0813D8DC;
extern struct RoomBgDimensions sRoomBgMap_0813D96C;
extern struct RoomBgDimensions sRoomBgMap_0813DDFC;
extern struct RoomBgDimensions sRoomBgMap_0813E28C;
extern struct RoomBgDimensions sRoomBgMap_0813E31C;
extern struct RoomBgDimensions sRoomBgMap_0813E7AC;
extern struct RoomBgDimensions sRoomBgMap_0813EC3C;
extern struct RoomBgDimensions sRoomBgMap_0813ECCC;
extern struct RoomBgDimensions sRoomBgMap_0813ED5C;
extern struct RoomBgDimensions sRoomBgMap_0815D17C;
extern struct RoomBgDimensions sRoomBgMap_0815D20C;
extern struct RoomBgDimensions sRoomBgMap_0815D29C;
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom0;
extern struct RoomDefinition sClockTower34;
extern struct RoomDefinition sCorridor27;
extern struct RoomDefinition sGarden00;
extern struct RoomDefinition sGarden01;
extern struct RoomDefinition sGarden02;
extern struct RoomDefinition sGarden03;
extern struct RoomDefinition sGarden04;
extern struct RoomDefinition sGarden05;
extern struct RoomDefinition sGarden06;
extern struct RoomDefinition sGarden07;
extern struct RoomDefinition sGarden08;
extern struct RoomDefinition sGarden09;
extern struct RoomDefinition sGarden10;
extern struct RoomDefinition sGarden11;
extern struct RoomDefinition sGarden12;
extern struct RoomDefinition sGarden13;
extern struct RoomEntityRecord sChaoticRealmPortalDestinationRoom0Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sGarden00Entities[];
extern struct RoomEntityRecord sGarden01Entities[];
extern struct RoomEntityRecord sGarden02Entities[];
extern struct RoomEntityRecord sGarden03Entities[];
extern struct RoomEntityRecord sGarden04Entities[];
extern struct RoomEntityRecord sGarden05Entities[];
extern struct RoomEntityRecord sGarden06Entities[];
extern struct RoomEntityRecord sGarden07Entities[];
extern struct RoomEntityRecord sGarden08Entities[];
extern struct RoomEntityRecord sGarden09Entities[];
extern struct RoomEntityRecord sGarden10Entities[];
extern struct RoomEntityRecord sGarden13Entities[];
extern u32 sRoomGfx_08119870[];
extern u32 sRoomGfx_08119A18[];
extern u32 sRoomGfx_08119A20[];
extern u32 sRoomGfx_08119A28[];
extern u32 sRoomGfx_08119A30[];
extern u32 sRoomGfx_08119A38[];
extern u32 sRoomGfx_08119A40[];
extern u32 sRoomGfx_08119A48[];
extern u32 sRoomGfx_08119A50[];
extern u32 sRoomGfx_08119A58[];
extern u32 sRoomGfx_08119A60[];
extern u32 sRoomPalette_08119C10[];
extern u32 sRoomPalette_0811BAB4[];

/* Room 0: map cell (23, 17), 3 x 2 screens. Enemies: Imp, Red Crow, Gorgon. */
struct RoomBgLayerDefinition sGarden00Layers[] = {
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_08139ADC },  /* BG1 */
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_081397CC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_08139DEC },  /* BG3 */
};

struct RoomResourceLoad sGarden00Gfx[] = {
    { sRoomGfx_08119A18, 16, 0, 4 },
    { sRoomGfx_08119A20, 20, 0, 4 },
    { sRoomGfx_08119A28, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden00Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden00Exits[] = {
    { .destination = &sGarden13, .cellX = -1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden02, .cellX = 3 },
    { .destination = &sGarden01, .cellY = 2 },
    { .destination = &sGarden01, .cellX = 1, .cellY = 2, .cameraX = 256 },
    { .destination = &sGarden02, .cellX = 3, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sGarden00 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden00Layers,
    .graphicsLoads = sGarden00Gfx,
    .paletteLoads = sGarden00Palettes,
    .entityRecords = sGarden00Entities,
    .roomParts = sGarden00Exits,
    .roomPartCount = 0x5,
    .mapX = 23,
    .mapY = 17,
};

/* Room 1: map cell (23, 19), 3 x 2 screens. Enemies: Cockatrice. */
struct RoomBgLayerDefinition sGarden01Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813A40C },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813A0FC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG3CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813A71C },  /* BG3 */
};

struct RoomResourceLoad sGarden01Gfx[] = {
    { sRoomGfx_08119A18, 16, 0, 4 },
    { sRoomGfx_08119A20, 20, 0, 4 },
    { sRoomGfx_08119A28, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden01Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden01Exits[] = {
    { .destination = &sGarden00, .cellY = -1, .entryYOffset = 0x30, .cameraY = 256 },
    { .destination = &sGarden00, .cellX = 1, .cellY = -1, .entryYOffset = 0x30, .cameraX = 256, .cameraY = 256 },
    { .destination = &sGarden03, .cellX = 3 },
    { .destination = &sCorridor27, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sGarden03, .cellX = 3, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sGarden01 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden01Layers,
    .graphicsLoads = sGarden01Gfx,
    .paletteLoads = sGarden01Palettes,
    .entityRecords = sGarden01Entities,
    .roomParts = sGarden01Exits,
    .roomPartCount = 0x5,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 23,
    .mapY = 19,
};

/* Room 2: map cell (26, 17), 3 x 2 screens. Enemies: Red Crow, Gorgon. */
struct RoomBgLayerDefinition sGarden02Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813AA2C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813AD3C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813ADCC },  /* BG3 */
};

struct RoomResourceLoad sGarden02Gfx[] = {
    { sRoomGfx_08119A18, 16, 0, 4 },
    { sRoomGfx_08119A20, 20, 0, 4 },
    { sRoomGfx_08119A28, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden02Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden02Exits[] = {
    { .destination = &sGarden00, .cellX = -1, .cameraX = 528 },
    { .destination = &sGarden08, .cellX = 3, .cameraY = 256 },
    { .destination = &sGarden00, .cellX = -1, .cellY = 1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden03, .cellY = 2 },
    { .destination = &sGarden03, .cellX = 1, .cellY = 2, .cameraX = 256 },
};

struct RoomDefinition sGarden02 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden02Layers,
    .graphicsLoads = sGarden02Gfx,
    .paletteLoads = sGarden02Palettes,
    .entityRecords = sGarden02Entities,
    .roomParts = sGarden02Exits,
    .roomPartCount = 0x5,
    .mapX = 26,
    .mapY = 17,
};

/*
 * Room 3: map cell (26, 19), 3 x 2 screens. Enemies: Red Crow, Dead Warrior,
 * Cockatrice. Items: Castle Map 3.
 */
struct RoomBgLayerDefinition sGarden03Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813B0DC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813B3EC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_FIT, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813B47C },  /* BG3 */
};

struct RoomResourceLoad sGarden03Gfx[] = {
    { sRoomGfx_08119A18, 16, 0, 4 },
    { sRoomGfx_08119A20, 20, 0, 4 },
    { sRoomGfx_08119A28, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden03Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden03Exits[] = {
    { .destination = &sGarden02, .cellY = -1, .entryYOffset = 0x30, .cameraY = 256 },
    { .destination = &sGarden01, .cellX = -1, .cameraX = 528 },
    { .destination = &sGarden02, .cellX = 1, .cellY = -1, .entryYOffset = 0x30, .cameraX = 256, .cameraY = 256 },
    { .destination = &sGarden01, .cellX = -1, .cellY = 1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden12, .cellX = 3, .cellY = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sGarden03 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden03Layers,
    .graphicsLoads = sGarden03Gfx,
    .paletteLoads = sGarden03Palettes,
    .entityRecords = sGarden03Entities,
    .roomParts = sGarden03Exits,
    .roomPartCount = 0x5,
    .mapX = 26,
    .mapY = 19,
};

/*
 * Room 4: map cell (5, 4), 4 x 4 screens. Enemies: Bone Pillar, Dead
 * Warrior, Mandragora. Items: gold, gold.
 */
struct RoomBgLayerDefinition sGarden04Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0813BC8C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0813C49C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813C52C },  /* BG3 */
};

struct RoomResourceLoad sGarden04Gfx[] = {
    { sRoomGfx_08119A48, 16, 0, 4 },
    { sRoomGfx_08119A50, 20, 0, 4 },
    { sRoomGfx_08119A58, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden04Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 32, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden04Exits[] = {
    { .destination = &sGarden08, .cellX = -1, .cellY = 2, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden05, .cellX = 4, .cellY = 2 },
};

struct RoomDefinition sGarden04 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden04Layers,
    .graphicsLoads = sGarden04Gfx,
    .paletteLoads = sGarden04Palettes,
    .entityRecords = sGarden04Entities,
    .roomParts = sGarden04Exits,
    .roomPartCount = 0x2,
    .mapX = 5,
    .mapY = 4,
};

/* Room 5: map cell (19, 0), 3 x 2 screens. Enemies: Altair, Kicker Skeleton. */
struct RoomBgLayerDefinition sGarden05Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813C83C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813CB4C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813CBDC },  /* BG3 */
};

struct RoomResourceLoad sGarden05Gfx[] = {
    { sRoomGfx_08119A30, 16, 0, 4 },
    { sRoomGfx_08119A38, 20, 0, 4 },
    { sRoomGfx_08119A40, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden05Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden05Exits[] = {
    { .destination = &sGarden04, .cellX = -1, .cameraX = 784, .cameraY = 512 },
    { .destination = &sGarden09, .cellX = 3, .cameraY = 256 },
    { .destination = &sGarden11, .cellY = 1, .entryXOffset = 224, .entryYOffset = 0xffd0 },
    { .destination = &sGarden07, .cellX = 2, .cellY = 2, .entryXOffset = 65520, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sGarden05 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden05Layers,
    .graphicsLoads = sGarden05Gfx,
    .paletteLoads = sGarden05Palettes,
    .entityRecords = sGarden05Entities,
    .roomParts = sGarden05Exits,
    .roomPartCount = 0x4,
    .mapX = 19,
    .mapY = 0,
};

/* Room 6: map cell (19, 2), 2 x 1 screens. Enemies: Belmont. */
struct RoomBgLayerDefinition sGarden06Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CCEC },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CD7C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CE0C },  /* BG3 */
};

struct RoomResourceLoad sGarden06Gfx[] = {
    { sRoomGfx_08119A30, 16, 0, 4 },
    { sRoomGfx_08119A38, 20, 0, 4 },
    { sRoomGfx_08119A40, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden06Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden06Exits[] = {
    { .destination = &sChaoticRealmPortalDestinationRoom0, .cellX = -1, .entryYOffset = 0xffd0 },
    { .destination = &sGarden07, .cellX = 2, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sGarden06 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden06Layers,
    .graphicsLoads = sGarden06Gfx,
    .paletteLoads = sGarden06Palettes,
    .entityRecords = sGarden06Entities,
    .roomParts = sGarden06Exits,
    .roomPartCount = 0x2,
    .mapX = 19,
    .mapY = 2,
};

/* Room 7: map cell (21, 2), 1 x 1 screen. */
struct RoomBgLayerDefinition sGarden07Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CF2C },  /* BG1 */
    { .layer = 27, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CFBC },  /* BG3 */
};

struct RoomResourceLoad sGarden07Gfx[] = {
    { sRoomGfx_08119A30, 16, 0, 4 },
    { sRoomGfx_08119A38, 20, 0, 4 },
    { sRoomGfx_08119A40, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden07Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden07Exits[] = {
    { .destination = &sGarden05, .cellY = -1, .entryYOffset = 0x30, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden06, .cellX = -1, .entryYOffset = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sGarden07 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden07Layers,
    .graphicsLoads = sGarden07Gfx,
    .paletteLoads = sGarden07Palettes,
    .entityRecords = sGarden07Entities,
    .roomParts = sGarden07Exits,
    .roomPartCount = 0x2,
    .mapX = 21,
    .mapY = 2,
};

/* Room 8: map cell (33, 1), 3 x 3 screens. Enemies: Devil, Dead Warrior. */
struct RoomBgLayerDefinition sGarden08Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813D44C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813D8DC },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813D96C },  /* BG3 */
};

struct RoomResourceLoad sGarden08Gfx[] = {
    { sRoomGfx_08119A48, 16, 0, 4 },
    { sRoomGfx_08119A50, 20, 0, 4 },
    { sRoomGfx_08119A58, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden08Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 32, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden08Exits[] = {
    { .destination = &sGarden02, .cellX = -1, .cellY = 1, .cameraX = 528 },
    { .destination = &sGarden04, .cellX = 3, .cellY = 1, .cameraY = 512 },
};

struct RoomDefinition sGarden08 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden08Layers,
    .graphicsLoads = sGarden08Gfx,
    .paletteLoads = sGarden08Palettes,
    .entityRecords = sGarden08Entities,
    .roomParts = sGarden08Exits,
    .roomPartCount = 0x2,
    .mapX = 33,
    .mapY = 1,
};

/*
 * Room 9: map cell (46, 9), 3 x 3 screens. Enemies: Disc Armor, Manticore.
 * Items: gold.
 */
struct RoomBgLayerDefinition sGarden09Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813DDFC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813E28C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813E31C },  /* BG3 */
};

struct RoomResourceLoad sGarden09Gfx[] = {
    { sRoomGfx_08119A48, 16, 0, 4 },
    { sRoomGfx_08119A50, 20, 0, 4 },
    { sRoomGfx_08119A58, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden09Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 32, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden09Exits[] = {
    { .destination = &sGarden10, .cellX = -1, .cellY = 1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden13, .cellX = 3, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sGarden09 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden09Layers,
    .graphicsLoads = sGarden09Gfx,
    .paletteLoads = sGarden09Palettes,
    .entityRecords = sGarden09Entities,
    .roomParts = sGarden09Exits,
    .roomPartCount = 0x2,
    .mapX = 46,
    .mapY = 9,
};

/*
 * Room 10: map cell (41, 6), 3 x 3 screens. Enemies: Werewolf, Devil. Items:
 * gold.
 */
struct RoomBgLayerDefinition sGarden10Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813E7AC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813EC3C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813ECCC },  /* BG3 */
};

struct RoomResourceLoad sGarden10Gfx[] = {
    { sRoomGfx_08119A48, 16, 0, 4 },
    { sRoomGfx_08119A50, 20, 0, 4 },
    { sRoomGfx_08119A58, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden10Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 32, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden10Exits[] = {
    { .destination = &sClockTower34, .cellX = -1, .cellY = 1, .entryYOffset = 0xffd0 },
    { .destination = &sGarden05, .cellX = 3, .cellY = 1 },
};

struct RoomDefinition sGarden10 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden10Layers,
    .graphicsLoads = sGarden10Gfx,
    .paletteLoads = sGarden10Palettes,
    .entityRecords = sGarden10Entities,
    .roomParts = sGarden10Exits,
    .roomPartCount = 0x2,
    .mapX = 41,
    .mapY = 6,
};

/* Room 11: map cell (19, 1), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sGarden11Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SAVE_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sGarden11Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden11Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sGarden11Exits[] = {
    { .destination = &sGarden05, .cellX = 1, .cameraX = 256, .cameraY = 256 },
};

struct RoomDefinition sGarden11 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden11Layers,
    .graphicsLoads = sGarden11Gfx,
    .paletteLoads = sGarden11Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sGarden11Exits,
    .roomPartCount = 0x1,
    .mapX = 19,
    .mapY = 1,
};

/* Room 12: map cell (29, 20), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sGarden12Layers[] = {
    { .layer = 22, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_SAVE_ROOM, .control = ROOM_BG2CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sGarden12Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden12Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sGarden12Exits[] = {
    { .destination = &sGarden03, .cellX = -1, .cameraX = 528, .cameraY = 256 },
};

struct RoomDefinition sGarden12 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden12Layers,
    .graphicsLoads = sGarden12Gfx,
    .paletteLoads = sGarden12Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sGarden12Exits,
    .roomPartCount = 0x1,
    .mapX = 29,
    .mapY = 20,
};

/*
 * Room 13: map cell (12, 2), 3 x 3 screens. Enemies: Werewolf, Golem, Disc
 * Armor. Items: gold.
 */
struct RoomBgLayerDefinition sGarden13Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813DDFC },  /* BG1 */
    { .layer = 27, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG2CNT, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0813E28C },  /* BG2 */
    { .layer = 31, .scrollMode = BG_SCROLL_SKY_BANDS, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813E31C },  /* BG3 */
};

struct RoomResourceLoad sGarden13Gfx[] = {
    { sRoomGfx_08119A48, 16, 0, 4 },
    { sRoomGfx_08119A50, 20, 0, 4 },
    { sRoomGfx_08119A58, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sGarden13Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 32, 10 },
    { NULL },
};

struct RoomTransitionPart sGarden13Exits[] = {
    { .destination = &sGarden09, .cellX = -1, .cellY = 1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sGarden00, .cellX = 3, .cellY = 1 },
};

struct RoomDefinition sGarden13 = {
    .displayControl = ROOM_DISPCNT,
    .definitionChainMarker = 0xffff,
    .bgLayers = sGarden13Layers,
    .graphicsLoads = sGarden13Gfx,
    .paletteLoads = sGarden13Palettes,
    .entityRecords = sGarden13Entities,
    .roomParts = sGarden13Exits,
    .roomPartCount = 0x2,
    .mapX = 12,
    .mapY = 2,
};

/*
 * Room 14 (sChaoticRealmPortalDestinationRoom0): map cell (26, 1), 1 x 1
 * screen.
 */
struct RoomBgLayerDefinition sChaoticRealmPortalDestinationRoom0Layers[] = {
    { .layer = 22, .scrollMode = BG_SCROLL_WITH_BG1, .control = ROOM_BG1CNT, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813ED5C },  /* BG1 */
    { .layer = 6, .scrollMode = BG_SCROLL_SPIN_AFTER_JULIUS, .control = ROOM_BG2CNT_AFFINE, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CE9C },  /* BG2 */
    { .layer = 31, .control = ROOM_BG3CNT, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChaoticRealmPortalDestinationRoom0Gfx[] = {
    { sRoomGfx_08119A30, 16, 0, 4 },
    { sRoomGfx_08119A38, 20, 0, 4 },
    { sRoomGfx_08119A40, 24, 0, 4 },
    { sRoomGfx_08119A60, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sChaoticRealmPortalDestinationRoom0Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sChaoticRealmPortalDestinationRoom0Exits[] = {
    { .destination = &sGarden06, .cellX = 1, .entryYOffset = 0xffd0 },
};

struct RoomDefinition sChaoticRealmPortalDestinationRoom0 = {
    .displayControl = ROOM_DISPCNT_AFFINE,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChaoticRealmPortalDestinationRoom0Layers,
    .graphicsLoads = sChaoticRealmPortalDestinationRoom0Gfx,
    .paletteLoads = sChaoticRealmPortalDestinationRoom0Palettes,
    .entityRecords = sChaoticRealmPortalDestinationRoom0Entities,
    .roomParts = sChaoticRealmPortalDestinationRoom0Exits,
    .roomPartCount = 0x1,
    .blendControl = ROOM_BLDCNT_BG2,
    .mapX = 26,
    .mapY = 1,
};

struct RoomEntityRecord sGarden00Entities[] = {
    { .x = 80, .y = 368, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 140, .y = 180, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_CROW },
    { .x = 192, .y = 224, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 416, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 240, .y = 175, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 240, .y = 399, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 320, .y = 174, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 336, .y = 175, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 368, .y = 223, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    { .x = 432, .y = 399, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 496, .y = 144, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 512, .y = 447, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    { .x = 528, .y = 175, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 576, .y = 416, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 224, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 624, .y = 175, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 624, .y = 399, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden01Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ROOM_EFFECT_PALETTE_CYCLE, .spawnParam1 = BG_PALETTE_CYCLE_GARDEN },
    { .x = 8, .y = 416, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 80, .y = 175, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 128, .y = 192, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 80, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 176, .y = 175, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 224, .y = 224, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 416, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 320, .y = 223, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_COCKATRICE },
    { .x = 320, .y = 447, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_COCKATRICE },
    { .x = 368, .y = 175, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 384, .y = 80, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 192, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 464, .y = 175, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 512, .y = 336, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 224, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 560, .y = 175, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 608, .y = 416, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_GARDEN_ANIMATED_PROP, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden02Entities[] = {
    { .x = 144, .y = 175, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 131, .y = 198, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_CROW },
    { .x = 240, .y = 175, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 240, .y = 399, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 248, .y = 447, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    { .x = 400, .y = 399, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 448, .y = 223, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 592, .y = 399, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 592, .y = 447, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GORGON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden03Entities[] = {
    { .x = 128, .y = 192, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 96, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 184, .y = 216, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x52, .spawnParam1 = ITEM_ID_CASTLE_MAP_3 },
    { .x = 208, .y = 175, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 273, .y = 384, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_CROW },
    { .x = 288, .y = 447, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_WARRIOR },
    { .x = 336, .y = 354, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_CROW },
    { .x = 384, .y = 416, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 96, .spawnParam1 = PLATFORM_GARDEN },
    { .x = 528, .y = 175, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 529, .y = 384, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_CROW },
    { .x = 624, .y = 175, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 624, .y = 223, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_COCKATRICE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_DRIFTING_CLOUDS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x4 },
    { .x = 136, .y = 687, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 192, .y = 328, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x9b, .spawnParam1 = GOLD_DROP_1000 },
    { .x = 200, .y = 136, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 240, .y = 335, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 4 },
    { .x = 328, .y = 559, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 328, .y = 687, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 328, .y = 815, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 328, .y = 136, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 336, .y = 607, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_WARRIOR },
    { .x = 392, .y = 159, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 2 },
    { .x = 456, .y = 136, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 512, .y = 607, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_WARRIOR },
    { .x = 512, .y = 863, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MANDRAGORA },
    { .x = 584, .y = 136, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 648, .y = 159, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 2 },
    { .x = 696, .y = 559, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 696, .y = 687, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 696, .y = 815, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 704, .y = 607, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_WARRIOR },
    { .x = 712, .y = 136, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 776, .y = 335, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 4 },
    { .x = 832, .y = 328, .spawnIndex = 22, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x9c, .spawnParam1 = GOLD_DROP_1000 },
    { .x = 840, .y = 136, .spawnIndex = 23, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 888, .y = 694, .spawnIndex = 24, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden05Entities[] = {
    { .y = 96, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ALTAIR, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam1 = ALTAIR_CARRIES_RIPPER },
    { .x = 136, .y = 143, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 296, .y = 143, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 456, .y = 143, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 503, .y = 431, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KICKER_SKELETON },
    { .x = 616, .y = 143, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 384, .y = 192, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 384, .spawnParam1 = PLATFORM_GARDEN_2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = EVENT_SCENE_JULIUS_BATTLE_MUSIC },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = BOSS_DOOR_LOCKED, .spawnParam1 = BOSS_EVENT_JULIUS },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_DEBRIS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x3 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_DEBRIS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x2 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_DEBRIS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x1 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_DEBRIS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_PROP, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_PROP, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x1 },
    { .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_JULIUS_ARENA_PROP, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x2 },
    { .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LEAF_SPAWNER, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    { .x = 288, .y = 175, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BELMONT, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = ENEMY_PARAM_BOSS },
    { .x = 504, .y = 160, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = BOSS_DOOR_LOCKED, .spawnParam1 = BOSS_EVENT_JULIUS },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden07Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BARRIER_DOOR },
    { .x = 112, .y = 80, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 166, .spawnParam1 = PLATFORM_GARDEN_2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_DRIFTING_CLOUDS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x4 },
    { .x = 136, .y = 415, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 200, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 351, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 527, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 328, .y = 135, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 384, .y = 399, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEVIL },
    { .x = 384, .y = 575, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_WARRIOR },
    { .x = 456, .y = 135, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 351, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 472, .y = 527, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 584, .y = 135, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 632, .y = 415, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_DRIFTING_CLOUDS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x4 },
    { .x = 136, .y = 415, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 200, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 351, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 328, .y = 135, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 360, .y = 527, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 384, .y = 399, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 384, .y = 575, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MANTICORE },
    { .x = 392, .y = 152, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x98, .spawnParam1 = GOLD_DROP_500 },
    { .x = 408, .y = 527, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 456, .y = 135, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc, .spawnParam1 = MANA_DROP_LARGE },
    { .x = 472, .y = 351, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 584, .y = 135, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 632, .y = 415, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_DRIFTING_CLOUDS, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 0x4 },
    { .x = 136, .y = 415, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 200, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 351, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 575, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 328, .y = 135, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 336, .y = 399, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 360, .y = 527, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 384, .y = 432, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEVIL },
    { .x = 392, .y = 152, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x99, .spawnParam1 = GOLD_DROP_500 },
    { .x = 408, .y = 527, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 432, .y = 399, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 456, .y = 135, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 351, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 575, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 584, .y = 135, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 632, .y = 415, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sGarden13Entities[] = {
    { .x = 136, .y = 415, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 200, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 351, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 527, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 296, .y = 575, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 328, .y = 135, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 384, .y = 399, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GOLEM },
    { .x = 384, .y = 575, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 392, .y = 152, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x9a, .spawnParam1 = GOLD_DROP_500 },
    { .x = 456, .y = 135, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 351, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 527, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 472, .y = 575, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREWOLF },
    { .x = 584, .y = 135, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 632, .y = 415, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChaoticRealmPortalDestinationRoom0Entities[] = {
    { .x = 16, .y = 152, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .spawnParam0 = 15 },
    { .x = 112, .y = 48, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .spawnParam0 = 16 },
    { .x = 112, .y = 104, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CHAOTIC_REALM_PORTAL, .flags = ROOM_ENTITY_SPAWN_ON_ENTRY },
    ROOM_ENTITY_LIST_END,
};
