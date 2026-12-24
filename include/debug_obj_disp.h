#ifndef DEBUG_OBJ_DISP_H
#define DEBUG_OBJ_DISP_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

struct DebugObjTestState {
    struct Entity *entities[2];
}; /* size = 0x8 */
s32 DebugObjDispTest_Run(s32 test);
void DebugObjDispTestSprite_Update(struct Entity *entity);
void DebugObjDispTest_Update(struct DebugObjTestState *state);
void DebugObjDispTest_Init(struct DebugObjTestState *state);
void DebugObjDispTest_Exit(struct DebugObjTestState *state);
void DebugObjDispTestDummy_Update(struct Entity *entity);

#endif /* DEBUG_OBJ_DISP_H */
