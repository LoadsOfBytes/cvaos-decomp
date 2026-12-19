/*
 * Solid-object callbacks of the trigger zone (object 0x0C), generated from the ROM.
 */
#include "types.h"
#include "data/object_data.h"

void SolidObject_NoCorrection();
void TriggerZone_GetCarryVelocity();

const struct SolidObjectCallbackStorage sTriggerZoneSolidCallbacks = {
    .flags = 1,
    .ceilingCorrection = SolidObject_NoCorrection,
    .floorCorrection = SolidObject_NoCorrection,
    .wallRightCorrection = SolidObject_NoCorrection,
    .wallLeftCorrection = SolidObject_NoCorrection,
    .push = TriggerZone_GetCarryVelocity,
};

/* Four bytes between the callbacks and sRoomDecorationVariant0AnimScript0;
 * nothing in the ROM refers to them. */
const u8 sTriggerZoneUnusedBytes[] = { 0xF0, 0x06, 0x20, 0x12 };
