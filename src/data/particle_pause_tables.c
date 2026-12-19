/*
 * Particle tables, the player flash, the pause menu backgrounds and page functions,
 * generated from the ROM.
 */
#include "types.h"
#include "data/engine_data.h"
#include "data/menu_data.h"
#include "data/graphics.h"

s32 AbilityMenu_Open(struct EwramData_EntityData *entity);
s32 AbilityMenu_Update(struct EwramData_EntityData *entity);
s32 BestiaryMenu_Open(struct EwramData_EntityData *entity);
s32 BestiaryMenu_Update(struct EwramData_EntityData *entity);
s32 ButtonConfigMenu_Open(struct EwramData_EntityData *entity);
s32 ButtonConfigMenu_Update(struct EwramData_EntityData *entity);
s32 EquipmentMenu_Open(struct EwramData_EntityData *entity);
s32 EquipmentMenu_Update(struct EwramData_EntityData *entity);
s32 ItemMenu_Open(struct EwramData_EntityData *entity);
s32 ItemMenu_Update(struct EwramData_EntityData *entity);
s32 SaveMenu_Open(struct EwramData_EntityData *entity);
s32 SaveMenu_Update(struct EwramData_EntityData *entity);
s32 SoulMenu_Open(struct EwramData_EntityData *entity);
s32 SoulMenu_Update(struct EwramData_EntityData *entity);

/* Particle effects: { sprite frame, lifetime } or an animation script. */
const struct ParticleAnimEntry sParticleAnimEntries[] = {
    { 0x36, 12 },
    { 0x35, 12 },
    { 0x34, 12 },
    { 0x0B, 12 },
    { .anim = (struct AnimScript *)sParticleAnimScript0 },
    { .anim = (struct AnimScript *)sParticleAnimScript1 },
    { .anim = (struct AnimScript *)sParticleAnimScript2 },
    { .anim = (struct AnimScript *)sParticleAnimScript3 },
    { .anim = (struct AnimScript *)sParticleAnimScript4 },
};

/* { sprite frame, duration, -, - } of the player flash (Effect_CreatePlayerFlash). */
const u8 sPlayerFlash0[] = {
    0x48, 0x3C, 0, 0,
};

const u8 *const sPlayerFlashInfo[] = {
    sPlayerFlash0,
};

const struct ParticleTemplate sParticleTemplateList0[19] = {
    { .animation = 12, .palette = 6, .layer = 13, .y = -8 },
    {
        .animation = 1,
        .palette = 7,
        .layer = 13,
        .lifetime = 2,
        .vy = -0x8000,
        .ay = 0x400,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 4,
        .vy = -0x4000,
        .ay = -0x200,
    },
    {
        .animation = 15,
        .palette = 7,
        .layer = 13,
        .lifetime = 5,
        .x = 4,
        .y = -2,
        .vx = 0x10000,
        .vy = -0x10000,
        .ax = -0x800,
        .ay = 0x1000,
    },
    {
        .animation = 15,
        .palette = 7,
        .layer = 13,
        .lifetime = 6,
        .x = -4,
        .y = -2,
        .vx = -0x10000,
        .vy = -0x10000,
        .ax = 0x800,
        .ay = 0x1000,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 6,
        .x = -0xE,
        .y = -2,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 7,
        .x = 0xE,
        .y = -2,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 15,
        .palette = 7,
        .layer = 13,
        .lifetime = 9,
        .x = 4,
        .y = -4,
        .vx = 0x8000,
        .vy = -0x18000,
        .ax = -0x800,
        .ay = 0x1000,
    },
    {
        .animation = 15,
        .palette = 7,
        .layer = 13,
        .lifetime = 10,
        .x = -4,
        .y = -4,
        .vx = -0x8000,
        .vy = -0x18000,
        .ax = 0x800,
        .ay = 0x1000,
    },
    {
        .palette = 7,
        .layer = 13,
        .lifetime = 10,
        .x = -6,
        .vy = -0x8000,
        .ay = -0x1000,
    },
    {
        .palette = 7,
        .layer = 13,
        .lifetime = 10,
        .x = 6,
        .vy = -0x8000,
        .ay = -0x1000,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 10,
        .vy = -0x8000,
        .ay = 0x100,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 11,
        .x = -8,
        .y = -4,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 12,
        .x = 8,
        .y = -4,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 14,
        .x = -0xA,
        .y = -0xA,
        .vy = -0xE000,
        .ay = 0x100,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 15,
        .x = 0xA,
        .y = -0xA,
        .vy = -0xE000,
        .ay = 0x100,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 18,
        .x = -6,
        .y = -0xC,
        .vy = -0xE000,
        .ay = 0x100,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 19,
        .x = 6,
        .y = -0xC,
        .vy = -0xE000,
        .ay = 0x100,
    },
    { .palette = 255 },
};

const struct ParticleTemplate sParticleTemplateList1[9] = {
    {
        .animation = 15,
        .palette = 7,
        .layer = 13,
        .lifetime = 1,
        .vy = -0x8000,
        .ay = 0x400,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 2,
        .vy = -0x4000,
        .ay = -0x200,
    },
    {
        .palette = 7,
        .layer = 13,
        .lifetime = 3,
        .x = 2,
        .y = -2,
        .vx = 0x8000,
        .vy = -0x8000,
        .ax = -0x800,
        .ay = 0x1000,
    },
    {
        .palette = 7,
        .layer = 13,
        .lifetime = 4,
        .x = -2,
        .y = -2,
        .vx = -0x8000,
        .vy = -0x8000,
        .ax = 0x800,
        .ay = 0x1000,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 5,
        .x = -4,
        .y = -2,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 5,
        .palette = 6,
        .layer = 13,
        .lifetime = 6,
        .x = 4,
        .y = -2,
        .vy = -0xA000,
        .ay = 0x200,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 15,
        .x = -6,
        .y = -8,
        .vy = -0x6000,
        .ay = 0x200,
    },
    {
        .animation = 4,
        .palette = 6,
        .layer = 13,
        .lifetime = 16,
        .x = 6,
        .y = -8,
        .vy = -0x6000,
        .ay = 0x200,
    },
    { .palette = 255 },
};

const struct ParticleTemplate *const sParticleTemplateLists[] = {
    sParticleTemplateList0,
    sParticleTemplateList1,
};

/* Background of the pause menu and of its pages (pauseMenuPage + 1). */
struct BgMapMetadata *const sPauseMenuBgMaps[] = {
    &sPauseMenuBgMap,
    &sSoulMenuBgMap,
    &sEquipmentMenuBgMap,
    &sItemMenuBgMap,
    &sPauseMenuPageBgMap,
    &sPauseMenuPageBgMap,
    &sButtonConfigMenuBgMap,
    &sPauseMenuPageBgMap,
};

s32 (*const sPauseMenuPageOpenFuncs[])(struct EwramData_EntityData *) = {
    SoulMenu_Open,
    EquipmentMenu_Open,
    ItemMenu_Open,
    AbilityMenu_Open,
    SaveMenu_Open,
    ButtonConfigMenu_Open,
    BestiaryMenu_Open,
};

s32 (*const sPauseMenuPageUpdateFuncs[])(struct EwramData_EntityData *) = {
    SoulMenu_Update,
    EquipmentMenu_Update,
    ItemMenu_Update,
    AbilityMenu_Update,
    SaveMenu_Update,
    ButtonConfigMenu_Update,
    BestiaryMenu_Update,
};
