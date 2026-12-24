#ifndef SCENE_ENDING_H
#define SCENE_ENDING_H

/* Functions of event/scene_ending.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern s32 EventSceneEnding_PlayTransformation(struct Entity *entity);
extern void EventSceneEnding_SpawnFloatingFragment(struct Entity *owner, s16 x, s16 y, s32 alternate);
extern void EventSceneEndingEmitterA_Update(struct Entity *entity);
extern void EventSceneEndingEmitterB_Update(struct Entity *entity);
extern void EventSceneEndingEmitterC_Update(struct Entity *entity);
extern void EventSceneEndingEmitterD_Update(struct Entity *entity);
extern void EventSceneEndingEmitterE_Update(struct Entity *entity);
extern void EventSceneEndingPieceEmitter_Update(struct Entity *entity);
extern void EventSceneEnding_CreateCenterEffect(struct Entity *owner);
extern void EventSceneEnding_CreateHalo(struct Entity *owner);
extern void EventSceneEnding_StepPaletteTransition(struct Entity *entity);
extern struct Entity *EventSceneEnding_SpawnDriftFragment(s16 x, s16 y, s32 reverse, s32 alternate);

#endif /* SCENE_ENDING_H */
