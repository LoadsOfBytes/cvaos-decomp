#ifndef ARM_CALLBACKS_H
#define ARM_CALLBACKS_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

struct Matrix2;

extern void __Obj_InstallCallbacks_from_thumb(void);
extern void Obj_BuildOamArm(void);

extern void (*gObjAffineGetMatrixFunc)(struct Matrix2 *, s32);
extern s32 (*gObjAffineGetFlipXFunc)(s32);
extern s32 (*gObjAffineGetFlipYFunc)(s32);
extern u16 *(*gObjAllocManyFunc)(u32);
extern void (*gObjAddToLayerFunc)(u16 *, u32);
extern void (*gMatrixMultiplyVec2Func)(s32 *, struct Matrix2 *, s32 *);
extern s32 (*gObjTilesGetTileFunc)(s32, s32, s32);
extern s32 (*gSpriteDrawAffineFunc)(struct Entity *entity);
extern s32 (*gSpriteDrawFunc)(struct Entity *entity);
extern u8 gSpriteDrawArmCode[];
extern u8 gSpriteDrawAffineArmCode[];

#endif /* ARM_CALLBACKS_H */
