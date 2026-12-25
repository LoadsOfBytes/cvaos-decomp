#include "structs/render_slots.h"
#include "arm_callbacks.h"
#include "math_anim.h"
#include "oam.h"
#include "palette.h"

/* Install the seven IWRAM rendering/transfer callbacks.
 * This routine uses the original ARM compiler, unlike most game code. */
void Obj_InstallCallbacks(void)
{
    gObjAffineGetMatrixFunc = ObjAffine_GetMatrix;
    gObjAffineGetFlipXFunc = ObjAffine_GetFlipX;
    gObjAffineGetFlipYFunc = ObjAffine_GetFlipY;
    gObjAllocManyFunc = (u16 *(*)(u32))Obj_AllocMany;
    gObjAddToLayerFunc = (void (*)(u16 *, u32))Obj_AddToLayer;
    gMatrixMultiplyVec2Func = (void (*)(s32 *, struct Matrix2 *, s32 *))Matrix_MultiplyVec2;
    gObjTilesGetTileFunc = (s32 (*)(s32, s32, s32))ObjTiles_GetTile;
}
