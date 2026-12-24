#ifndef PLAYER_EFFECTS_H
#define PLAYER_EFFECTS_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

void PlayerEffectSetPart_Update(struct Entity *entity);
void Player_SpawnEffectSet(s32 set, s32 facing);
void Effect_UpdatePlayerSurfaceEffect(struct Entity *entity);
void Effect_UpdateFallingDebris(struct Entity *entity);
void Player_SpawnSurfaceEffect(s32 kind);
void Effect_SpawnDebrisBurst(struct Entity *entity);
void PushBlockGroup_Create(struct Entity *entity);
void PushBlock_Update(struct Entity *block);
s16 PushBlockGroup_CeilingCorrection(struct Entity *entity, s16 x, s16 y);
s16 PushBlockGroup_FloorCorrection(struct Entity *entity, s16 x, s16 y);
s16 PushBlockGroup_WallRightCorrection(struct Entity *entity, s16 x, s16 y);
s16 PushBlockGroup_WallLeftCorrection(struct Entity *entity, s16 x, s16 y);
void PushBlockGroup_DeleteIfOffscreen(struct Entity *entity);
void PushBlockGroup_Delete(struct Entity *entity);
void PushBlockGroupCreate(struct Entity *entity);
void PushBlockGroupUpdate(struct Entity *entity);

#endif /* PLAYER_EFFECTS_H */
