#ifndef AREA_PROPS_H
#define AREA_PROPS_H

/* Functions of object/area_props.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void ArenaAnimatedPropUpdate(struct Entity *entity);
extern void ArenaAnimatedPropCreate(struct Entity *entity);
extern void FlickeringFlameCreate(struct Entity *entity);
extern void FlickeringFlameUpdate(struct Entity *entity);
extern void LegionWalkingCorpseUpdate(struct Entity *entity);
extern void LegionWalkingCorpseCreate(struct Entity *entity);
extern void PopUpTrapCreate(struct Entity *entity);
extern void PopUpTrapUpdate(struct Entity *entity);
extern void PopUpTrapSmallCreate(struct Entity *entity);
extern void PopUpTrapSmallUpdate(struct Entity *entity);
extern void PopUpTrapLargeCreate(struct Entity *entity);
extern void PopUpTrapLargeUpdate(struct Entity *entity);
extern void GardenAnimatedPropCreate(struct Entity *entity);
extern void GardenAnimatedPropUpdate(struct Entity *entity);
extern void DriftingCloudsCreate(struct Entity *entity);
extern void DriftingCloudsUpdate(struct Entity *entity);
extern void ReactivePropCreate(struct Entity *entity);
extern void ReactivePropUpdate(struct Entity *entity);
extern void ProximityBurstCreate(struct Entity *entity);
extern void ProximityBurstUpdate(struct Entity *entity);
extern void JuliusArenaPropCreate(struct Entity *entity);
extern void JuliusArenaPropUpdate(struct Entity *entity);
extern void LeafSpawnerCreate(struct Entity *entity);
extern void LeafSpawnerUpdate(struct Entity *entity);
extern void JuliusArenaDebrisCreate(struct Entity *entity);
extern void JuliusArenaDebrisUpdate(struct Entity *entity);
extern void CrumblingPlatformCreate(struct Entity *entity);
extern void CrumblingPlatformUpdate(struct Entity *entity);
extern void SparkEmitterCreate(struct Entity *entity);
extern void SparkEmitterUpdate(struct Entity *entity);
extern void PendulumPlatformCreate(struct Entity *entity);
extern void PendulumPlatformUpdate(struct Entity *entity);

#endif /* AREA_PROPS_H */
