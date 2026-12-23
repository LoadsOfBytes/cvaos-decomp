/*
 * Event scenes 04 to 28 (except 24's init and 27 / 28, which follow scene 30).
 */
#include "core.h"
#include "sound.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "music.h"
#include "gba.h"
#include "map_flags.h"
#include "bg_effects.h"
#include "player_core.h"
#include "gba/dma.h"
#include "macros.h"
#include "in_game.h"
#include "save_data.h"
#include "structs/main.h"
#include "soul_inventory.h"
#include "blue_souls.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "shop_update.h"
#include "text_window.h"
#include "data/graphics.h"
#include "data/scene_data.h"
#include "player_soma.h"
#include "entity_motion.h"
#include "bg_and_collision.h"
#include "constants/game_flags.h"
#include "constants/songs.h"
#include "constants/entity_states.h"
#include "constants/game_state_flags.h"
#include "constants/text_ids.h"

s32 Player_GetZoneAroundXCopy(u16 centerX, u16 innerWidth, u16 outerWidth);
s32 EventSceneJuliusBattleStart_LoadGraphics(struct EwramData_EntityData *entity);
void EventSceneJuliusBattleStart_Finish(struct EwramData_EntityData *);

/* States of JMemories (entity->state). */
enum {
    J_MEMORIES_STATE_WAIT_FOR_PLAYER = 0,
    J_MEMORIES_STATE_START_TALK = 1,
    J_MEMORIES_STATE_TALK = 2,
};

/* States of Arikado (entity->state). */
enum {
    ARIKADO_STATE_START = 0,
    ARIKADO_STATE_WAIT_FOR_PLAYER = 1,
    ARIKADO_STATE_TALK = 2,
};

/* States of JuliusStart (entity->state). */
enum {
    JULIUS_START_STATE_START = 0,
    JULIUS_START_STATE_WALK_IN = 1,
    JULIUS_START_STATE_START_TALK = 2,
    JULIUS_START_STATE_TALK = 3,
};

/* States of RealmMessages (entity->state). */
enum {
    REALM_MESSAGES_STATE_START = 0,
    REALM_MESSAGES_STATE_START_TALK = 1,
    REALM_MESSAGES_STATE_TALK = 2,
};

/* States of ReturnHome (entity->state). */
enum {
    RETURN_HOME_STATE_SETUP = 0,
    RETURN_HOME_STATE_TALK = 1,
    RETURN_HOME_STATE_FADE_OUT = 2,
};

/* entity->state of EventSceneSomaAwakens_Update after the scene: no input, no animation. */
enum {
    SOMA_AWAKENS_STATE_ENDED = 0x81,
};

/* entity->subState of EventSceneJuliusBattleEnd_Update */
enum {
    JULIUS_END_WAIT_LANDING = 0,
    JULIUS_END_WALK_CLOSER = 2,
    JULIUS_END_WALK_AWAY = 3,
    JULIUS_END_STAND = 4,
};

/* States of EventJuliusEnd (entity->state). */
enum {
    EVENT_JULIUS_END_STATE_DELAY = 127,
};

/**
 * @brief Init of event scene variant 4 (Object 0x20 spawnParam0 = 4,
 * sEventSceneCreateFuncs[4]). Create step of a scene object: deleted when flag
 * FLAG_MET_GRAHAM is set or the player is right of x 0x80; else set up
 * animation 0 at room (0xA0, 0xC0) moving right (0xC000), facing right, and set
 * STATE_EVENT_RUNNING.
 */
void EventSceneMeetGraham_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *bg;

    if (GameFlag_GetMask(FLAG_MET_GRAHAM) != 0 || (s16)gEwramData->playerState.player->posX.split.pixel > 0x80)
    {
        entity->deleteRequested = 1;
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 5) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    bg = &ewram->bgInfo[1];
    entity->posX.split.pixel = 0xA0 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xC0 - bg->yPos.split.pixel;
    entity->velX.whole = Q16(0.75);
    entity->flipX = 0;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneMeetGraham_RunMusicScript. */
enum {
    EVENT_SCENE_MEET_GRAHAM_MUSIC_MUTE = 0,
    EVENT_SCENE_MEET_GRAHAM_MUSIC_START_PREMONITION = 1,
    EVENT_SCENE_MEET_GRAHAM_MUSIC_PLAYING = 2,
    EVENT_SCENE_MEET_GRAHAM_MUSIC_MUTE_AGAIN = 3,
    EVENT_SCENE_MEET_GRAHAM_MUSIC_RESUME_ROOM_MUSIC = 4,
    EVENT_SCENE_MEET_GRAHAM_MUSIC_DONE = 5,
};

/**
 * @brief 5F1CC | Timed script: song 0x1010 and wait 0xA0 frames, then
 * Music_SetCurrent(MUS_PREMONITION); again song 0x1010 and wait, then Music_UpdateRoom;
 * returns 1 once finished.
 */
s32 EventSceneMeetGraham_RunMusicScript(struct EwramData_EntityData *entity)
{
    s32 done = 0;

    switch (entity->ext.event04.scriptStep)
    {
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_MUTE:
        PlaySong(SONG_MUTE);
        entity->ext.event04.scriptTimer = 0xA0;
        entity->ext.event04.scriptStep++;
        break;
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_START_PREMONITION:
        if (--entity->ext.event04.scriptTimer == 0xFF)
        {
            Music_SetCurrent(MUS_PREMONITION);
            entity->ext.event04.scriptStep++;
        }
        break;
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_PLAYING:
        break;
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_MUTE_AGAIN:
        PlaySong(SONG_MUTE);
        entity->ext.event04.scriptTimer = 0xA0;
        entity->ext.event04.scriptStep++;
        break;
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_RESUME_ROOM_MUSIC:
        if (--entity->ext.event04.scriptTimer == 0xFF)
        {
            Music_UpdateRoom(&gEwramData->gameState);
            entity->ext.event04.scriptStep++;
        }
        break;
    case EVENT_SCENE_MEET_GRAHAM_MUSIC_DONE:
        done = 1;
        break;
    }
    return done;
}

/* Steps of EventSceneMeetGraham_Update. */
enum {
    EVENT_SCENE_MEET_GRAHAM_APPROACH = 0,
    EVENT_SCENE_MEET_GRAHAM_GESTURES = 1,
    EVENT_SCENE_MEET_GRAHAM_LEAVE = 2,
};

/* Steps of EventSceneMeetGraham_Update. */
enum {
    EVENT_SCENE_APPROACH_START = 0,
    EVENT_SCENE_APPROACH_DELAY = 1,
    EVENT_SCENE_APPROACH_WALK_PLAYER = 2,
    EVENT_SCENE_APPROACH_DONE = 3,
};

/* Steps of EventSceneMeetGraham_Update. */
enum {
    EVENT_SCENE_LEAVE_START = 0,
    EVENT_SCENE_LEAVE_WALK = 1,
    EVENT_SCENE_LEAVE_DELAY = 2,
};

/**
 * @brief Update of event scene variant 4 (sEventSceneUpdateFuncs[4]); returns
 * the player input mask. Cutscene object for conversation 0xF: keeps the player
 * at x <= 0x57 (returns KEY_RIGHT meanwhile), plays the animation list
 * sEventSceneMeetGrahamAnimList, then walks off to the right and sets textWindowState to 5; on the end
 * of the conversation sets event 0x21.
 */
s32 EventSceneMeetGraham_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    struct EwramData *ew;
    struct GameState *g;
    struct EwramData_EntityData *player;
    u8 state;
    s32 v;

    ret = 0;
    ew = gEwramData;
    g = &ew->gameState;
    switch (state = entity->state)
    {
    case EVENT_SCENE_START:
        if (entity->subState == EVENT_SCENE_MEET_GRAHAM_APPROACH)
        {
            Sound_Play(MUSIC_PLAYER_MUTE(0));
            TextWindow_Begin(TEXT_MEET_GRAHAM);
            ew->gameState.textWindowPause = 1;
            entity->timer = 0x20;
            entity->subState++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->state++;
            entity->stage = ret;
            entity->subState = ret;
        }
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (entity->subState)
        {
        case EVENT_SCENE_MEET_GRAHAM_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_APPROACH_START:
                entity->stage = state;
                entity->timer = 0x30;
                /* fall through */
            case EVENT_SCENE_APPROACH_DELAY:
                if (--entity->timer != 0xFF)
                    break;
                entity->stage++;
                break;
            case EVENT_SCENE_APPROACH_WALK_PLAYER:
                player = gEwramData->playerState.player;
                if ((s16)player->posX.split.pixel > 0x56)
                {
                    player->flipX = 0;
                    gEwramData->playerState.player->posX.split.pixel = 0x57;
                    entity->stage++;
                    break;
                }
                ret = KEY_RIGHT;
                break;
            case EVENT_SCENE_APPROACH_DONE:
                Music_SetCurrent(MUS_PREMONITION);
                ew->gameState.textWindowPause = ret;
                entity->subState = state;
                entity->stage = ret;
                break;
            }
            break;
        case EVENT_SCENE_MEET_GRAHAM_GESTURES:
            switch (entity->stage)
            {
            case STEP_START:
                entity->ext.event04.animPos = ret;
                v = 0xFF;
                entity->timer = v;
                entity->stage++;
                break;
            case STEP_RUN:
                if (--entity->timer == 0xFF)
                {
                    const u8 *tbl = sEventSceneMeetGrahamAnimList;
                    s32 anim = tbl[entity->ext.event04.animPos++];
                    if (anim == 0xFF)
                    {
                        anim = 0;
                        entity->ext.event04.animPos = ret;
                    }
                    Anim_StartIndexed(entity, anim, 0, 0);
                    entity->timer |= 0xFF;
                }
                break;
            }
            break;
        case EVENT_SCENE_MEET_GRAHAM_LEAVE:
            switch (entity->stage)
            {
            case EVENT_SCENE_LEAVE_START:
                Sound_Play(MUSIC_PLAYER_MUTE(0));
                ew->gameState.textWindowPause = state;
                entity->flipX = 1;
                if (entity->animScriptIndex != 1)
                    Anim_StartIndexed(entity, 1, 0, 1);
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_LEAVE_WALK:
                if ((s16)entity->posX.split.pixel > 0xFF)
                {
                    v = 0x10;
                    entity->timer = v;
                    entity->stage++;
                }
                else
                {
                    entity->posX.whole += entity->velX.whole;
                }
                break;
            case EVENT_SCENE_LEAVE_DELAY:
                if (--entity->timer == 0xFF)
                {
                    ew->gameState.textWindowPause = ret;
                    ew->gameState.textWindowState = TEXT_WINDOW_STATE_HIDE;
                    entity->stage++;
                    entity->ext.event04.scriptStep = EVENT_SCENE_MEET_GRAHAM_MUSIC_RESUME_ROOM_MUSIC;
                }
                break;
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        Music_UpdateRoom(g);
        GameFlag_Set(FLAG_MET_GRAHAM);
        Interaction_End(entity, 1);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 5 (Object 0x20 spawnParam0 = 5,
 * sEventSceneCreateFuncs[5]). Create step of a scene object: when FLAG_MET_YOKO
 * is set Interaction_End(entity, 1); else animation 0 at room (0xA0, 0xA0)
 * facing right and STATE_EVENT_RUNNING.
 */
void EventSceneMeetYoko_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *bg;

    if (GameFlag_GetMask(FLAG_MET_YOKO) != 0)
    {
        Interaction_End(entity, 1);
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 2) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    bg = &ewram->bgInfo[1];
    entity->posX.split.pixel = 0xA0 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xA0 - bg->yPos.split.pixel;
    entity->flipX = 0;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneMeetYoko_Update. */
enum {
    EVENT_SCENE_MEET_YOKO_APPROACH = 0,
    EVENT_SCENE_MEET_YOKO_LEAVE = 1,
};

/* Steps of EventSceneMeetYoko_Update. */
enum {
    EVENT_SCENE_YOKO_LEAVE_START = 0,
    EVENT_SCENE_YOKO_LEAVE_WALK = 1,
    EVENT_SCENE_YOKO_LEAVE_DONE = 2,
};

/**
 * @brief Update of event scene variant 5 (sEventSceneUpdateFuncs[5]); returns
 * the player input mask. Cutscene object for conversation 0x10: waits, keeps
 * the player at x <= 0x50 (returns KEY_RIGHT meanwhile), then walks off to the right
 * and sets textWindowState to 5; on the end of the conversation sets event 0x22.
 */
s32 EventSceneMeetYoko_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    struct EwramData *ew;
    struct GameState *g;
    struct EwramData_EntityData *player;
    u8 state;
    u8 step;

    ret = 0;
    ew = gEwramData;
    g = &ew->gameState;
    switch (state = entity->state)
    {
    case EVENT_SCENE_START:
        if (entity->subState == EVENT_SCENE_MEET_YOKO_APPROACH)
        {
            Sound_Play(MUSIC_PLAYER_MUTE(0));
            TextWindow_Begin(TEXT_MEET_YOKO);
            ew->gameState.textWindowPause = 1;
            entity->timer = 0x20;
            entity->subState++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->state++;
            entity->stage = ret;
            entity->subState = ret;
        }
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (step = entity->subState)
        {
        case EVENT_SCENE_MEET_YOKO_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_APPROACH_START:
                entity->stage = state;
                entity->timer = 0x30;
                /* fall through */
            case EVENT_SCENE_APPROACH_DELAY:
                if (--entity->timer != 0xFF)
                    break;
                entity->stage++;
                break;
            case EVENT_SCENE_APPROACH_WALK_PLAYER:
                player = gEwramData->playerState.player;
                if ((s16)player->posX.split.pixel > 0x4F)
                {
                    player->posX.split.pixel = 0x50;
                    entity->stage++;
                    break;
                }
                ret = KEY_RIGHT;
                break;
            case EVENT_SCENE_APPROACH_DONE:
                Music_SetCurrent(MUS_PREMONITION);
                ew->gameState.textWindowPause = ret;
                break;
            }
            break;
        case EVENT_SCENE_MEET_YOKO_LEAVE:
            switch (entity->stage)
            {
            case EVENT_SCENE_YOKO_LEAVE_START:
                Sound_Play(MUSIC_PLAYER_MUTE(0));
                ew->gameState.textWindowPause = step;
                entity->velX.whole = Q16(0.5);
                entity->flipX = 1 - gEwramData->playerState.player->flipX;
                if (entity->animScriptIndex != 1)
                    Anim_StartIndexed(entity, 1, 0, 1);
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_YOKO_LEAVE_WALK:
                if ((s16)entity->posX.split.pixel > 0xFF)
                {
                    entity->stage++;
                    break;
                }
                entity->posX.whole += entity->velX.whole;
                break;
            case EVENT_SCENE_YOKO_LEAVE_DONE:
                ew->gameState.textWindowPause = ret;
                ew->gameState.textWindowState = TEXT_WINDOW_STATE_HIDE;
                entity->stage++;
                break;
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        Music_UpdateRoom(g);
        GameFlag_Set(FLAG_MET_YOKO);
        Interaction_End(entity, 1);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 6 (Object 0x20 spawnParam0 = 6,
 * sEventSceneCreateFuncs[6]). Create step of a scene object: deleted when flag
 * FLAG_MET_J is set; else animation 0 at room (0x50, 0xC0) facing left,
 * STATE_EVENT_RUNNING and hBlankEffect.requestStop.
 */
void EventSceneMeetJ_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *bg;

    if (GameFlag_GetMask(FLAG_MET_J) != 0)
    {
        entity->deleteRequested = 1;
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 6) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    bg = &ewram->bgInfo[1];
    entity->posX.split.pixel = 0x50 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xC0 - bg->yPos.split.pixel;
    entity->flipX = 1;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
    ewram->hBlankEffect.requestStop = 1;
}

/* Steps of EventSceneMeetJ_Update. */
enum {
    EVENT_SCENE_MEET_J_APPROACH = 0,
    EVENT_SCENE_MEET_J_LEAVE = 1,
};

/* Steps of EventSceneMeetJ_Update. */
enum {
    EVENT_SCENE_J_APPROACH_START = 0,
    EVENT_SCENE_J_APPROACH_WAIT = 1,
    EVENT_SCENE_J_APPROACH_SCROLL = 2,
};

/**
 * @brief Update of event scene variant 6 (sEventSceneUpdateFuncs[6]); returns
 * the player input mask. Cutscene object for conversation 0x11: clears BG VRAM
 * at 0x06004000, scrolls the camera back to 0 and keeps the player at x <= 0xAE
 * (returns KEY_LEFT meanwhile), then walks off to the left and sets textWindowState to 5;
 * on the end of the conversation sets event 0x23.
 */
s32 EventSceneMeetJ_Update(struct EwramData_EntityData *entity)
{
    u8 step;
    s32 ret = 0;
    struct EwramData *ew = gEwramData;
    struct GameState *g = &ew->gameState;

    switch (entity->state)
    {
    case EVENT_SCENE_START:
        DMA_FILL_32(3, ret, VRAM_BASE + 0x4000, 0x1000);
        Sound_Play(MUSIC_PLAYER_MUTE(0));
        TextWindow_Begin(TEXT_MEET_J);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        /* fall through */
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (step = entity->subState)
        {
        case EVENT_SCENE_MEET_J_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_J_APPROACH_START:
                g->textWindowPause = 1;
                entity->stage++;
                gEwramData->gameState.cameraScrollMinPriority = 1;
                /* fall through */
            case EVENT_SCENE_J_APPROACH_WAIT:
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_J_APPROACH_SCROLL:
            {
                struct BgLayerState *cam = &gEwramData->bgInfo[1];
                s32 cx;
                s32 x;
                struct BgLayerState *c;
                if (cam->xPos.whole > 0)
                    Camera_ScrollWithPriority(1, -0x18000, 0);
                else
                    cam->xPos.whole = 0;

                x = (s16)gEwramData->playerState.player->posX.split.pixel;
                c = &gEwramData->bgInfo[1];
                if (x <= 0xAE - (s16)c->xPos.split.pixel)
                    gEwramData->playerState.player->posX.split.pixel = 0xAE - c->xPos.split.pixel;
                else
                    ret |= KEY_LEFT;

                cam = &gEwramData->bgInfo[1];
                cx = cam->xPos.whole;
                if (cx == 0
                    && (s16)gEwramData->playerState.player->posX.split.pixel == 0xAE - (s16)cam->xPos.split.pixel)
                {
                    Music_SetCurrent(MUS_PREMONITION);
                    g->textWindowPause = cx;
                    entity->stage++;
                    break;
                }
                break;
            }
            }
            break;
        case EVENT_SCENE_MEET_J_LEAVE:
            switch (entity->stage)
            {
            case STEP_START:
                Sound_Play(MUSIC_PLAYER_MUTE(0));
                g->textWindowPause = step;
                entity->flipX = 0;
                if (entity->animScriptIndex != 1)
                    Anim_StartIndexed(entity, 1, 0, 1);
                entity->stage++;
                /* fall through */
            case STEP_RUN:
                if ((s16)entity->posX.split.pixel > -0x10
                    && !(Entity_TryWalk(entity, 0x10000, 0x200000, 0x20000, 1) & 4))
                    entity->posY.whole += entity->velY.whole;
                Camera_ScrollWithPriority(1, 0x10000, 0);
                if ((s16)gEwramData->playerState.player->posX.split.pixel == 0x78)
                {
                    g->textWindowPause = 0;
                    g->textWindowState = TEXT_WINDOW_STATE_HIDE;
                    entity->stage++;
                }
                break;
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        Music_UpdateRoom(g);
        gEwramData->gameState.cameraScrollMinPriority = ret;
        GameFlag_Set(FLAG_MET_J);
        Interaction_End(entity, 1);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 7 (Object 0x20 spawnParam0 = 7,
 * sEventSceneCreateFuncs[7]).
 */
void EventSceneGrahamClaimsDracula_Init(struct EwramData_EntityData *entity)
{
    s32 flag = GameFlag_GetMask(FLAG_GRAHAM_CLAIMS_DRACULA);
    struct BgLayerState *bg;
    if (flag != 0 || (s16)gEwramData->playerState.player->posX.split.pixel <= 31)
    {
        entity->deleteRequested = 1;
        return;
    }
    gEwramData->hBlankEffect.requestStop = 1;
    DMA_FILL_32(3, flag, gEwramData->hBlankEffect.hBlankBuffer, 0xA00);
    if (Entity_SetupFromObjectTable(entity, 5) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    bg = &gEwramData->bgInfo[1];
    entity->posX.split.pixel = 190 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 160 - bg->yPos.split.pixel;
    entity->flipX = 1;
    Entity_SnapToGround(entity);
    gEwramData->playerState.player->flipX = 1;
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneGrahamClaimsDracula_Update. */
enum {
    EVENT_SCENE_CLAIMS_DRACULA_APPROACH = 0,
    EVENT_SCENE_CLAIMS_DRACULA_GRAHAM_LEAVES = 1,
    EVENT_SCENE_CLAIMS_DRACULA_PLAYER_LEAVES = 2,
};

/**
 * @brief Update of event scene variant 7 (sEventSceneUpdateFuncs[7]); returns
 * the player input mask. Cutscene object for conversation 0x12: stops the
 * player, scrolls the camera, walks off to the left and finally sets textWindowState to
 * 5; on the end of the conversation sets event 0x24.
 */
s32 EventSceneGrahamClaimsDracula_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    struct EwramData *ew;
    struct GameState *g;
    struct EwramData_EntityData *player;
    u8 step;

    ret = 0;
    ew = gEwramData;
    g = &ew->gameState;
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        player = ew->playerState.player;
        player->velY.whole = 0;
        player->velX.whole = 0;
        Sound_Play(MUSIC_PLAYER_MUTE(0));
        TextWindow_Begin(TEXT_GRAHAM_CLAIMS_DRACULA);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        /* fall through */
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (step = entity->subState)
        {
        case EVENT_SCENE_CLAIMS_DRACULA_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_J_APPROACH_START:
                g->textWindowPause = 1;
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_J_APPROACH_WAIT:
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_J_APPROACH_SCROLL:
            {
                struct BgLayerState *cam;
                gEwramData->gameState.cameraScrollMinPriority = 1;
                cam = &gEwramData->bgInfo[1];
                if ((s16)cam->xPos.split.pixel > 0x94)
                {
                    Camera_ScrollWithPriority(1, -0x8000, 0);
                    break;
                }
                Music_SetCurrent(MUS_PREMONITION);
                g->textWindowPause = 0;
                entity->stage++;
                break;
            }
            }
            break;
        case EVENT_SCENE_CLAIMS_DRACULA_GRAHAM_LEAVES:
            switch (entity->stage)
            {
            case STEP_START:
                g->textWindowPause = step;
                entity->flipX = 1 - entity->flipX;
                if (entity->animScriptIndex != 8)
                    Anim_StartIndexed(entity, 8, 0, 1);
                entity->stage++;
                /* fall through */
            case STEP_RUN:
                if ((s16)entity->posX.split.pixel > -0x10)
                {
                    if (!(Entity_TryWalk(entity, 0x10000, 0x200000, 0x20000, 1) & 4))
                        entity->posY.whole += entity->velY.whole;
                }
                else
                {
                    entity->stage++;
                    g->textWindowPause = 0;
                }
                break;
            }
            break;
        case EVENT_SCENE_CLAIMS_DRACULA_PLAYER_LEAVES:
        {
            g->textWindowPause = 1;
            Camera_ScrollWithPriority(1, 0x8000, 0);
            Sound_Play(MUSIC_PLAYER_MUTE(0));
            if ((s16)gEwramData->playerState.player->posX.split.pixel == 0x78)
            {
                g->textWindowPause = 0;
                g->textWindowState = TEXT_WINDOW_STATE_HIDE;
                entity->stage++;
            }
            break;
        }
        }
        break;
    case EVENT_SCENE_END:
        ew->gameState.cameraScrollMinPriority = 0;
        Music_UpdateRoom(&gEwramData->gameState);
        GameFlag_Set(FLAG_GRAHAM_CLAIMS_DRACULA);
        Interaction_End(entity, 1);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 8 (Object 0x20 spawnParam0 = 8,
 * sEventSceneCreateFuncs[8]). Create step of a scene object: deleted when flag
 * FLAG_YOKO_PLANS_TRAP is set; else animation 0 at room (0x50, 0xA0) facing
 * left and STATE_EVENT_RUNNING.
 */
void EventSceneYokoPlansTrap_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *bg;

    if (GameFlag_GetMask(FLAG_YOKO_PLANS_TRAP) != 0)
    {
        entity->deleteRequested = 1;
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 2) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    bg = &ewram->bgInfo[1];
    entity->posX.split.pixel = 0x50 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xA0 - bg->yPos.split.pixel;
    entity->flipX = 1;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneYokoPlansTrap_Update. */
enum {
    EVENT_SCENE_PLANS_TRAP_APPROACH = 0,
    EVENT_SCENE_PLANS_TRAP_SOUND = 1,
    EVENT_SCENE_PLANS_TRAP_LEAVE = 2,
};

/**
 * @brief Update of event scene variant 8 (sEventSceneUpdateFuncs[8]); returns
 * the player input mask. Cutscene object for conversation 0x13 (sibling of
 * EventSceneMeetYoko_Update): keeps the player at x <= 0xA0 (returns KEY_LEFT
 * meanwhile), plays song 0x1B7, walks off to the left; on the end of the
 * conversation sets event 0x25 (and returns without a value, as the original).
 */
s32 EventSceneYokoPlansTrap_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    struct EwramData *ew;
    struct GameState *g;
    u8 state;

    ret = 0;
    ew = gEwramData;
    g = &ew->gameState;
    switch (state = entity->state)
    {
    case EVENT_SCENE_START:
        if (entity->subState == EVENT_SCENE_PLANS_TRAP_APPROACH)
        {
            Sound_Play(MUSIC_PLAYER_MUTE(0));
            TextWindow_Begin(TEXT_YOKO_PLANS_TRAP);
            ew->gameState.textWindowPause = 1;
            entity->timer = 0x20;
            entity->subState++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->state++;
            entity->stage = ret;
            entity->subState = ret;
        }
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (entity->subState)
        {
        case EVENT_SCENE_PLANS_TRAP_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_APPROACH_START:
                ew->gameState.textWindowPause = state;
                entity->stage++;
                entity->timer = 0x30;
                /* fall through */
            case EVENT_SCENE_APPROACH_DELAY:
                if (--entity->timer != 0xFF)
                    break;
                entity->stage++;
                break;
            case EVENT_SCENE_APPROACH_WALK_PLAYER:
                if ((s16)gEwramData->playerState.player->posX.split.pixel <= 0xA0)
                {
                    Music_SetCurrent(MUS_PREMONITION);
                    ew->gameState.textWindowPause = ret;
                    gEwramData->playerState.player->posX.split.pixel = 0xA0;
                    entity->stage++;
                    break;
                }
                ret = KEY_LEFT;
                break;
            }
            break;
        case EVENT_SCENE_PLANS_TRAP_SOUND:
            if (entity->stage == 0)
            {
                PlaySong(0x1B7);
                entity->stage++;
                break;
            }
            break;
        case EVENT_SCENE_PLANS_TRAP_LEAVE:
            switch (entity->stage)
            {
            case STEP_START:
                Sound_Play(MUSIC_PLAYER_MUTE(0));
                ew->gameState.textWindowPause = state;
                entity->velX.whole = -Q16(0.5);
                entity->flipX = 0;
                if (entity->animScriptIndex != 1)
                    Anim_StartIndexed(entity, 1, 0, 1);
                entity->stage++;
                /* fall through */
            case STEP_RUN:
                if ((s16)entity->posX.split.pixel < -8)
                {
                    g->textWindowPause = 0;
                    g->textWindowState = TEXT_WINDOW_STATE_HIDE;
                    entity->stage++;
                }
                else
                {
                    entity->posX.whole += entity->velX.whole;
                }
                break;
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        Music_UpdateRoom(g);
        GameFlag_Set(FLAG_YOKO_PLANS_TRAP);
        Interaction_End(entity, 1);
        return;
    }
    Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 9 (Object 0x20 spawnParam0 = 9,
 * sEventSceneCreateFuncs[9]).
 */
void EventSceneRescueYoko_Init(struct EwramData_EntityData *self)
{
    struct EwramData_EntityData *entity = self;
    struct EwramData_EntityData *player;
    struct BgLayerState *bg;
    s32 slot;
    struct EwramData_EntityData *c;
    struct BgLayerState *b;
    s32 flag = GameFlag_GetMask(FLAG_YOKO_RESCUED);

    if (flag || (player = gEwramData->playerState.player, (s16)player->posX.split.pixel <= 0x7F))
    {
        entity->deleteRequested = 1;
        return;
    }
    player->flipX = 1;
    if (!Entity_SetupFromObjectTable(entity, 2))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 3, 0, 1);
    Anim_Update(entity);
    bg = &gEwramData->bgInfo[1];
    entity->posX.split.pixel = 0x48 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xA0 - bg->yPos.split.pixel;
    entity->flipX = 1;
    entity->spriteLayer = gEwramData->playerState.player->spriteLayer - 1;
    entity->ext.event09.actor5 = Entity_CreateFromObjectTable(5);
    if (!entity->ext.event09.actor5)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity->ext.event09.actor5, 5, 0, 0);
    Anim_Update(entity->ext.event09.actor5);
    entity->ext.event09.actor5->posX.split.pixel = entity->posX.split.pixel + 0x13;
    entity->ext.event09.actor5->posY.split.pixel = entity->posY.split.pixel;
    entity->ext.event09.actor5->velX.whole = -Q16(1.5);
    entity->ext.event09.actor5->flipX = 1 - entity->flipX;
    entity->ext.event09.actor5->spriteLayer = entity->spriteLayer + 1;
    slot = ObjAffine_Alloc(1);
    if (slot < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.event09.scaleX = 0x10000;
    entity->ext.event09.scaleY = 0x10000;
    entity->ext.event09.actor5->affineIndex = slot;
    entity->ext.event09.actor5->affine = 1;
    ObjAffine_Set(0x10000, entity->ext.event09.scaleX, entity->ext.event09.scaleY, 0, flag, entity->ext.event09.actor5->affineIndex);
    entity->ext.event09.actor1 = Entity_CreateFromObjectTable(1);
    if (!entity->ext.event09.actor1)
    {
        EntityDelete(entity->ext.event09.actor5);
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity->ext.event09.actor1, 0, 0, 1);
    Anim_Update(entity->ext.event09.actor1);
    c = entity->ext.event09.actor1;
    b = &gEwramData->bgInfo[1];
    c->posX.split.pixel = 0xFF - b->xPos.split.pixel;
    entity->ext.event09.actor1->posY.split.pixel = entity->posY.split.pixel;
    entity->ext.event09.actor1->velX.whole = -Q16(0.375);
    entity->ext.event09.actor1->flipX = 0;
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/**
 * @brief 601D4 | Scene step: face left one layer above the player with
 * frame 0x12, end helper actor5 (deleteRequested) and put helper actor1 0x60
 * px to the right with animation 1.
 */
s32 EventSceneRescueYoko_PlaceHelpers(struct EwramData_EntityData *entity)
{
    entity->flipX = 1;
    entity->spriteLayer = gEwramData->playerState.player->spriteLayer + 1;
    entity->animFrame = 0x12;
    if (entity->ext.event09.actor5->updateFunc != NULL)
        entity->ext.event09.actor5->deleteRequested = 1;
    if (entity->ext.event09.actor1->updateFunc != NULL)
        entity->ext.event09.actor1->posX.whole = entity->posX.whole + 0x600000;
    Anim_StartIndexed(entity->ext.event09.actor1, 1, 0, 1);
    entity->flipX = 1;
}

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_YOKO_STATE_WALK_IN = 3,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_YOKO_TALK = 0,
    EVENT_SCENE_RESCUE_YOKO_ATTACKER_TURNS = 1,
    EVENT_SCENE_RESCUE_YOKO_PLAYER_RUNS = 2,
    EVENT_SCENE_RESCUE_YOKO_YOKO_FALLS = 3,
    EVENT_SCENE_RESCUE_YOKO_YOKO_LIES = 4,
    EVENT_SCENE_RESCUE_YOKO_HELPER_COMES = 5,
    EVENT_SCENE_RESCUE_YOKO_PLAYER_KNEELS = 6,
    EVENT_SCENE_RESCUE_YOKO_TALK_2 = 7,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_TURN_START = 0,
    EVENT_SCENE_RESCUE_TURN_TURN = 1,
    EVENT_SCENE_RESCUE_TURN_WAIT_TURN = 2,
    EVENT_SCENE_RESCUE_TURN_DELAY = 3,
    EVENT_SCENE_RESCUE_TURN_DONE = 4,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_RUN_START = 0,
    EVENT_SCENE_RESCUE_RUN_DELAY = 1,
    EVENT_SCENE_RESCUE_RUN_RUN = 2,
    EVENT_SCENE_RESCUE_RUN_DONE = 3,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_FALL_START = 0,
    EVENT_SCENE_RESCUE_FALL_DELAY = 1,
    EVENT_SCENE_RESCUE_FALL_WAIT_FALL = 2,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_LIE_START = 0,
    EVENT_SCENE_RESCUE_LIE_DELAY = 1,
    EVENT_SCENE_RESCUE_LIE_DONE = 2,
};

/* Steps of EventSceneRescueYoko_Update. */
enum {
    EVENT_SCENE_RESCUE_WALK_IN_START = 0,
    EVENT_SCENE_RESCUE_WALK_IN_WALK = 1,
    EVENT_SCENE_RESCUE_WALK_IN_DONE = 2,
};

/**
 * @brief Update of event scene variant 9 (sEventSceneUpdateFuncs[9]); returns
 * the player input mask.
 *
 * Several original early-return paths leave r0 unspecified.
 */
s32 EventSceneRescueYoko_Update(struct EwramData_EntityData *entity)
{
    s32 input = 0;
    struct GameState *context = &gEwramData->gameState;

    switch (entity->state)
    {
    case EVENT_SCENE_START:
        PlaySong(0x1B8);
        Music_StartOverride(40);
        TextWindow_Begin(TEXT_RESCUE_YOKO);
        context->textWindowPause = 0;
        entity->state++;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            EventSceneRescueYoko_PlaceHelpers(entity);
            entity->state = EVENT_SCENE_END;
            Interaction_End(entity, 0);
            GameFlag_Set(FLAG_YOKO_RESCUED);
            return;
        }
        switch (entity->subState)
        {
        case EVENT_SCENE_RESCUE_YOKO_TALK:
        case EVENT_SCENE_RESCUE_YOKO_TALK_2:
            break;
        case EVENT_SCENE_RESCUE_YOKO_ATTACKER_TURNS:
        {
            switch (entity->stage)
            {
            case EVENT_SCENE_RESCUE_TURN_START:
                context->textWindowPause = 1;
                entity->stage++;
            case EVENT_SCENE_RESCUE_TURN_TURN:
            {
                struct EwramData_EntityData *other = entity->ext.event09.actor5;
                if (other->updateFunc)
                {
                    struct EwramData_EntityData *updated;

                    Anim_StartIndexed(other, 6, 0, 0);
                    updated = entity->ext.event09.actor5;
                    updated->flipX = 1 - updated->flipX;
                }
                Anim_StartIndexed(entity, 5, 0, 1);
                entity->stage++;
            }
            case EVENT_SCENE_RESCUE_TURN_WAIT_TURN:
            {
                struct EwramData_EntityData *other2 = entity->ext.event09.actor5;
                if (other2->animDone)
                {
                    if (other2->animScriptIndex != 7)
                        Anim_StartIndexed(other2, 7, 0, 1);
                    entity->stage++;
                    entity->timer = 8;
                }
                break;
            }
            case EVENT_SCENE_RESCUE_TURN_DELAY:
                if ((u8)--entity->timer == 0xFF)
                    entity->stage++;
                break;
            case EVENT_SCENE_RESCUE_TURN_DONE:
                context->textWindowPause = 0;
                break;
            }
            break;
        }
        case EVENT_SCENE_RESCUE_YOKO_PLAYER_RUNS:
            switch (entity->stage)
            {
            case EVENT_SCENE_RESCUE_RUN_START:
                context->textWindowPause = 1;
                entity->stage++;
                entity->timer = 16;
                if (entity->animScriptIndex != 4)
                    Anim_StartIndexed(entity, 4, 0, 0);
            case EVENT_SCENE_RESCUE_RUN_DELAY:
                if ((u8)--entity->timer == 0xFF)
                {
                    entity->stage++;
                    entity->timer = 0;
                }
                break;
            case EVENT_SCENE_RESCUE_RUN_RUN:
            {
                struct EwramData_EntityData *player;
                s32 x;
                if (entity->timer == 36)
                    PlaySong(0x156);
                else if (entity->timer == 0)
                    PlaySong(0x155);
                entity->timer++;
                player = gEwramData->playerState.player;
                x = entity->posX.whole + 0x200000;
                if (player->posX.whole <= x)
                {
                    player->posX.whole = x;
                    entity->stage++;
                }
                else
                    input |= KEY_LEFT;
                break;
            }
            case EVENT_SCENE_RESCUE_RUN_DONE:
                input |= KEY_DOWN;
                context->textWindowPause = 0;
                break;
            }
            if (entity->ext.event09.scaleX != 0)
            {
                entity->ext.event09.scaleX -= 0x800;
                entity->ext.event09.scaleY += 0x400;
                ObjAffine_Set(0x10000, entity->ext.event09.scaleX, entity->ext.event09.scaleY,
                    0, 0, entity->ext.event09.actor5->affineIndex);
            }
            else
                entity->ext.event09.actor5->hidden = 1;
            break;
        case EVENT_SCENE_RESCUE_YOKO_YOKO_FALLS:
            switch (entity->stage)
            {
            case EVENT_SCENE_RESCUE_FALL_START:
                context->textWindowPause = 1;
                entity->stage++;
                entity->timer = 48;
            case EVENT_SCENE_RESCUE_FALL_DELAY:
                if ((u8)--entity->timer == 0xFF)
                {
                    entity->stage++;
                    entity->timer = 96;
                    if (entity->animScriptIndex != 7)
                        Anim_StartIndexed(entity, 7, 0, 0);
                }
                break;
            case EVENT_SCENE_RESCUE_FALL_WAIT_FALL:
                if (entity->animDone)
                    context->textWindowPause = 0;
                break;
            }
            input |= KEY_DOWN;
            break;
        case EVENT_SCENE_RESCUE_YOKO_YOKO_LIES:
            switch (entity->stage)
            {
            case EVENT_SCENE_RESCUE_LIE_START:
                context->textWindowPause = 1;
                entity->timer = 48;
                entity->stage++;
                if (entity->animScriptIndex != 8)
                    Anim_StartIndexed(entity, 8, 0, 0);
            case EVENT_SCENE_RESCUE_LIE_DELAY:
                if ((u8)--entity->timer == 0xFF)
                    entity->stage++;
                break;
            case EVENT_SCENE_RESCUE_LIE_DONE:
                context->textWindowPause = 0;
                break;
            }
            input |= KEY_DOWN;
            break;
        case EVENT_SCENE_RESCUE_YOKO_HELPER_COMES:
            switch (entity->stage)
            {
            case STEP_START:
                context->textWindowPause = 1;
                entity->stage++;
                entity->timer = 48;
            case STEP_RUN:
                if (entity->timer == 0)
                {
                    context->textWindowPause = 0;
                    entity->ext.event09.actor1->state = 1;
                }
                else
                    entity->timer--;
                break;
            }
            input |= KEY_DOWN;
            break;
        case EVENT_SCENE_RESCUE_YOKO_PLAYER_KNEELS:
            gEwramData->playerState.player->flipX = 0;
            entity->spriteLayer = gEwramData->playerState.player->spriteLayer + 1;
            break;
        }
        {
            struct EwramData_EntityData *other = entity->ext.event09.actor1;
            if (other->state)
            {
                s32 x = entity->posX.whole + 0x600000;
                if (other->posX.whole < x)
                {
                    other->posX.whole = x;
                    other = entity->ext.event09.actor1;
                    if (other->animScriptIndex != 1)
                        Anim_StartIndexed(other, 1, 0, 1);
                    entity->ext.event09.actor1->state = 0;
                }
                else
                    other->posX.whole += other->velX.whole;
            }
        }
        break;
    case EVENT_SCENE_RESCUE_YOKO_STATE_WALK_IN:
        switch (entity->stage)
        {
        case EVENT_SCENE_RESCUE_WALK_IN_START:
            gEwramData->playerState.player->flipX = 1;
            entity->stage++;
        case EVENT_SCENE_RESCUE_WALK_IN_WALK:
            if ((s16)gEwramData->playerState.player->posX.split.pixel <= 2)
                entity->stage++;
            else
                input = KEY_LEFT;
            break;
        case EVENT_SCENE_RESCUE_WALK_IN_DONE:
            break;
        }
        break;
    case EVENT_SCENE_END:
        return;
    }
    Anim_Update(entity);
    return input;
}

/**
 * @brief Init of event scene variant 10 (Object 0x20 spawnParam0 = 10,
 * sEventSceneCreateFuncs[10]). Set up a cutscene object: only when event flag
 * FLAG_J_REGAINS_MEMORIES is not set, BOSS_DEFEATED_BALORE is set and the
 * player is left of x = 0x80; clears the HBlank buffer and faces the object
 * towards the player.
 */
void EventSceneJRegainsMemories_Init(struct EwramData_EntityData *entity)
{
    struct BgLayerState *cam;

    if (GameFlag_GetMask(FLAG_J_REGAINS_MEMORIES))
    {
        entity->deleteRequested = 1;
        return;
    }
    if (!(gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_BALORE))
    {
        entity->deleteRequested = 1;
        return;
    }
    if ((s16)gEwramData->playerState.player->posX.split.pixel > 0x80)
    {
        entity->deleteRequested = 1;
        return;
    }
    gEwramData->hBlankEffect.requestStop = 1;
    DMA_FILL_32(3, 0, gEwramData->hBlankEffect.hBlankBuffer, 0xA00);
    if (!Entity_SetupFromObjectTable(entity, 7))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 4, 1, 1);
    Anim_Update(entity);
    cam = &gEwramData->bgInfo[1];
    entity->posX.split.pixel = 0x118 - cam->xPos.split.pixel;
    entity->posY.split.pixel = 0xC0 - cam->yPos.split.pixel;
    entity->flipX = entity->posX.whole < gEwramData->playerState.player->posX.whole;
    gEwramData->playerState.player->flipX = 0;
}

/* The integer camera x of a BG layer (xPos.split.pixel) read as signed. */
struct CameraXView {
    u8 pad[6];
    s16 x;
};
/* Steps of EventSceneJRegainsMemories_Update. */
enum {
    EVENT_SCENE_J_REGAINS_APPROACH = 0,
    EVENT_SCENE_J_REGAINS_REMEMBER = 1,
    EVENT_SCENE_J_REGAINS_LEAVE = 2,
};

/* Steps of EventSceneJRegainsMemories_Update. */
enum {
    EVENT_SCENE_J_REGAINS_APPROACH_START = 0,
    EVENT_SCENE_J_REGAINS_APPROACH_DELAY = 1,
    EVENT_SCENE_J_REGAINS_APPROACH_WALK_PLAYER = 2,
    EVENT_SCENE_J_REGAINS_APPROACH_SCROLL = 3,
    EVENT_SCENE_J_REGAINS_APPROACH_DONE = 4,
};

/* Steps of EventSceneJRegainsMemories_Update. */
enum {
    EVENT_SCENE_J_REGAINS_REMEMBER_START = 0,
    EVENT_SCENE_J_REGAINS_REMEMBER_WAIT_ANIM = 1,
    EVENT_SCENE_J_REGAINS_REMEMBER_DELAY = 2,
    EVENT_SCENE_J_REGAINS_REMEMBER_DONE = 3,
};

/**
 * @brief Update of event scene variant 10 (sEventSceneUpdateFuncs[10]); returns
 * the player input mask.
 */
s32 EventSceneJRegainsMemories_Update(struct EwramData_EntityData *entity)
{
    s32 input = 0;
    struct EwramData *ew = gEwramData;
    struct GameState *context = &ew->gameState;
    switch (entity->state)
    {
    case J_MEMORIES_STATE_WAIT_FOR_PLAYER:
        if ((s16)ew->playerState.player->posX.split.pixel > 96)
        {
            ew->hBlankEffect.requestStop = 1;
            DMA_FILL_32(3, 0, gEwramData->hBlankEffect.hBlankBuffer, 0xA00);
            gEwramData->gameState.stateFlags |= STATE_HUD_MESSAGES_BLOCKED;
            Hud_CloseMessageWindow();
            RedSoul_CancelAll();
            BlueSoul_StopAll();
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            entity->state++;
            entity->stage = 0;
            entity->subState = EVENT_SCENE_J_REGAINS_APPROACH;
        }
        else
            ew->gameState.stateFlags &= ~STATE_HUD_MESSAGES_BLOCKED;
        break;
    case J_MEMORIES_STATE_START_TALK:
        ew->gameState.stateFlags |= STATE_EVENT_RUNNING;
        TextWindow_Begin(TEXT_J_REGAINS_MEMORIES);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        entity->stage = 0;
        entity->subState = EVENT_SCENE_J_REGAINS_APPROACH;
    case J_MEMORIES_STATE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (entity->subState)
        {
        case EVENT_SCENE_J_REGAINS_APPROACH:
            switch (entity->stage)
            {
            case EVENT_SCENE_J_REGAINS_APPROACH_START:
                context->textWindowPause = 1;
                entity->stage++;
                entity->timer = 48;
            case EVENT_SCENE_J_REGAINS_APPROACH_DELAY:
                if ((u8)--entity->timer == 0xFF)
                {
                    Sound_Play(MUSIC_PLAYER_MUTE(0));
                    entity->stage++;
                }
                break;
            case EVENT_SCENE_J_REGAINS_APPROACH_WALK_PLAYER:
            {
                struct EwramData *room = gEwramData;
                struct EwramData_EntityData **player = &room->playerState.player;
                s32 x = (s16)(*player)->posX.split.pixel;
                struct BgLayerState *bg = &gEwramData->bgInfo[1];
                if (x > 224 - (s16)bg->xPos.split.pixel)
                {
                    (*player)->posX.split.pixel = 224 - bg->xPos.split.pixel;
                    (*player)->flipX = 0;
                    gEwramData->gameState.cameraScrollMinPriority = 1;
                    entity->stage++;
                }
                else
                    input |= KEY_RIGHT;
                break;
            }
            case EVENT_SCENE_J_REGAINS_APPROACH_SCROLL:
                if (((struct CameraXView *)&gEwramData->bgInfo[1])->x <= 137)
                    Camera_ScrollWithPriority(1, 0x8000, 0);
                else
                {
                    Music_SetCurrent(MUS_PREMONITION);
                    context->textWindowPause = 0;
                    entity->stage++;
                }
                break;
            case EVENT_SCENE_J_REGAINS_APPROACH_DONE:
                break;
            }
            break;
        case EVENT_SCENE_J_REGAINS_REMEMBER:
            switch (entity->stage)
            {
            case EVENT_SCENE_J_REGAINS_REMEMBER_START:
                context->textWindowPause = 1;
                if (entity->animScriptIndex != 15)
                    Anim_StartIndexed(entity, 15, 1, 0);
                entity->stage++;
                break;
            case EVENT_SCENE_J_REGAINS_REMEMBER_WAIT_ANIM:
                if (entity->animDone)
                {
                    entity->timer = 64;
                    if (entity->animScriptIndex != 0)
                        Anim_StartIndexed(entity, 0, 1, 1);
                    entity->stage++;
                }
                break;
            case EVENT_SCENE_J_REGAINS_REMEMBER_DELAY:
                if ((u8)--entity->timer == 0xFF)
                    entity->stage++;
                break;
            case EVENT_SCENE_J_REGAINS_REMEMBER_DONE:
                context->textWindowPause = 0;
                break;
            }
            break;
        case EVENT_SCENE_J_REGAINS_LEAVE:
            switch (entity->stage)
            {
            case STEP_START:
                Sound_Play(MUSIC_PLAYER_MUTE(0));
                context->textWindowPause = 1;
                entity->velX.whole = Q16(1.5);
                entity->flipX = 1;
                if (entity->animScriptIndex != 1)
                    Anim_StartIndexed(entity, 1, 1, 1);
                entity->timer = 16;
                entity->stage++;
            case STEP_RUN:
                if ((s16)entity->posX.split.pixel <= 511)
                    entity->posX.whole += entity->velX.whole;
                if (entity->timer == 0)
                {
                    Camera_ScrollWithPriority(1, -0x8000, 0);
                    if ((s16)gEwramData->playerState.player->posX.split.pixel == 120)
                    {
                        Sound_Play(MUSIC_PLAYER_MUTE(0));
                        context->textWindowPause = 0;
                        context->textWindowState = TEXT_WINDOW_STATE_HIDE;
                        entity->stage++;
                    }
                }
                else
                    entity->timer--;
                break;
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        Music_UpdateRoom(context);
        gEwramData->gameState.cameraScrollMinPriority = 0;
        Interaction_End(entity, 1);
        GameFlag_Set(FLAG_J_REGAINS_MEMORIES);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return input;
}

/**
 * @brief Init of event scene variant 11 (Object 0x20 spawnParam0 = 11,
 * sEventSceneCreateFuncs[11]). Create step of a scene object: deleted once
 * STATE_ENDING_SEQUENCE is set; else animation 0 facing like the player,
 * STATE_EVENT_RUNNING.
 */
void EventSceneGrahamBattleStart_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;

    if (gEwramData->gameState.stateFlags & STATE_ENDING_SEQUENCE)
    {
        entity->deleteRequested = 1;
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 4) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    entity->flipX = ewram->playerState.player->flipX;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneGrahamBattleStart_Update. */
enum {
    EVENT_SCENE_GRAHAM_START_DELAY = 0,
    EVENT_SCENE_GRAHAM_START_TALK = 1,
    EVENT_SCENE_GRAHAM_START_WALK_PLAYER = 2,
    EVENT_SCENE_GRAHAM_START_RESUME_TALK = 3,
    EVENT_SCENE_GRAHAM_START_DONE = 4,
};

/**
 * @brief Update of event scene variant 11 (sEventSceneUpdateFuncs[11]); returns
 * the player input mask. Cutscene step object: shows conversation 0x16, toggles
 * textWindowPause while it runs and returns KEY_LEFT once the player walks right of
 * x = 0xB6; when the conversation ends (state 0x80) sets event
 * FLAG_GRAHAM_BATTLE_STARTED.
 */
s32 EventSceneGrahamBattleStart_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    struct EwramData *ew;
    struct GameState *g;

    ret = 0;
    ew = gEwramData;
    g = &ew->gameState;
    ew->gameState.stateFlags |= STATE_EVENT_RUNNING;
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        Sound_Play(MUSIC_PLAYER_MUTE(0));
        TextWindow_Begin(TEXT_GRAHAM_BATTLE_START);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        entity->timer = 0x90;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            entity->state = EVENT_SCENE_END;
            break;
        }
        switch (entity->subState)
        {
        case EVENT_SCENE_GRAHAM_START_DELAY:
            if (--entity->timer == 0xFF)
            {
                entity->subState++;
                g->textWindowPause = 0;
            }
            break;
        case EVENT_SCENE_GRAHAM_START_WALK_PLAYER:
            g->textWindowPause = 1;
            if (GetEntityRoomXPositionIntegerWide(gEwramData->playerState.player) > 0xB6)
            {
                ret = KEY_LEFT;
                break;
            }
            entity->subState++;
            break;
        case EVENT_SCENE_GRAHAM_START_TALK:
            break;
        case EVENT_SCENE_GRAHAM_START_RESUME_TALK:
            g->textWindowPause = 0;
            entity->subState++;
            break;
        case EVENT_SCENE_GRAHAM_START_DONE:
            break;
        }
        break;
    case EVENT_SCENE_END:
        GameFlag_Set(FLAG_GRAHAM_BATTLE_STARTED);
        Interaction_End(entity, 1);
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 12 (Object 0x20 spawnParam0 = 12,
 * sEventSceneCreateFuncs[12]). Create step: animation 1 entering from x -16 at
 * room y 0xA0, moving right (0x4000), facing left; always sets stateFlags
 * bit 0.
 */
void EventSceneOpenPortal_Init(struct EwramData_EntityData *entity)
{
    if (Entity_SetupFromObjectTable(entity, 1) == 0)
    {
        EntityDelete(entity);
    }
    else
    {
        struct BgLayerState *bg;

        Anim_StartIndexed(entity, 1, 0, 1);
        Anim_Update(entity);
        entity->posX.split.pixel = -0x10;
        bg = &gEwramData->bgInfo[1];
        entity->posY.split.pixel = 0xA0 - bg->yPos.split.pixel;
        entity->velX.whole = Q16(0.25);
        entity->flipX = 1;
    }
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of the talk in EventSceneOpenPortal_Update (entity->subState). */
enum {
    EVENT_SCENE_OPEN_PORTAL_TALK = 0,
    EVENT_SCENE_OPEN_PORTAL_WALK = 1,
    EVENT_SCENE_OPEN_PORTAL_TALK_2 = 2,
    EVENT_SCENE_OPEN_PORTAL_LOOK_UP = 3,
    EVENT_SCENE_OPEN_PORTAL_PAUSE = 4,
};

/**
 * @brief Update of event scene variant 12 (sEventSceneUpdateFuncs[12]); returns
 * the player input mask. Cutscene step object for conversation 0x19: walks in
 * until x > 7, turns the player around and toggles textWindowPause; returns
 * 0x40 from step 3 on and after the conversation ends.
 */
s32 EventSceneOpenPortal_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    u8 step;

    ret = 0;
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        TextWindow_Begin(TEXT_OPEN_PORTAL);
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            entity->state = EVENT_SCENE_END;
            break;
        }
        step = entity->subState;
        if (step == EVENT_SCENE_OPEN_PORTAL_WALK)
        {
            if (++entity->stage == 1)
            {
                if (entity->animScriptIndex != 0)
                    Anim_StartIndexed(entity, 0, 0, 1);
                gEwramData->gameState.textWindowPause = step;
            }
            if ((s16)entity->posX.split.pixel <= 7)
            {
                entity->posX.whole += entity->velX.whole;
                break;
            }
            if (entity->animScriptIndex != 4)
                Anim_StartIndexed(entity, 4, 0, 1);
            gEwramData->playerState.player->flipX = 1;
            gEwramData->gameState.textWindowPause = 0;
            entity->subState++;
            entity->stage = 0;
        }
        else if (step > EVENT_SCENE_OPEN_PORTAL_TALK_2)
        {
            ret = KEY_UP;
            if (step == EVENT_SCENE_OPEN_PORTAL_PAUSE)
            {
                if (++entity->stage == 1)
                {
                    entity->timer = 0x40;
                    gEwramData->gameState.textWindowPause = 1;
                }
                else if (entity->timer == 0)
                {
                    gEwramData->gameState.textWindowPause = 0;
                }
                else
                {
                    entity->timer--;
                }
            }
        }
        break;
    case EVENT_SCENE_END:
        ret = KEY_UP;
        TextWindow_Close();
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return ret;
}

/**
 * @brief Init of event scene variant 15 (Object 0x20 spawnParam0 = 15,
 * sEventSceneCreateFuncs[15]). Create step: animation 0 at room (0, 0xA0) with
 * hidden and facing left, STATE_EVENT_RUNNING.
 */
void EventSceneSomaAwakens_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *bg;

    if (Entity_SetupFromObjectTable(entity, 1) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ewram = gEwramData;
    bg = &ewram->bgInfo[1];
    entity->posX.split.pixel = -bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xA0 - bg->yPos.split.pixel;
    entity->hidden = 1;
    entity->flipX = 1;
    ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* EventSceneSomaAwakens_Update: event scene with the flashing player (palette
 * fades, periods table at sEventSceneSomaAwakensPeriods copied to the stack).
 * The x mark is copied into a u16 local in sub-state 2 (keeps the separate
 * register copy), and the owner address is written as an integer sum so the
 * base comes first. */

struct Periods {
    s32 v[10];
};

#define PLAYER (gEwramData->playerState.player)
#define IDX (entity->ext.event15.periodIndex)

/* Steps of EventSceneSomaAwakens_Update. */
enum {
    EVENT_SCENE_AWAKENS_FLASH_START = 0,
    EVENT_SCENE_AWAKENS_FLASH_FADE_OUT = 1,
    EVENT_SCENE_AWAKENS_FLASH_FADE_IN = 2,
    EVENT_SCENE_AWAKENS_FLASH_DONE = 3,
};

/**
 * @brief Update of event scene variant 15 (sEventSceneUpdateFuncs[15]); returns
 * the player input mask.
 */
s32 EventSceneSomaAwakens_Update(struct EwramData_EntityData *entity)
{
    struct Periods periods = *(struct Periods *)sEventSceneSomaAwakensPeriods;
    s32 result = 0;
    struct EwramData *ew = gEwramData;
    struct GameState *save = &ew->gameState;
    s32 x = 0xAA;
    s32 y = 0x50;
    u32 full = 0xFF;
    u8 i;
    struct EwramData *w;
    struct EwramData_EntityData *e;
    u8 flip;
    struct BgLayerState *bg;

    switch (entity->state)
    {
    case EVENT_SCENE_START:
        TextWindow_Begin(TEXT_SOMA_AWAKENS);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            entity->state = EVENT_SCENE_END;
        switch (entity->subState)
        {
        case SOMA_AWAKENS_WAIT_LANDING:
            if (Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_AIR)
                break;

            i = ENTITY_PARENT_INDEX(entity);
            w = gEwramData;
            e = (struct EwramData_EntityData *)(i * sizeof(struct EwramData_EntityData) + (u32)w + 0x4E4);
            flip = 0;
            if (e->posX.whole < w->playerState.player->posX.whole)
                flip = 1;
            w->entityData[i].flipX = flip;

            if ((s8)Player_GetZoneAroundXCopy(x, 0x3C, 0x21))
            {
                entity->subState = SOMA_AWAKENS_WALK_PLAYER;
                break;
            }
            entity->subState = SOMA_AWAKENS_WAIT_TALK;
            break;
        case SOMA_AWAKENS_WALK_PLAYER:
        {
            u16 mark = x;
            if ((s8)Player_GetZoneAroundXCopy(mark, 0x3C, 0x21) == 1)
            {
                s32 px = (s16)PLAYER->posX.split.pixel;
                result = KEY_RIGHT;
                if (mark < px)
                    result = KEY_LEFT;
                break;
            }
            entity->subState = SOMA_AWAKENS_WAIT_TALK;
            break;
        }
        case SOMA_AWAKENS_WAIT_TALK:
            if (entity->stage == 0)
            {
                entity->timer = 0x60;
                entity->stage++;
                Music_StartOverride(0x16C);
            }
            if (entity->timer == 0)
            {
                save->textWindowPause = 0;
                entity->subState++;
                entity->stage = 0;
            }
            break;
        case SOMA_AWAKENS_FLASH:
            if (entity->stage == 0)
            {
                BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x20);
                ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
                PlaySong(0x170);
                entity->stage++;
            }
            if (entity->timer-- & 3)
                PLAYER->palette = 4;
            else
                PLAYER->palette = 0;
            Player_StartScriptedAnimation(0x52, 0, 0, 0);
            break;
        case SOMA_AWAKENS_POWER_SLOW:
            if (entity->timer-- & 3)
                PLAYER->palette = 4;
            else
                PLAYER->palette = 0;
            if (entity->timer % (periods.v[IDX] * 3 / 2) == 0)
            {
                PlaySong(0x170);
                BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x20);
                ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
                if (++IDX == 10)
                    IDX = 0;
            }
            Player_StartScriptedAnimation(0x52, 0, 0, 0);
            break;
        case SOMA_AWAKENS_POWER_FAST:
            if (entity->timer-- & 2)
                PLAYER->palette = 4;
            else
                PLAYER->palette = 0;
            if (entity->timer % periods.v[IDX] == 0)
            {
                PlaySong(0x170);
                BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x20);
                ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
                if (++IDX == 10)
                    IDX = 0;
            }
            Player_StartScriptedAnimation(0x52, 0, 0, 0);
            break;
        case SOMA_AWAKENS_POWER_END:
            switch (entity->stage)
            {
            case EVENT_SCENE_AWAKENS_FLASH_START:
            {
                s32 half;
                save->textWindowPause = 1;
                half = full >> 1;
                entity->timer = half + 8;
                entity->stage++;
                PlaySong(0x816C);
                PlaySong(0x197);
                PlaySong(0x169);
                BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x10000, 0, half);
                ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x10000, 0, half);
            }
            case EVENT_SCENE_AWAKENS_FLASH_FADE_OUT:
                if (entity->timer & 2)
                    PLAYER->palette = 4;
                else
                    PLAYER->palette = 0;
                if ((u8)--entity->timer == 0xFF)
                {
                    EntityDeleteGroup(0x40);
                    BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, full);
                    ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, full);
                    entity->timer = full;
                    entity->stage++;
                    PLAYER->palette = 0;
                }
                break;
            case EVENT_SCENE_AWAKENS_FLASH_FADE_IN:
                if (entity->timer == 0x20)
                    Music_SetCurrent(MUS_FATE_OF_THE_DEVIL);
                if ((u8)--entity->timer == 0xFF)
                {
                    BgPalette_StopColorFade();
                    ObjPalette_StopColorFade();
                    entity->stage++;
                    entity->timer = 0x40;
                }
                break;
            case EVENT_SCENE_AWAKENS_FLASH_DONE:
                if ((u8)--entity->timer == 0xFF)
                {
                    PLAYER->palette = 0;
                    entity->subState++;
                    entity->stage = EVENT_SCENE_AWAKENS_FLASH_START;
                    save->textWindowPause = 0;
                }
                break;
            }
            result |= KEY_DOWN;
            break;
        case SOMA_AWAKENS_PRESS_BUTTON:
            if (entity->stage == 0)
                entity->stage++;
            result |= KEY_DOWN;
            break;
        case SOMA_AWAKENS_WALK_IN:
            switch (entity->stage)
            {
            case STEP_START:
                PLAYER->flipX = 1;
                save->textWindowPause = 1;
                entity->hidden = 0;
                entity->stage++;
                entity->timer = 0xC0;
            case STEP_RUN:
                if (!(Entity_TryWalk(entity, 0x6000, 0x200000, 0x10000, 1) & 4))
                {
                    entity->posX.whole += entity->velX.whole;
                    entity->posY.whole += entity->velY.whole;
                }
                else if (entity->animScriptIndex != 0)
                    Anim_StartIndexed(entity, 0, 0, 1);
                if ((s16)entity->posX.split.pixel >= y)
                {
                    entity->posX.split.pixel = y;
                    if (entity->animScriptIndex != 1)
                        Anim_StartIndexed(entity, 1, 0, 1);
                    entity->posY.split.pixel++;
                    save->textWindowPause = 0;
                    entity->subState++;
                    entity->stage = STEP_START;
                }
                break;
            }
            break;
        case SOMA_AWAKENS_END_ANIM:
            if (entity->stage == 0)
            {
                entity->stage++;
                if (entity->animScriptIndex != 4)
                    Anim_StartIndexed(entity, 4, 0, 1);
            }
            break;
        }
        break;
    case EVENT_SCENE_END:
        GameFlag_Set(FLAG_SOMA_AWAKENED);
        ObjPalette_StopColorFade();
        BgPalette_StopColorFade();
        Sound_Play(MUSIC_PLAYER_MUTE(0));
        save->currentSong = result;
        Interaction_End(entity, 0);
        PLAYER->palette = 0;
        entity->posX.split.pixel = y;
        bg = &gEwramData->bgInfo[1];
        entity->posY.split.pixel = 0xC0 - bg->yPos.split.pixel;
        entity->hidden = 0;
        if (entity->animScriptIndex != 4)
            Anim_StartIndexed(entity, 4, 0, 1);
        Anim_Update(entity);
        PlaySong(0x816C);
        EntityDeleteGroup(0x40);
        entity->state = SOMA_AWAKENS_STATE_ENDED;
        entity->stage = 0;
        entity->subState = 0;
        break;
    }
    if ((s8)entity->state >= EVENT_SCENE_START)
        Anim_Update(entity);
    return result;
}

/**
 * @brief Init of event scene variant 16 (Object 0x20 spawnParam0 = 16,
 * sEventSceneCreateFuncs[16]). Create step: deleted once STATE_ENDING_SEQUENCE is set;
 * else animation 4 at room (0x50, 0xC0) facing left with ENEMY_FLAG_TARGET_PLAYER.
 */
void EventSceneArikadoChaosPath_Init(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg;

    if (gEwramData->gameState.stateFlags & STATE_ENDING_SEQUENCE)
    {
        entity->deleteRequested = 1;
        return;
    }
    if (Entity_SetupFromObjectTable(entity, 1) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 4, 0, 1);
    Anim_Update(entity);
    bg = &gEwramData->bgInfo[1];
    entity->posX.split.pixel = 0x50 - bg->xPos.split.pixel;
    entity->posY.split.pixel = 0xC0 - bg->yPos.split.pixel;
    entity->flipX = 1;
    entity->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
}

/**
 * @brief Update of event scene variant 16 (sEventSceneUpdateFuncs[16]); returns
 * the player input mask. NPC object: when the player stands near it and presses
 * up / A while no conversation runs, stops the player and starts conversation
 * 0x1D (0x1E after the fourth time), facing the player.
 */
s32 EventSceneArikadoChaosPath_Update(struct EwramData_EntityData *entity)
{
    s32 ret;
    u16 new;
    struct EwramData_EntityData *player;

    ret = 0;
    new = gEwramData->inputData.newInput;
    switch (entity->state)
    {
    case ARIKADO_STATE_START:
        Interaction_End(entity, 0);
        entity->state++;
        /* fall through */
    case ARIKADO_STATE_WAIT_FOR_PLAYER:
        if (!Entity_IsInRect(gEwramData->playerState.player, (s16)(entity->posX.split.pixel - 0x20), (s16)(entity->posY.split.pixel - 0x20), 0x40, 0x40))
            break;
        if (!(new & (KEY_B | KEY_UP)))
            break;
        if (gEwramData->gameState.timeStopTimer != 0)
            break;
        gEwramData->playerState.player->velX.whole = 0;
        gEwramData->playerState.player->accelX.whole = 0;
        player = gEwramData->playerState.player;
        if (player->velY.whole < 0)
            player->velY.whole = 0;
        if (entity->timer++ > 3)
            TextWindow_Begin(TEXT_ARIKADO_GO_NOW);
        else
            TextWindow_Begin(TEXT_ARIKADO_CHAOS_PATH);
        entity->flipX = entity->posX.whole < gEwramData->playerState.player->posX.whole;
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        entity->state++;
        break;
    case ARIKADO_STATE_TALK:
        if (TextWindow_Update())
        {
            entity->state = EVENT_SCENE_END;
            Interaction_End(entity, 0);
            entity->state = 0;
        }
        break;
    }
    return ret;
}

/* Event script steps. */
#define PLAYER_ENTITY (gEwramData->playerState.player)

/**
 * @brief 61824 | Where the player is relative to x centerX: 1 when outside
 * the window of width outerWidth centred on centerX, -1 when inside the
 * (narrower) window of width innerWidth, else 0.
 */
s32 Player_GetZoneAroundXCopy(u16 centerX, u16 innerWidth, u16 outerWidth)
{
    struct EwramData_EntityData *player = PLAYER_ENTITY;

    if ((u16)(player->posX.split.pixel - (centerX - outerWidth / 2)) < outerWidth)
    {
        if ((u16)(player->posX.split.pixel - (centerX - innerWidth / 2)) < innerWidth)
            return -1;
        return 0;
    }
    return 1;
}

/**
 * @brief Init of event scene variant 13 (Object 0x20 spawnParam0 = 13,
 * sEventSceneCreateFuncs[13]). Set STATE_EVENT_RUNNING.
 */
void EventSceneGrahamSeesSomaPower_Init(void)
{
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/**
 * @brief Update of event scene variant 13 (sEventSceneUpdateFuncs[13]); returns
 * the player input mask. Event step: start the text, then once it finished
 * (TextWindow_Update) call Interaction_End(1).
 */
s32 EventSceneGrahamSeesSomaPower_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        TextWindow_Begin(TEXT_GRAHAM_SEES_SOMA_POWER);
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            Interaction_End(entity, 1);
        break;
    }
    return 0;
}

/**
 * @brief Init of event scene variant 14 (Object 0x20 spawnParam0 = 14,
 * sEventSceneCreateFuncs[14]). Same as EventSceneGrahamSeesSomaPower_Init.
 */
void EventSceneGrahamNotDracula_Init(void)
{
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/**
 * @brief Update of event scene variant 14 (sEventSceneUpdateFuncs[14]); returns
 * the player input mask. Event step: start the text, then once it finished
 * call TextWindow_Close and end (deleteRequested).
 */
s32 EventSceneGrahamNotDracula_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        TextWindow_Begin(TEXT_GRAHAM_NOT_DRACULA);
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            TextWindow_Close();
            entity->deleteRequested = 1;
        }
        break;
    }
    return 0;
}

/**
 * @brief Init of event scene variant 17 (Object 0x20 spawnParam0 = 17,
 * sEventSceneCreateFuncs[17]). Nothing.
 */
void EventSceneGrahamTransforms_Init(void)
{
}

/**
 * @brief Update of event scene variant 17 (sEventSceneUpdateFuncs[17]); returns
 * the player input mask. Event step: set STATE_EVENT_RUNNING and start script
 * 0x17, then once it finished call Interaction_End(1).
 */
s32 EventSceneGrahamTransforms_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        TextWindow_Begin(TEXT_GRAHAM_TRANSFORMS);
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
            Interaction_End(entity, 1);
        break;
    }
    return 0;
}

/**
 * @brief Init of event scene variant 18 (Object 0x20 spawnParam0 = 18,
 * sEventSceneCreateFuncs[18]). Same as EventSceneGrahamSeesSomaPower_Init.
 */
void EventSceneGrahamLastWords_Init(void)
{
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/**
 * @brief Update of event scene variant 18 (sEventSceneUpdateFuncs[18]); returns
 * the player input mask. Event step: set STATE_EVENT_RUNNING and start script
 * 0x18; when it finished call TextWindow_Close and end; state 0x80 calls
 * Interaction_End(1).
 */
s32 EventSceneGrahamLastWords_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        TextWindow_Begin(TEXT_GRAHAM_LAST_WORDS);
        entity->state++;
        break;
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            TextWindow_Close();
            entity->deleteRequested = 1;
        }
        break;
    case EVENT_SCENE_END:
        Interaction_End(entity, 1);
        break;
    }
    return 0;
}

/**
 * @brief Init of event scene variant 19 (Object 0x20 spawnParam0 = 19,
 * sEventSceneCreateFuncs[19]). Create step of a scene object: deleted when flag
 * FLAG_JULIUS_BATTLE_STARTED is set or the player is left of room x 0x80; if
 * EventSceneJuliusBattleStart_LoadGraphics fails mark the event and delete;
 * else enter from room x 0x150 moving left (-0x10000) with animation 1,
 * STATE_EVENT_RUNNING. The camera address is added to the loaded gEwramData in
 * place, hence the OFFSET_OF form.
 */
void EventSceneJuliusBattleStart_Init(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg;
    s32 x;
    struct BgLayerState *cam;

    if (GameFlag_GetMask(FLAG_JULIUS_BATTLE_STARTED) != 0)
    {
        entity->deleteRequested = 1;
        return;
    }

    x = (s16)gEwramData->playerState.player->posX.split.pixel;
    bg = &gEwramData->bgInfo[1];
    if (x + (s16)bg->xPos.split.pixel <= 0x7F)
    {
        entity->deleteRequested = 1;
        return;
    }

    if (EventSceneJuliusBattleStart_LoadGraphics(entity) == 0)
    {
        Interaction_End(entity, 1);
        EntityDelete(entity);
        return;
    }
    cam = &gEwramData->bgInfo[1];
    entity->posX.split.pixel = 0x150 - cam->xPos.split.pixel;
    entity->velX.whole = -Q16(1);
    entity->flipX = 0;
    entity->hidden = 1;
    Anim_StartIndexed(entity, 1, 1, 1);
    Anim_Update(entity);
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/* Steps of EventSceneJuliusBattleStart_Update. */
enum {
    EVENT_SCENE_JULIUS_START_TALK = 0,
    EVENT_SCENE_JULIUS_START_JULIUS_APPEARS = 1,
    EVENT_SCENE_JULIUS_START_DONE = 2,
};

/* Steps of EventSceneJuliusBattleStart_Update. */
enum {
    EVENT_SCENE_JULIUS_APPEAR_START = 0,
    EVENT_SCENE_JULIUS_APPEAR_WALK = 1,
    EVENT_SCENE_JULIUS_APPEAR_DELAY = 2,
};

/**
 * @brief Update of event scene variant 19 (sEventSceneUpdateFuncs[19]); returns
 * the player input mask. Cutscene object for conversation 0x1F: waits until the
 * player is left of x = 0xC0 (returns KEY_LEFT meanwhile), then walks in while the
 * camera scrolls; on the end of the conversation sets event 0x29.
 */
s32 EventSceneJuliusBattleStart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    s32 ret;
    s32 x;
    struct BgLayerState *c2;

    ew = gEwramData;
    ret = 0;
    switch (entity->state)
    {
    case JULIUS_START_STATE_START:
        Sound_Play(MUSIC_PLAYER_MUTE(0));
        Sound_PlayTracked(0x2B);
        entity->state++;
        entity->stage = ret;
        entity->subState = ret;
        /* fall through */
    case JULIUS_START_STATE_WALK_IN:
    {
        struct EwramData *w = gEwramData;
        struct BgLayerState *cam;
        s32 px;
        w->gameState.stateFlags |= STATE_EVENT_RUNNING;
        px = (s16)w->playerState.player->posX.split.pixel;
        cam = &w->bgInfo[1];
        if (px + (s16)cam->xPos.split.pixel <= 0xBF)
        {
            entity->state++;
            entity->stage = 0;
            entity->subState = EVENT_SCENE_JULIUS_START_TALK;
        }
        else
        {
            ret |= KEY_LEFT;
        }
        break;
    }
    case JULIUS_START_STATE_START_TALK:
        TextWindow_Begin(TEXT_JULIUS_BATTLE_START);
        entity->state++;
        entity->stage = ret;
        entity->subState = ret;
        break;
    case JULIUS_START_STATE_TALK:
        if (TextWindow_Update())
        {
            GameFlag_Set(FLAG_JULIUS_BATTLE_STARTED);
            Sound_StopTracked(0x2B);
            gEwramData->gameState.stateFlags &= ~STATE_MUSIC_COMMAND_SENT;
            Music_SetCurrent(MUS_DONT_WAIT_UNTIL_NIGHT);
            entity->state = EVENT_SCENE_END;
            break;
        }
        switch (entity->subState)
        {
        case EVENT_SCENE_JULIUS_START_TALK:
            break;
        case EVENT_SCENE_JULIUS_START_JULIUS_APPEARS:
            switch (entity->stage)
            {
            case EVENT_SCENE_JULIUS_APPEAR_START:
                gEwramData->playerState.player->flipX = 0;
                entity->hidden = 0;
                ew->gameState.textWindowPause = 1;
                gEwramData->gameState.cameraScrollMinPriority = 1;
                entity->stage++;
                /* fall through */
            case EVENT_SCENE_JULIUS_APPEAR_WALK:
                c2 = &gEwramData->bgInfo[1];
                if ((s16)c2->xPos.split.pixel > 0x70)
                    Camera_ScrollWithPriority(1, 0, 0);
                else
                    Camera_ScrollWithPriority(1, 0x10000, 0);
                x = (s16)entity->posX.split.pixel;
                c2 = &gEwramData->bgInfo[1];
                x += (s16)c2->xPos.split.pixel;
                if (x <= 0x11F)
                {
                    entity->timer = 0x28;
                    entity->stage++;
                    if (entity->animScriptIndex != 0)
                        Anim_StartIndexed(entity, 0, 1, 1);
                }
                else
                {
                    if (x <= 0x127)
                    {
                        if (entity->animScriptIndex != 2)
                            Anim_StartIndexed(entity, 2, 1, 0);
                        entity->velX.whole = -Q16(0.5);
                    }
                    entity->posX.whole += entity->velX.whole;
                }
                break;
            case EVENT_SCENE_JULIUS_APPEAR_DELAY:
                Camera_ScrollWithPriority(1, 0, 0);
                if (--entity->timer == 0xFF)
                {
                    ew->gameState.textWindowPause = ret;
                    entity->subState++;
                    entity->stage = ret;
                }
                break;
            }
            break;
        case EVENT_SCENE_JULIUS_START_DONE:
            Camera_ScrollWithPriority(1, 0, 0);
            break;
        }
        Anim_Update(entity);
        break;
    case EVENT_SCENE_END:
        ew->gameState.cameraScrollMinPriority = ret;
        EventSceneJuliusBattleStart_Finish(entity);
        break;
    }
    return ret;
}

/* EventSceneJuliusBattleEnd_Update: event step (cutscene facing / approach
 * checks) */
/* Declared s16 in bg_and_collision.h; the caller here uses the full register. */
/* Declared with u16 parameters in object/shop_update.c; the caller passes s16 values unconverted. */

static inline s32 IsLeft(struct EwramData_EntityData *e)
{
    return e->posX.whole < gEwramData->playerState.player->posX.whole;
}

#define FACE() \
    { \
        u8 i_ = ENTITY_PARENT_INDEX(entity); \
        struct EwramData *w_ = gEwramData; \
        struct EwramData *b_ = (struct EwramData *)(i_ * 0x84 + (u32)w_); \
        b_->entityData[0].flipX = IsLeft(&b_->entityData[0]); \
    }

/**
 * @brief Update of event scene variant 20 (sEventSceneUpdateFuncs[20]); returns
 * the player input mask.
 */
s32 EventSceneJuliusBattleEnd_Update(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    s32 ret;
    struct GameState *g;
    struct EwramData_EntityData *other;
    struct EwramData_EntityData *player;
    u16 w;

    ew = gEwramData;
    ret = 0;
    g = &ew->gameState;
    switch (entity->state)
    {
    case EVENT_SCENE_START:
        TextWindow_Begin(TEXT_JULIUS_BATTLE_END);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        /* fall through */
    case EVENT_SCENE_TALK:
        if (TextWindow_Update())
        {
            entity->timer = 0x40;
            entity->state = EVENT_JULIUS_END_STATE_DELAY;
        }
        switch (entity->subState)
        {
        case JULIUS_END_WAIT_LANDING:
            if (Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_AIR)
                break;
            FACE();
            switch ((s8)Player_GetZoneAroundXWide((s16)entity->posX.split.pixel, 0x3C, 0x64))
            {
            case 0:
                entity->subState = JULIUS_END_STAND;
                break;
            case -1:
                entity->subState = JULIUS_END_WALK_AWAY;
                break;
            case 1:
                entity->subState = JULIUS_END_WALK_CLOSER;
                break;
            }
            break;
        case JULIUS_END_WALK_CLOSER:
        {
            s16 *px = (s16 *)&entity->posX.split.pixel;
            if ((s8)Player_GetZoneAroundXWide(*px, 0x3C, 0x64) != 1)
            {
                entity->subState = JULIUS_END_STAND;
                break;
            }
            if (*px < (s16)gEwramData->playerState.player->posX.split.pixel)
                ret = KEY_LEFT;
            else
                ret = KEY_RIGHT;
            break;
        }
        case JULIUS_END_WALK_AWAY:
        {
            s32 x;
            FACE();
            if ((s8)Player_GetZoneAroundXWide((s16)entity->posX.split.pixel, 0x3C, 0x64) == -1)
            {
                if (gEwramData->bgInfo[1].pBgMetadata->widthCells != 1)
                    w = gEwramData->bgInfo[1].pBgMetadata->widthCells << 5;
                else
                    w = 0x1E;
                x = GetEntityRoomXPositionIntegerWide(entity) / 8;
                if (x > (s32)(w >> 1))
                    ret = KEY_LEFT;
                else
                    ret = KEY_RIGHT;
                break;
            }
            entity->subState = JULIUS_END_STAND;
            break;
        }
        case JULIUS_END_STAND:
        {
            u8 z = entity->stage;
            if (z != 0)
                break;
            other = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
            other->flipX = other->posX.whole < gEwramData->playerState.player->posX.whole;
            player = gEwramData->playerState.player;
            if (player->flipX != other->flipX)
                player->flipX = 1 - player->flipX;
            g->textWindowPause = z;
            entity->stage++;
            break;
        }
        }
        break;
    case EVENT_JULIUS_END_STATE_DELAY:
        GameFlag_Set(FLAG_JULIUS_BATTLE_ENDED);
        gEwramData->gameState.stateFlags |= STATE_BOSS_DOOR_KEEPS_MUSIC;
        if (--entity->timer == 0xFF)
            entity->state++;
        break;
    case EVENT_SCENE_END:
        Interaction_End(entity, 1);
        break;
    }
    return ret;
}

/**
 * @brief 61FDC | Load the graphics (layer 0x11); delete the entity and
 * return 0 when that fails.
 */
s32 EventSceneJuliusBattleStart_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 result;
    u8 *palette = sJuliusEntityPalette;
    u8 *sheet = sJuliusSpriteSheet;

    if (Entity_LoadGraphics(entity, sEventSceneJuliusBattleStartGfx, palette, 0, sheet))
    {
        entity->spriteLayer = 0x11;
        result = 1;
    }
    else
    {
        EntityDelete(entity);
        result = 0;
    }
    return result;
}

/**
 * @brief 62020 | Release the graphics slot of sEventSceneJuliusBattleStartGfx
 * and continue with Interaction_End(1).
 */
void EventSceneJuliusBattleStart_Finish(struct EwramData_EntityData *entity)
{
    ObjGfx_Unload(ObjGfx_Find(sEventSceneJuliusBattleStartGfx));
    Interaction_End(entity, 1);
}

/**
 * @brief Init of event scene variant 20 (Object 0x20 spawnParam0 = 20,
 * sEventSceneCreateFuncs[20]). Set STATE_EVENT_RUNNING, BgPalette_StopColorFade
 * and ObjPalette_StopColorFade.
 */
void EventSceneJuliusBattleEnd_Init(void)
{
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
    BgPalette_StopColorFade();
    ObjPalette_StopColorFade();
}

/**
 * @brief Init of event scene variant 21 (Object 0x20 spawnParam0 = 21,
 * sEventSceneCreateFuncs[21]). End the entity (deleteRequested).
 */
void EventSceneJuliusBattleMusic_Init(struct EwramData_EntityData *entity)
{
    entity->deleteRequested = 1;
}

/**
 * @brief Update of event scene variant 21 (sEventSceneUpdateFuncs[21]); returns
 * the player input mask. Sound_Play(MUSIC_PLAYER_MUTE(0)),
 * Music_StartOverride(0x25), then continue with Interaction_End(1).
 */
s32 EventSceneJuliusBattleMusic_Update(struct EwramData_EntityData *entity)
{
    Sound_Play(MUSIC_PLAYER_MUTE(0));
    Music_StartOverride(0x25);
    Interaction_End(entity, 1);
    return 0;
}

/* Steps of EventSceneChaoticRealmMessages_Wait (entity->stage). */
enum {
    EVENT_SCENE_REALM_WAIT_START = 0,
    EVENT_SCENE_REALM_WAIT_COUNT = 1,
    EVENT_SCENE_REALM_WAIT_DONE = 2,
};

/**
 * @brief 62098 | Event wait step: first time set textWindowPause and start a
 * duration frame timer; returns 1 while waiting, 0 once done (stage 2).
 */
s32 EventSceneChaoticRealmMessages_Wait(struct EwramData_EntityData *entity, s32 duration)
{
    struct EwramData *ewram = gEwramData;
    s32 waiting = 1;

    if (entity->stage == EVENT_SCENE_REALM_WAIT_START)
    {
        ewram->gameState.textWindowPause = waiting;
        entity->timer = duration;
        entity->stage++;
    }
    else if (entity->stage == EVENT_SCENE_REALM_WAIT_COUNT)
    {
        if ((u8)--entity->timer == 0xFF)
            entity->stage++;
    }
    else
    {
        waiting = 0;
    }
    return waiting;
}

/* Steps of EventSceneChaoticRealmMessages_Update. */
enum {
    EVENT_SCENE_REALM_MESSAGES_DELAY = 0,
    EVENT_SCENE_REALM_MESSAGES_WALK_PLAYER = 1,
    EVENT_SCENE_REALM_MESSAGES_WAIT_TEXT = 2,
    EVENT_SCENE_REALM_MESSAGES_WAIT_MUSIC = 3,
};

/**
 * @brief Update of event scene variant 22 (sEventSceneUpdateFuncs[22]); returns
 * the player input mask.
 */
s32 EventSceneChaoticRealmMessages_Update(struct EwramData_EntityData *entity)
{
    s32 ret = 0;
    struct EwramData *ew = gEwramData;
    s16 state = entity->state;
    struct EwramData_EntityData *player;

    switch (state)
    {
    case REALM_MESSAGES_STATE_START:
        Music_StartOverride(0x2D);
        if (GameFlag_GetMask(FLAG_CHAOTIC_REALM_MESSAGES))
        {
            entity->deleteRequested = 1;
            return;
        }
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        entity->state++;
        entity->stage = 0;
        entity->subState = EVENT_SCENE_REALM_MESSAGES_DELAY;
        break;
    case REALM_MESSAGES_STATE_START_TALK:
        Display_SaveState();
        TextWindow_Begin(TEXT_CHAOTIC_REALM_MESSAGES);
        ew->gameState.textWindowPause = 1;
        entity->state++;
        entity->stage = 0;
        entity->subState = EVENT_SCENE_REALM_MESSAGES_DELAY;
        break;
    case REALM_MESSAGES_STATE_TALK:
        if (TextWindow_Update())
        {
            entity->state = EVENT_SCENE_END;
            GameFlag_Set(FLAG_CHAOTIC_REALM_MESSAGES);
            Interaction_End(entity, 1);
            Display_RestoreState();
            Sound_Play(MUSIC_PLAYER_MUTE(1));
            gEwramData->musicOverrideSong = 0x2D;
            PlaySong(0x2D);
            return;
        }
        switch (entity->subState)
        {
        case EVENT_SCENE_REALM_MESSAGES_DELAY:
            if (!EventSceneChaoticRealmMessages_Wait(entity, 0x40))
            {
                entity->subState++;
                entity->stage = 0;
            }
            break;
        case EVENT_SCENE_REALM_MESSAGES_WALK_PLAYER:
            player = gEwramData->playerState.player;
            if ((s16)player->posX.split.pixel > 0x9F)
            {
                ret = KEY_LEFT;
                break;
            }
            player->posX.split.pixel = 0x9F;
            entity->subState++;
            entity->stage = 0;
            break;
        case EVENT_SCENE_REALM_MESSAGES_WAIT_TEXT:
            if (!EventSceneChaoticRealmMessages_Wait(entity, 0x40))
                ew->gameState.textWindowPause = 0;
            break;
        case EVENT_SCENE_REALM_MESSAGES_WAIT_MUSIC:
            if (!EventSceneChaoticRealmMessages_Wait(entity, 0x40))
            {
                Sound_StopTracked(0x2D);
                Music_SetCurrent(MUS_YOURE_NOT_ALONE_2);
                ew->gameState.textWindowPause = 0;
            }
            break;
        }
        break;
    }
    return ret;
}

/**
 * @brief Init of event scene variant 22 (Object 0x20 spawnParam0 = 22,
 * sEventSceneCreateFuncs[22]). Same as EventSceneGrahamSeesSomaPower_Init.
 */
void EventSceneChaoticRealmMessages_Init(void)
{
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
}

/**
 * @brief Init of event scene variant 23 (Object 0x20 spawnParam0 = 23,
 * sEventSceneCreateFuncs[23]).
 */
void EventSceneReturnHome_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ram;
    struct BgLayerState *background;
    if (!(gEwramData->gameState.stateFlags & STATE_ENDING_GRAHAM))
    {
        entity->deleteRequested = 1;
        return;
    }
    if (!Entity_SetupFromObjectTable(entity, 0))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    ram = gEwramData;
    background = &ram->bgInfo[1];
    entity->posX.split.pixel = 64 - background->xPos.split.pixel;
    entity->posY.split.pixel = 192 - background->yPos.split.pixel;
    entity->flipX = 0;
    ram->playerState.player->posX.split.pixel = entity->posX.split.pixel + 32;
    ram->playerState.player->posY.split.pixel = entity->posY.split.pixel;
    ram->playerState.player->flipX = 0;
    entity->ext.event23.actor = Entity_CreateFromObjectTable(1);
    if (!entity->ext.event23.actor)
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.event23.actor->posX.split.pixel = entity->posX.split.pixel + 96;
    entity->ext.event23.actor->posY.split.pixel = entity->posY.split.pixel + 1;
    Anim_StartIndexed(entity->ext.event23.actor, 1, 0, 1);
    entity->ext.event23.actor->flipX = 0;
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
    BgPalette_StartColorFade(31, 31, 31, 0, 0x10000, 128);
    ObjPalette_StartColorFade(31, 31, 31, 0, 0x10000, 128);
    DMA_FILL_32(3, 0, (void *)(VRAM_BASE + 0x4000), 0x2000);
    DMA_FILL_16(3, 0, (void *)(BG_SCREEN_ADDR(28)), 0x800);
    gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
    gEwramData->gameState.stateFlags |= STATE_ENDING_SEQUENCE;
    Music_SetCurrent(MUS_PREMONITION_3);
}

/**
 * @brief Update of event scene variant 23 (sEventSceneUpdateFuncs[23]); returns
 * the player input mask.
 */
s32 EventSceneReturnHome_Update(struct EwramData_EntityData *entity)
{
    s32 ret = 0;
    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
    Game_SetMenusEnabled(0);
    switch (entity->state)
    {
    case RETURN_HOME_STATE_SETUP:
        if (entity->subState == 0)
        {
            DMA_FILL_32(3, 0, (void *)(VRAM_BASE + 0x4000), 0x2000);
            DMA_FILL_16(3, 0, (void *)(BG_SCREEN_ADDR(28)), 0x800);
            gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
            gEwramData->gameState.stateFlags |= STATE_ENDING_SEQUENCE;
            entity->timer = 128;
            entity->subState++;
        }
        if (--entity->timer == 255)
        {
            TextWindow_Begin(TEXT_RETURN_HOME);
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case RETURN_HOME_STATE_TALK:
        if (TextWindow_Update())
        {
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 255);
            ObjPalette_StartColorFade(0, 0, 0, 0x10000, 0, 255);
            gIwramData.dispCnt &= ~DCNT_BG0;
            GameFlag_Set(FLAG_RETURNED_HOME);
            Sound_Play(MUSIC_PLAYER_MUTE(0));
        }
        break;
    case RETURN_HOME_STATE_FADE_OUT:
        if (!BgPalette_GetPendingFades())
        {
            entity->state = EVENT_SCENE_END;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case EVENT_SCENE_END:
        gEwramData->gameState.systemFlags |= 1;
        SaveData_SaveSystemFlags();
        SaveData_ResaveSlotAfterEnding(gEwramData->gameState.currentSaveSlot, 0);
        TextWindow_Close();
        gEwramData->gameState.subMode = SUB_MODE_CREDITS;
        break;
    }
    Player_StartScriptedAnimation(0, 0, 0, 0);
    gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
    return ret;
}

/**
 * @brief Set up event scene 24: place the object at room (64, 192) facing right
 * with the player 24 px to its right, set STATE_EVENT_RUNNING and STATE_HUD_HIDDEN, clear
 * the HUD graphics and map, play song 24.
 */
void EventSceneEndingWakeUp_Setup(struct EwramData_EntityData *entity)
{
    struct EwramData *ram;
    struct BgLayerState *background;

    if (!Entity_SetupFromObjectTable(entity, 0))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 4, 0, 1);
    Anim_Update(entity);

    ram = gEwramData;
    background = &ram->bgInfo[1];
    entity->posX.split.pixel = 64 - background->xPos.split.pixel;
    entity->posY.split.pixel = 192 - background->yPos.split.pixel;
    entity->flipX = 0;
    ram->playerState.player->posX.split.pixel = entity->posX.split.pixel + 24;
    ram->playerState.player->posY.split.pixel = entity->posY.split.pixel;
    ram->playerState.player->flipX = 0;

    gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
    gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
    DMA_FILL_32(3, 0, (void *)(VRAM_BASE + 0x4000), 0x2000);
    DMA_FILL_16(3, 0, (void *)(BG_SCREEN_ADDR(28)), 0x800);
    Music_SetCurrent(MUS_ENDING);
}

/* Steps of EventSceneEndingWakeUp_Update. */
enum {
    EVENT_SCENE_WAKE_UP_STATE_FADE_IN = 0,
    EVENT_SCENE_WAKE_UP_STATE_DELAY = 1,
    EVENT_SCENE_WAKE_UP_STATE_TALK = 2,
    EVENT_SCENE_WAKE_UP_STATE_FADE_OUT = 3,
};

/* Steps of EVENT_SCENE_WAKE_UP_STATE_TALK (entity->subState). */
enum {
    WAKE_UP_TALK_LIE = 0,
    WAKE_UP_TALK_FACE_RIGHT = 1,
    WAKE_UP_TALK_FACE_LEFT = 2,
};

/**
 * @brief Update of event scene variant 24 (sEventSceneUpdateFuncs[24]); returns
 * the player input mask.
 */
s32 EventSceneEndingWakeUp_Update(struct EwramData_EntityData *entity)
{
    s32 ret = 0;
    s32 stage = entity->state;
    switch (stage)
    {
    case EVENT_SCENE_WAKE_UP_STATE_FADE_IN:
        if (entity->subState == 0)
        {
            if (entity->stage == 0)
            {
                BgPalette_StartColorFade(31, 31, 31, 0, 0x10000, 128);
                ObjPalette_StartColorFade(31, 31, 31, 0, 0x10000, 128);
                entity->stage++;
            }
            else if (BgPalette_GetPendingFades())
            {
                entity->subState++;
                entity->stage = 0;
            }
        }
        else
        {
            EventSceneEndingWakeUp_Setup(entity);
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            entity->timer = 255;
        }
        Player_StartScriptedAnimation(81, 0, 0, 0);
        break;
    case EVENT_SCENE_WAKE_UP_STATE_DELAY:
        if (--entity->timer == 255)
        {
            s32 selected = 0;
            if (SoulInventory_GetCompletionTenths() > 799)
                selected = 1;
            if (selected)
            {
                TextWindow_Begin(TEXT_ENDING_WAKE_UP_BEST);
                entity->ext.event24.answer = stage;
            }
            else
            {
                TextWindow_Begin(TEXT_ENDING_WAKE_UP);
                entity->ext.event24.answer = 0;
            }
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
        }
        Player_StartScriptedAnimation(81, 0, 0, 0);
        break;
    case EVENT_SCENE_WAKE_UP_STATE_TALK:
        if (TextWindow_Update())
        {
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 255);
            ObjPalette_StartColorFade(0, 0, 0, 0x10000, 0, 255);
            gIwramData.dispCnt &= ~DCNT_BG0;
            SaveData_RecordFullClear();
            Sound_Play(MUSIC_PLAYER_MUTE(0));
        }
        else if (entity->subState == WAKE_UP_TALK_LIE)
        {
            Player_StartScriptedAnimation(81, 0, 0, 0);
            break;
        }
        else if (entity->subState == WAKE_UP_TALK_FACE_RIGHT)
        {
            gEwramData->playerState.player->flipX = 1;
            if (entity->animScriptIndex != 0)
                Anim_StartIndexed(entity, 0, 0, 0);
        }
        else
            gEwramData->playerState.player->flipX = 0;
        break;
    case EVENT_SCENE_WAKE_UP_STATE_FADE_OUT:
        if (!BgPalette_GetPendingFades())
        {
            TextWindow_Close();
            GameFlag_Set(FLAG_ENDING_SEEN);
            gEwramData->gameState.subMode = SUB_MODE_CREDITS;
        }
        else if (entity->ext.event24.answer)
        {
            if ((s16)gEwramData->playerState.player->posX.split.pixel - 12 > (s16)entity->posX.split.pixel)
            {
                if (entity->animScriptIndex != 6)
                    Anim_StartIndexed(entity, 6, 0, 1);
                entity->posX.whole += 0x2000;
            }
            else if (entity->animScriptIndex != 1)
                Anim_StartIndexed(entity, 1, 0, 0);
        }
        break;
    }
    if (entity->state)
        Anim_Update(entity);
    gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
    return ret;
}
