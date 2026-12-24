#ifndef SOUL_TRADE_H
#define SOUL_TRADE_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

s16 SoulTrade_BuildSoulList(s32 soulType);
s32 SoulTrade_MoveListCursor(struct Entity *entity, s32 delta);
void SoulTrade_ResetOffers(struct Entity *entity);
void SoulTrade_ReturnToSoulList(struct Entity *entity);
void SoulTrade_DrawOfferIcons(struct Entity *entity);
void SoulTrade_UpdateOfferNames(struct Entity *entity);
s32 SoulTrade_DrawKindMenu(struct Entity *entity);
s32 SoulTrade_HandleKindMenuInput(struct Entity *entity);
void SoulTrade_OpenSoulList(struct Entity *entity);
void SoulTrade_DrawSoulList(s32 soulType, s32 first);
void SoulTrade_SetupMessageWindow(s32 choice);
s32 SoulTrade_HandleSoulListInput(struct Entity *entity);
s32 SoulTrade_UpdateSelection(struct Entity *entity);
s32 GameModeSoulTradeMenu(void);
void SoulTrade_ClearMessageWindow(struct Entity *entity);
void SoulTrade_PrintDescription(struct Entity *entity, s32 entry);
void SoulTrade_ExchangeStatus(u8 status);

#endif /* SOUL_TRADE_H */
