#ifndef SCENES_TALK_ENDING_H
#define SCENES_TALK_ENDING_H

/* Functions of event/scenes_talk_ending.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void EventSceneEnding_UploadFrame(void);
extern void EventSceneEndingFlash_Update(struct Entity *entity);
extern void EventSceneEndingEffect_UpdateBallistic(struct Entity *entity);
extern void EventSceneEndingEffect_UpdateSpinning(struct Entity *entity);
extern void EventSceneEndingEffect_UpdateSpinningKeepSlot(struct Entity *entity);
extern s32 Conversation_LoadNextText(void);
extern void Conversation_Reset(void);

#endif /* SCENES_TALK_ENDING_H */
