#ifndef GAME_MODES_H
#define GAME_MODES_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

s32 GameModeDebugUpdate(void);
s32 GameModeDebugExitUpdate(void);
void KonamiCodeCheck(void);
s32 GameModeKonamiLogoUpdate(void);
s32 GameModeLicensedByNintendoUpdate(void);
s32 GameModeResetUpdate(void);
void TitleScreen_SetLogoWave(s32 amplitude);
void TitleScreen_StepPaletteCycle(void);
void TitleScreen_Shutdown(void);
s32 GameModeTitleScreenUpdate(void);
void TitleScreenParticle_Update(struct Entity *entity);
void TitleScreenParticle_Init(struct Entity *entity);
void TitleScreenSpiralSprite_Update(struct Entity *entity);
void TitleScreenSpiralSprite_Init(struct Entity *entity);
void TitleScreen_CreateEffects(struct Entity *entity);
void TitleScreenFlash_Update(struct Entity *entity);
void TitleScreen_SpawnFlash(s32 skipBlend, s32 scale, u16 spin);
void TitleScreenLogo_Update(struct Entity *entity);
void TitleScreenLogo_Create(struct Entity *entity);
void TitleScreenMenu_Draw(struct Entity *entity);
void TitleScreenMenu_Update(struct Entity *entity);
void TitleScreenMenu_Create(void);
void TitleScreenFrame_Draw(struct Entity *entity);
void TitleScreenFrame_Create(void);
void TitleScreenMenu_StartSlide(struct Entity *entity);
void TitleScreen_FreeGraphics(struct Entity *entity);
void TitleScreenEffects_Update(struct Entity *entity);
void TitleScreenLogo_Draw(struct Entity *entity);
void BgEffect_Bg2InterlacedWave(void);
void MainMenu_SetupMessageWindow(s32 choice);
s32 MainMenu_HandleChoiceInput(struct Entity *entity);
void MainMenu_Close(struct Entity *entity);
s32 GameModeMainMenuUpdate(void);

#endif /* GAME_MODES_H */
