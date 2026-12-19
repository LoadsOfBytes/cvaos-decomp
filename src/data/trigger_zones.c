/*
 * Trigger zones (object 0x0C, list spawnParam0), generated from the ROM: rectangles
 * in room pixels; while the player is inside one, sTriggerZoneTriggerFuncs[type] runs.
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"

void TriggerZone_ApplyTriggerVelocity(struct EwramData_EntityData *entity, struct TriggerZoneTrigger *trigger);
void TriggerZone_SetPlayerTriggerFlag(struct EwramData_EntityData *entity, struct TriggerZoneTrigger *trigger);
void TriggerZone_LaunchPlayerTrigger(struct EwramData_EntityData *entity, struct TriggerZoneTrigger *trigger);

struct TriggerZoneTrigger sTriggerZone0Triggers[] = {
    { .type = TRIGGER_ZONE_LAUNCH, .x = 0x158, .y = 0x440, .width = 0x30, .height = 0x90 },
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x178, .y = 0xA0, .width = 0x40, .height = 0x3A0 },
    { .type = TRIGGER_ZONE_END },
};

struct TriggerZoneTrigger sTriggerZone1Triggers[] = {
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x58, .y = 0x190, .width = 0x28, .height = 0x110 },
    { .type = TRIGGER_ZONE_VELOCITY, .value = 0x8000, .x = 0x200, .y = 0x190, .width = 0x60, .height = 0x60 },
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x200, .y = 0x1C0, .width = 0x40, .height = 0x80 },
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x2A0, .y = 0x250, .width = 0x30, .height = 0x60 },
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x2D0, .y = 0x210, .width = 0x30, .height = 0x90 },
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x480, .y = 0x190, .width = 0x30, .height = 0xE0 },
    { .type = TRIGGER_ZONE_END },
};

struct TriggerZoneTrigger sTriggerZone2Triggers[] = {
    { .type = TRIGGER_ZONE_PLAYER_FLAG, .x = 0x58, .y = 0x2F0, .width = 0x28, .height = 0x70 },
    { .type = TRIGGER_ZONE_END },
};

struct TriggerZoneTrigger *sTriggerZoneTriggerLists[] = {
    sTriggerZone0Triggers,
    sTriggerZone1Triggers,
    sTriggerZone2Triggers,
};

void (*sTriggerZoneTriggerFuncs[])(struct EwramData_EntityData *, struct TriggerZoneTrigger *) = {
    [TRIGGER_ZONE_VELOCITY] = TriggerZone_ApplyTriggerVelocity,
    [TRIGGER_ZONE_PLAYER_FLAG] = TriggerZone_SetPlayerTriggerFlag,
    [TRIGGER_ZONE_LAUNCH] = TriggerZone_LaunchPlayerTrigger,
};
