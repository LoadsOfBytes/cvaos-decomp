#ifndef PLAYER_LEVEL_H
#define PLAYER_LEVEL_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

s32 Player_ApplyEarnedLevels(struct PlayerStatus *status);
void Player_InitBaseLevelStats(void);
s32 Player_GetExperienceForLevel(s32 level);
s32 Player_GetExperienceToNextLevel(struct PlayerStatus *status);
void Player_SetLevel(s32 level);
void Player_ApplyJuliusStatGrowth(void);
void LinkPartner_Create(void);
void LinkPartner_Update(struct Entity *entity);
void Link_ExchangePlayerState(void);

void HitBox_SetHitRect(struct Entity *entity, struct SpriteBox *box);

void Link_ApplyPartnerHit(void);
void Link_UpdatePlayerSync(void);
void Player_SetSelectedTarget(struct Entity *entity);
void Link_MarkEnemyDamaged(void);
void Link_UnusedStub(void);
void LinkPartnerMarker_Update(struct Entity *entity);
void Julius_UpdateSubweaponIcon(struct Entity *entity);
void Julius_HandleSubweaponInput(struct Entity *entity);
void JuliusCross_Update(struct Entity *entity);
void JuliusHolyWaterFlame_Update(struct Entity *entity);
void JuliusHolyWater_Update(struct Entity *entity);
void JuliusAxeProjectile_Update(struct Entity *entity);
void JuliusAxe_Update(struct Entity *entity);
void JuliusGrandCross_Update(struct Entity *entity);

struct RedSoulInfo;
extern const struct RedSoulInfo *Julius_GetSubweaponInfo(u8 subweapon);

void JuliusOverlay_AttachSprite(struct Entity *entity, s32 altPalette);
void Whip_UpdateChainHitSegment(struct Entity *entity);
void Whip_ConstrainChainNode(struct WhipChainNode *node, struct WhipChainNode *prev, s16 index);
void Whip_UpdateChain(struct Entity *entity);
void Whip_DrawChain(struct Entity *entity);
struct Entity *Whip_CreateChain(s32 x, s32 y, u8 *resource, struct Entity *owner);
struct Entity *Julius_CreateOverlaySprite(void);
void Entity_DeleteWithChild(struct Entity *entity);
void Whip_ActivateChain(struct Entity *entity);
void Whip_DeactivateChain(struct Entity *entity);
void Whip_LayChainStraight(struct Entity *entity, s16 flip);
void Whip_SwingChainRight(struct Entity *entity);
void Whip_SwingChainLeft(struct Entity *entity);
void Whip_SwingChainDown(struct Entity *entity);
void Whip_SwingChainUp(struct Entity *entity);
void JuliusOverlay_Update(struct Entity *entity);
s16 DebugPlatform_FloorCorrection(struct Entity *entity, s32 x, s32 y);
void DebugPlatform_Update(struct Entity *entity);

#endif /* PLAYER_LEVEL_H */
