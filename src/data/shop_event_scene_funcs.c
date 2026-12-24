/*
 * Shop backgrounds and the create / update functions of the event scenes
 * (EVENT_SCENE_*), from the ROM.
 */
#include "types.h"
#include "data/object_data.h"
#include "data/graphics.h"
#include "constants/event_scenes.h"

u32 EventSceneArikadoChaosPath_Update(struct Entity *entity);
u32 EventSceneChaoticRealmMessages_Update(struct Entity *entity);
u32 EventSceneEmpty_Update(struct Entity *entity);
u32 EventSceneEndingWakeUp_Update(struct Entity *entity);
u32 EventSceneEnding_Update(struct Entity *entity);
u32 EventSceneGrahamBattleStart_Update(struct Entity *entity);
u32 EventSceneGrahamClaimsDracula_Update(struct Entity *entity);
u32 EventSceneGrahamLastWords_Update(struct Entity *entity);
u32 EventSceneGrahamNotDracula_Update(struct Entity *entity);
u32 EventSceneGrahamSeesSomaPower_Update(struct Entity *entity);
u32 EventSceneGrahamTransforms_Update(struct Entity *entity);
u32 EventSceneHammerTalk_Update(struct Entity *entity);
u32 EventSceneJRegainsMemories_Update(struct Entity *entity);
u32 EventSceneJuliusBattleEnd_Update(struct Entity *entity);
u32 EventSceneJuliusBattleMusic_Update(struct Entity *entity);
u32 EventSceneJuliusBattleStart_Update(struct Entity *entity);
u32 EventSceneJuliusKeepsPromise_Update(struct Entity *entity);
u32 EventSceneJuliusModeEnding_Update(struct Entity *entity);
u32 EventSceneMeetGraham_Update(struct Entity *entity);
u32 EventSceneMeetHammer_Update(struct Entity *entity);
u32 EventSceneMeetJ_Update(struct Entity *entity);
u32 EventSceneMeetYoko_Update(struct Entity *entity);
u32 EventSceneMinaTalk_Update(struct Entity *entity);
u32 EventSceneOpenPortal_Update(struct Entity *entity);
u32 EventSceneOpening_Update(struct Entity *entity);
u32 EventScenePrologueBattle_Update(struct Entity *entity);
u32 EventSceneRescueYoko_Update(struct Entity *entity);
u32 EventSceneReturnHome_Update(struct Entity *entity);
u32 EventSceneSomaAwakens_Update(struct Entity *entity);
u32 EventSceneUnconsciousYoko_Update(struct Entity *entity);
u32 EventSceneUnusedOpening_Update(struct Entity *entity);
u32 EventSceneYokoPlansTrap_Update(struct Entity *entity);
void EventSceneArikadoChaosPath_Init(struct Entity *entity);
void EventSceneChaoticRealmMessages_Init(struct Entity *entity);
void EventSceneEmpty_Init(struct Entity *entity);
void EventSceneEndingWakeUp_Init(struct Entity *entity);
void EventSceneEnding_Init(struct Entity *entity);
void EventSceneGrahamBattleStart_Init(struct Entity *entity);
void EventSceneGrahamClaimsDracula_Init(struct Entity *entity);
void EventSceneGrahamLastWords_Init(struct Entity *entity);
void EventSceneGrahamNotDracula_Init(struct Entity *entity);
void EventSceneGrahamSeesSomaPower_Init(struct Entity *entity);
void EventSceneGrahamTransforms_Init(struct Entity *entity);
void EventSceneHammerTalk_Init(struct Entity *entity);
void EventSceneJRegainsMemories_Init(struct Entity *entity);
void EventSceneJuliusBattleEnd_Init(struct Entity *entity);
void EventSceneJuliusBattleMusic_Init(struct Entity *entity);
void EventSceneJuliusBattleStart_Init(struct Entity *entity);
void EventSceneJuliusKeepsPromise_Init(struct Entity *entity);
void EventSceneJuliusModeEnding_Init(struct Entity *entity);
void EventSceneMeetGraham_Init(struct Entity *entity);
void EventSceneMeetHammer_Init(struct Entity *entity);
void EventSceneMeetJ_Init(struct Entity *entity);
void EventSceneMeetYoko_Init(struct Entity *entity);
void EventSceneMinaTalk_Init(struct Entity *entity);
void EventSceneOpenPortal_Init(struct Entity *entity);
void EventSceneOpening_Init(struct Entity *entity);
void EventScenePrologueBattle_Init(struct Entity *entity);
void EventSceneRescueYoko_Init(struct Entity *entity);
void EventSceneReturnHome_Init(struct Entity *entity);
void EventSceneSomaAwakens_Init(struct Entity *entity);
void EventSceneUnconsciousYoko_Init(struct Entity *entity);
void EventSceneUnusedOpening_Init(struct Entity *entity);
void EventSceneYokoPlansTrap_Init(struct Entity *entity);

/* Shop page backgrounds by language: default, language 2, language 3. */
struct BgMapMetadata *const sShopBgMaps[] = {
    &sShopPage0BgMap,
    &sShopPage1BgMap,
    &sShopPage0BgMapLanguage2,
    &sShopPage1BgMapLanguage2,
    &sShopPage0BgMapLanguage3,
    &sShopPage1BgMapLanguage3,
};

void (*const sEventSceneCreateFuncs[])(struct Entity *entity) = {
    [EVENT_SCENE_OPENING] = EventSceneOpening_Init,
    [EVENT_SCENE_UNUSED_OPENING] = EventSceneUnusedOpening_Init,
    [EVENT_SCENE_EMPTY] = EventSceneEmpty_Init,
    [EVENT_SCENE_PROLOGUE_BATTLE] = EventScenePrologueBattle_Init,
    [EVENT_SCENE_MEET_GRAHAM] = EventSceneMeetGraham_Init,
    [EVENT_SCENE_MEET_YOKO] = EventSceneMeetYoko_Init,
    [EVENT_SCENE_MEET_J] = EventSceneMeetJ_Init,
    [EVENT_SCENE_GRAHAM_CLAIMS_DRACULA] = EventSceneGrahamClaimsDracula_Init,
    [EVENT_SCENE_YOKO_PLANS_TRAP] = EventSceneYokoPlansTrap_Init,
    [EVENT_SCENE_RESCUE_YOKO] = EventSceneRescueYoko_Init,
    [EVENT_SCENE_J_REGAINS_MEMORIES] = EventSceneJRegainsMemories_Init,
    [EVENT_SCENE_GRAHAM_BATTLE_START] = EventSceneGrahamBattleStart_Init,
    [EVENT_SCENE_OPEN_PORTAL] = EventSceneOpenPortal_Init,
    [EVENT_SCENE_GRAHAM_SEES_SOMA_POWER] = EventSceneGrahamSeesSomaPower_Init,
    [EVENT_SCENE_GRAHAM_NOT_DRACULA] = EventSceneGrahamNotDracula_Init,
    [EVENT_SCENE_SOMA_AWAKENS] = EventSceneSomaAwakens_Init,
    [EVENT_SCENE_ARIKADO_CHAOS_PATH] = EventSceneArikadoChaosPath_Init,
    [EVENT_SCENE_GRAHAM_TRANSFORMS] = EventSceneGrahamTransforms_Init,
    [EVENT_SCENE_GRAHAM_LAST_WORDS] = EventSceneGrahamLastWords_Init,
    [EVENT_SCENE_JULIUS_BATTLE_START] = EventSceneJuliusBattleStart_Init,
    [EVENT_SCENE_JULIUS_BATTLE_END] = EventSceneJuliusBattleEnd_Init,
    [EVENT_SCENE_JULIUS_BATTLE_MUSIC] = EventSceneJuliusBattleMusic_Init,
    [EVENT_SCENE_CHAOTIC_REALM_MESSAGES] = EventSceneChaoticRealmMessages_Init,
    [EVENT_SCENE_RETURN_HOME] = EventSceneReturnHome_Init,
    [EVENT_SCENE_ENDING_WAKE_UP] = EventSceneEndingWakeUp_Init,
    [EVENT_SCENE_MEET_HAMMER] = EventSceneMeetHammer_Init,
    [EVENT_SCENE_HAMMER_TALK] = EventSceneHammerTalk_Init,
    [EVENT_SCENE_MINA_TALK] = EventSceneMinaTalk_Init,
    [EVENT_SCENE_UNCONSCIOUS_YOKO] = EventSceneUnconsciousYoko_Init,
    [EVENT_SCENE_JULIUS_MODE_ENDING] = EventSceneJuliusModeEnding_Init,
    [EVENT_SCENE_ENDING] = EventSceneEnding_Init,
    [EVENT_SCENE_JULIUS_KEEPS_PROMISE] = EventSceneJuliusKeepsPromise_Init,
};

u32 (*const sEventSceneUpdateFuncs[])(struct Entity *entity) = {
    [EVENT_SCENE_OPENING] = EventSceneOpening_Update,
    [EVENT_SCENE_UNUSED_OPENING] = EventSceneUnusedOpening_Update,
    [EVENT_SCENE_EMPTY] = EventSceneEmpty_Update,
    [EVENT_SCENE_PROLOGUE_BATTLE] = EventScenePrologueBattle_Update,
    [EVENT_SCENE_MEET_GRAHAM] = EventSceneMeetGraham_Update,
    [EVENT_SCENE_MEET_YOKO] = EventSceneMeetYoko_Update,
    [EVENT_SCENE_MEET_J] = EventSceneMeetJ_Update,
    [EVENT_SCENE_GRAHAM_CLAIMS_DRACULA] = EventSceneGrahamClaimsDracula_Update,
    [EVENT_SCENE_YOKO_PLANS_TRAP] = EventSceneYokoPlansTrap_Update,
    [EVENT_SCENE_RESCUE_YOKO] = EventSceneRescueYoko_Update,
    [EVENT_SCENE_J_REGAINS_MEMORIES] = EventSceneJRegainsMemories_Update,
    [EVENT_SCENE_GRAHAM_BATTLE_START] = EventSceneGrahamBattleStart_Update,
    [EVENT_SCENE_OPEN_PORTAL] = EventSceneOpenPortal_Update,
    [EVENT_SCENE_GRAHAM_SEES_SOMA_POWER] = EventSceneGrahamSeesSomaPower_Update,
    [EVENT_SCENE_GRAHAM_NOT_DRACULA] = EventSceneGrahamNotDracula_Update,
    [EVENT_SCENE_SOMA_AWAKENS] = EventSceneSomaAwakens_Update,
    [EVENT_SCENE_ARIKADO_CHAOS_PATH] = EventSceneArikadoChaosPath_Update,
    [EVENT_SCENE_GRAHAM_TRANSFORMS] = EventSceneGrahamTransforms_Update,
    [EVENT_SCENE_GRAHAM_LAST_WORDS] = EventSceneGrahamLastWords_Update,
    [EVENT_SCENE_JULIUS_BATTLE_START] = EventSceneJuliusBattleStart_Update,
    [EVENT_SCENE_JULIUS_BATTLE_END] = EventSceneJuliusBattleEnd_Update,
    [EVENT_SCENE_JULIUS_BATTLE_MUSIC] = EventSceneJuliusBattleMusic_Update,
    [EVENT_SCENE_CHAOTIC_REALM_MESSAGES] = EventSceneChaoticRealmMessages_Update,
    [EVENT_SCENE_RETURN_HOME] = EventSceneReturnHome_Update,
    [EVENT_SCENE_ENDING_WAKE_UP] = EventSceneEndingWakeUp_Update,
    [EVENT_SCENE_MEET_HAMMER] = EventSceneMeetHammer_Update,
    [EVENT_SCENE_HAMMER_TALK] = EventSceneHammerTalk_Update,
    [EVENT_SCENE_MINA_TALK] = EventSceneMinaTalk_Update,
    [EVENT_SCENE_UNCONSCIOUS_YOKO] = EventSceneUnconsciousYoko_Update,
    [EVENT_SCENE_JULIUS_MODE_ENDING] = EventSceneJuliusModeEnding_Update,
    [EVENT_SCENE_ENDING] = EventSceneEnding_Update,
    [EVENT_SCENE_JULIUS_KEEPS_PROMISE] = EventSceneJuliusKeepsPromise_Update,
};
