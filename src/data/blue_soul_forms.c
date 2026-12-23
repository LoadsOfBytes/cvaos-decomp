/*
 * Blue soul transformations (Devil, Manticore, Curly) and the poses of the Creaking
 * Skull soul, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/player_data.h"
#include "constants/attack_attributes.h"

void SkillBlueSoulForm2Update(struct EwramData_EntityData *);
void SkillDevilManticoreSparksUpdate(struct EwramData_EntityData *);

const struct BlueSoulForm sBlueSoulForms[3] = {
    {
        .func = SkillDevilManticoreSparksUpdate,
        .baseAttack = 0x3C,
        .attackAttributes = ATTACK_ATTR_SLASH,
        .song = 0x1B1,
    },
    {
        .func = SkillDevilManticoreSparksUpdate,
        .baseAttack = 0x46,
        .song = 0x1B2,
    },
    {
        .func = SkillBlueSoulForm2Update,
        .baseAttack = 0x32,
        .attackAttributes = ATTACK_ATTR_SLASH,
        .song = 0x1B0,
    },
};

/* Four hit boxes after the forms; nothing refers to them. */
const u32 sBlueSoulFormsUnusedBoxes[] = {
    HITBOX(16, -32, 16, 32),
    HITBOX(-24, -40, 48, 40),
    HITBOX(-4, -4, 8, 8),
    HITBOX(-8, -8, 16, 16),
};

/* Creaking Skull soul poses, read as struct SkullFrame (blue_souls.c) followed by the
 * angles of the three body segments: { duration, sprite frame, angle 1, angle 2, angle 3 }. */
const u16 sSkillCreakingSkullAngles[][5] = {
    { 0x10, 0, 0xE000, 0x2000, 0x5800 },
    { 0x10, 0, 0xE600, 0x1400, 0x5000 },
    { 0x10, 0, 0xF000, 0x4000, 0x8000 },
    { 0x18, 0, 0x800, 0x6000, 0xA000 },
    { 0x10, 0, 0xC00, 0x6800, 0xA800 },
    { 6, 1, 0, 0x5000, 0x8000 },
    { 0xC, 1, 0xF800, 0x400, 0x800 },
    { 0x20, 0, 0xF600, 0, 0xA00 },
};
