/*
 * Shop backgrounds and the create / update functions of the event scenes
 * (object 0x1D, spawnParam0), from the ROM.
 */
#include "types.h"
#include "data/object_data.h"
#include "data/graphics.h"

u32 EventSceneArikadoChaosPath_Update(struct EwramData_EntityData *entity);
u32 EventSceneChaoticRealmMessages_Update(struct EwramData_EntityData *entity);
u32 EventSceneEmpty_Update(struct EwramData_EntityData *entity);
u32 EventSceneEndingWakeUp_Update(struct EwramData_EntityData *entity);
u32 EventSceneEnding_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamBattleStart_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamClaimsDracula_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamLastWords_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamNotDracula_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamSeesSomaPower_Update(struct EwramData_EntityData *entity);
u32 EventSceneGrahamTransforms_Update(struct EwramData_EntityData *entity);
u32 EventSceneHammerTalk_Update(struct EwramData_EntityData *entity);
u32 EventSceneJRegainsMemories_Update(struct EwramData_EntityData *entity);
u32 EventSceneJuliusBattleEnd_Update(struct EwramData_EntityData *entity);
u32 EventSceneJuliusBattleMusic_Update(struct EwramData_EntityData *entity);
u32 EventSceneJuliusBattleStart_Update(struct EwramData_EntityData *entity);
u32 EventSceneJuliusKeepsPromise_Update(struct EwramData_EntityData *entity);
u32 EventSceneJuliusModeEnding_Update(struct EwramData_EntityData *entity);
u32 EventSceneMeetGraham_Update(struct EwramData_EntityData *entity);
u32 EventSceneMeetHammer_Update(struct EwramData_EntityData *entity);
u32 EventSceneMeetJ_Update(struct EwramData_EntityData *entity);
u32 EventSceneMeetYoko_Update(struct EwramData_EntityData *entity);
u32 EventSceneMinaTalk_Update(struct EwramData_EntityData *entity);
u32 EventSceneOpenPortal_Update(struct EwramData_EntityData *entity);
u32 EventSceneOpening_Update(struct EwramData_EntityData *entity);
u32 EventScenePrologueBattle_Update(struct EwramData_EntityData *entity);
u32 EventSceneRescueYoko_Update(struct EwramData_EntityData *entity);
u32 EventSceneReturnHome_Update(struct EwramData_EntityData *entity);
u32 EventSceneSomaAwakens_Update(struct EwramData_EntityData *entity);
u32 EventSceneUnconsciousYoko_Update(struct EwramData_EntityData *entity);
u32 EventSceneUnusedOpening_Update(struct EwramData_EntityData *entity);
u32 EventSceneYokoPlansTrap_Update(struct EwramData_EntityData *entity);
void EventSceneArikadoChaosPath_Init(struct EwramData_EntityData *entity);
void EventSceneChaoticRealmMessages_Init(struct EwramData_EntityData *entity);
void EventSceneEmpty_Init(struct EwramData_EntityData *entity);
void EventSceneEndingWakeUp_Init(struct EwramData_EntityData *entity);
void EventSceneEnding_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamBattleStart_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamClaimsDracula_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamLastWords_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamNotDracula_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamSeesSomaPower_Init(struct EwramData_EntityData *entity);
void EventSceneGrahamTransforms_Init(struct EwramData_EntityData *entity);
void EventSceneHammerTalk_Init(struct EwramData_EntityData *entity);
void EventSceneJRegainsMemories_Init(struct EwramData_EntityData *entity);
void EventSceneJuliusBattleEnd_Init(struct EwramData_EntityData *entity);
void EventSceneJuliusBattleMusic_Init(struct EwramData_EntityData *entity);
void EventSceneJuliusBattleStart_Init(struct EwramData_EntityData *entity);
void EventSceneJuliusKeepsPromise_Init(struct EwramData_EntityData *entity);
void EventSceneJuliusModeEnding_Init(struct EwramData_EntityData *entity);
void EventSceneMeetGraham_Init(struct EwramData_EntityData *entity);
void EventSceneMeetHammer_Init(struct EwramData_EntityData *entity);
void EventSceneMeetJ_Init(struct EwramData_EntityData *entity);
void EventSceneMeetYoko_Init(struct EwramData_EntityData *entity);
void EventSceneMinaTalk_Init(struct EwramData_EntityData *entity);
void EventSceneOpenPortal_Init(struct EwramData_EntityData *entity);
void EventSceneOpening_Init(struct EwramData_EntityData *entity);
void EventScenePrologueBattle_Init(struct EwramData_EntityData *entity);
void EventSceneRescueYoko_Init(struct EwramData_EntityData *entity);
void EventSceneReturnHome_Init(struct EwramData_EntityData *entity);
void EventSceneSomaAwakens_Init(struct EwramData_EntityData *entity);
void EventSceneUnconsciousYoko_Init(struct EwramData_EntityData *entity);
void EventSceneUnusedOpening_Init(struct EwramData_EntityData *entity);
void EventSceneYokoPlansTrap_Init(struct EwramData_EntityData *entity);

/* Shop page backgrounds by language: default, language 2, language 3. */
struct BgMapMetadata *const sShopBgMaps[] = {
    &sShopPage0BgMap,
    &sShopPage1BgMap,
    &sShopPage0BgMapLanguage2,
    &sShopPage1BgMapLanguage2,
    &sShopPage0BgMapLanguage3,
    &sShopPage1BgMapLanguage3,
};

void (*const sEventSceneCreateFuncs[])(struct EwramData_EntityData *entity) = {
    EventSceneOpening_Init,
    EventSceneUnusedOpening_Init,
    EventSceneEmpty_Init,
    EventScenePrologueBattle_Init,
    EventSceneMeetGraham_Init,
    EventSceneMeetYoko_Init,
    EventSceneMeetJ_Init,
    EventSceneGrahamClaimsDracula_Init,
    EventSceneYokoPlansTrap_Init,
    EventSceneRescueYoko_Init,
    EventSceneJRegainsMemories_Init,
    EventSceneGrahamBattleStart_Init,
    EventSceneOpenPortal_Init,
    EventSceneGrahamSeesSomaPower_Init,
    EventSceneGrahamNotDracula_Init,
    EventSceneSomaAwakens_Init,
    EventSceneArikadoChaosPath_Init,
    EventSceneGrahamTransforms_Init,
    EventSceneGrahamLastWords_Init,
    EventSceneJuliusBattleStart_Init,
    EventSceneJuliusBattleEnd_Init,
    EventSceneJuliusBattleMusic_Init,
    EventSceneChaoticRealmMessages_Init,
    EventSceneReturnHome_Init,
    EventSceneEndingWakeUp_Init,
    EventSceneMeetHammer_Init,
    EventSceneHammerTalk_Init,
    EventSceneMinaTalk_Init,
    EventSceneUnconsciousYoko_Init,
    EventSceneJuliusModeEnding_Init,
    EventSceneEnding_Init,
    EventSceneJuliusKeepsPromise_Init,
};

u32 (*const sEventSceneUpdateFuncs[])(struct EwramData_EntityData *entity) = {
    EventSceneOpening_Update,
    EventSceneUnusedOpening_Update,
    EventSceneEmpty_Update,
    EventScenePrologueBattle_Update,
    EventSceneMeetGraham_Update,
    EventSceneMeetYoko_Update,
    EventSceneMeetJ_Update,
    EventSceneGrahamClaimsDracula_Update,
    EventSceneYokoPlansTrap_Update,
    EventSceneRescueYoko_Update,
    EventSceneJRegainsMemories_Update,
    EventSceneGrahamBattleStart_Update,
    EventSceneOpenPortal_Update,
    EventSceneGrahamSeesSomaPower_Update,
    EventSceneGrahamNotDracula_Update,
    EventSceneSomaAwakens_Update,
    EventSceneArikadoChaosPath_Update,
    EventSceneGrahamTransforms_Update,
    EventSceneGrahamLastWords_Update,
    EventSceneJuliusBattleStart_Update,
    EventSceneJuliusBattleEnd_Update,
    EventSceneJuliusBattleMusic_Update,
    EventSceneChaoticRealmMessages_Update,
    EventSceneReturnHome_Update,
    EventSceneEndingWakeUp_Update,
    EventSceneMeetHammer_Update,
    EventSceneHammerTalk_Update,
    EventSceneMinaTalk_Update,
    EventSceneUnconsciousYoko_Update,
    EventSceneJuliusModeEnding_Update,
    EventSceneEnding_Update,
    EventSceneJuliusKeepsPromise_Update,
};
