#include "debug_event_menu.h"
#include "bg_and_collision.h"
#include "in_game.h"
#include "map_flags.h"
#include "soul_inventory.h"
#include "player_level.h"
#include "gba.h"

#include "constants/main.h"

#include "data/interrupt_table.h"
#include "data/debug_font.h"
#include "data/rooms.h"

#include "structs/agb_sram.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "equipment_menu.h"
#include "item_menu.h"
#include "menu_common.h"
#include "player_soma.h"
#include "main_menu.h"
#include "constants/game_flags.h"
#include "constants/equipment.h"
#include "constants/soul_ids.h"
#include "constants/soul_types.h"
extern int sprintf(char *, const char *, ...);

const u16 sDebugEventMenuPalette[] = {
    0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x7FFF, 0x001F, 0x001F, 0x001F, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x7FFF, 0x03E0, 0x03E0, 0x03E0, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x7FFF, 0x7C00, 0x7C00, 0x7C00, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

/* Steps of GameModeDebugEventMenuUpdate. */
enum {
    DEBUG_EVENT_MENU_STATE_SELECT_EVENT = 1,
    DEBUG_EVENT_MENU_STATE_SELECT_SAVE_SLOT = 2,
    DEBUG_EVENT_MENU_STATE_PROLOGUE = 3,
    DEBUG_EVENT_MENU_STATE_MEET_GRAHAM = 4,
    DEBUG_EVENT_MENU_STATE_MEET_YOKO = 5,
    DEBUG_EVENT_MENU_STATE_MEET_J = 6,
    DEBUG_EVENT_MENU_STATE_GRAHAM_CLAIMS_DRACULA = 7,
    DEBUG_EVENT_MENU_STATE_YOKO_PLANS_TRAP = 8,
    DEBUG_EVENT_MENU_STATE_RESCUE_YOKO = 9,
    DEBUG_EVENT_MENU_STATE_J_REGAINS_MEMORIES = 10,
    DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE = 11,
    DEBUG_EVENT_MENU_STATE_JULIUS_BATTLE = 12,
    DEBUG_EVENT_MENU_STATE_CHAOS_BATTLE = 13,
    DEBUG_EVENT_MENU_STATE_MEET_HAMMER = 14,
    DEBUG_EVENT_MENU_STATE_YOKO_WOUNDED = 15,
    DEBUG_EVENT_MENU_STATE_ENDING_BAD = 16,
    DEBUG_EVENT_MENU_STATE_ENDING_TRUE = 17,
    DEBUG_EVENT_MENU_STATE_ENDING_JULIUS = 18,
    DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2 = 19,
    DEBUG_EVENT_MENU_STATE_ENDING_SEQUENCE = 20,
    DEBUG_EVENT_MENU_STATE_EXIT = 21,
};

/**
 * @brief 38A38 | Debug event menu (debug menu entry "4531", "DEBUG MODE --usr04531--"): pick and start an event scene
 * 
 * @return s32 Game mode, -1 is no change, -2 is next game mode, else the specified game mode
 */
s32 GameModeDebugEventMenuUpdate(void)
{
    s32 gameMode;
    struct PlayerStatus *playerStatus;

    // 080E2668
    void *subroutine_arg0[] = {
        &sTopFloor04,
        &sCorridor25,
        &sStudy14,
        &sCorridor07,
        &sClockTower34,
        &sClockTower12,
        &sReservoir10,
        &sArena00,
        &sTopFloor11,
        &sGarden07,
        &sRealm13,
        &sStudy15,
        &sCorridor03,
        &sEndingRoomDefinition,
        &sRealm40,
        &sEndingRoomDefinition,
        &sTopFloor04,
        &sChaosFightDeathRoom,
    };

    gameMode = GAME_MODE_SAME_MODE;
    if (gEwramData->debugEventMenuState == 0)
    {
        gEwramData->debugEventMenuState = DEBUG_EVENT_MENU_STATE_SELECT_EVENT;
    }

    switch (gEwramData->debugEventMenuState)
    {
    case DEBUG_EVENT_MENU_STATE_SELECT_EVENT:
        gEwramData->debugEventMenuState = DebugEventMenu_UpdateEventMenu();
        if (gEwramData->debugEventMenuState != DEBUG_EVENT_MENU_STATE_SELECT_EVENT)
        {
            gEwramData->debugEventMenuSubStage = 0;
        }
        break;

    case DEBUG_EVENT_MENU_STATE_SELECT_SAVE_SLOT:
        gameMode = DebugEventMenu_SelectSaveSlot();
        break;

    case DEBUG_EVENT_MENU_STATE_PROLOGUE:
    case DEBUG_EVENT_MENU_STATE_MEET_GRAHAM:
    case DEBUG_EVENT_MENU_STATE_MEET_YOKO:
    case DEBUG_EVENT_MENU_STATE_MEET_J:
    case DEBUG_EVENT_MENU_STATE_GRAHAM_CLAIMS_DRACULA:
    case DEBUG_EVENT_MENU_STATE_YOKO_PLANS_TRAP:
    case DEBUG_EVENT_MENU_STATE_RESCUE_YOKO:
    case DEBUG_EVENT_MENU_STATE_J_REGAINS_MEMORIES:
    case DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE:
    case DEBUG_EVENT_MENU_STATE_JULIUS_BATTLE:
    case DEBUG_EVENT_MENU_STATE_CHAOS_BATTLE:
    case DEBUG_EVENT_MENU_STATE_MEET_HAMMER:
    case DEBUG_EVENT_MENU_STATE_YOKO_WOUNDED:
    case DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2:
        if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_JULIUS_BATTLE)
        {
            gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_GRAHAM;
            GameFlag_Set(FLAG_SOMA_AWAKENED);
        }
        else if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_J_REGAINS_MEMORIES)
        {
            gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_BALORE;
        }
        else if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2)
        {
            GameFlag_Set(FLAG_GRAHAM_BATTLE_STARTED);
        }

        GameFlag_Set(FLAG_PROLOGUE_DONE);
        gameMode = DebugEventMenu_RunEventGame();
        if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2 && gEwramData->debugEventMenuSubStage == 1)
        {
            gEwramData->playerStatus.equippedRedSoul = RED_SOUL_FLAME_DEMON;
            gEwramData->playerStatus.equippedBlueSoul = BLUE_SOUL_GIANT_BAT;
            gEwramData->playerStatus.equippedYellowSoul = YELLOW_SOUL_SUCCUBUS;
        }
        break;

    case DEBUG_EVENT_MENU_STATE_ENDING_BAD:
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_CHAOS;
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_JULIUS;
        gEwramData->gameState.stateFlags |= STATE_ENDING_GRAHAM;
        gameMode = DebugEventMenu_RunEventGame();
        break;

    case DEBUG_EVENT_MENU_STATE_ENDING_TRUE:
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_GRAHAM;
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_JULIUS;
        gEwramData->gameState.stateFlags |= STATE_ENDING_CHAOS;
        gameMode = DebugEventMenu_RunEventGame();
        break;

    case DEBUG_EVENT_MENU_STATE_ENDING_JULIUS:
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_GRAHAM;
        gEwramData->gameState.stateFlags &= ~STATE_ENDING_CHAOS;
        gEwramData->gameState.stateFlags |= STATE_ENDING_JULIUS;
        gameMode = DebugEventMenu_RunEventGame();
        break;

    case DEBUG_EVENT_MENU_STATE_ENDING_SEQUENCE:
        gEwramData->gameState.stateFlags |= STATE_ENDING_SEQUENCE;
        gameMode = DebugEventMenu_RunEventGame();
        break;

    case DEBUG_EVENT_MENU_STATE_EXIT:
        gEwramData->debugEventMenuState = 0;
        gEwramData->debugEventMenuSubStage = 0;
        gEwramData->debugEventMenuState = 0;
        gameMode = GAME_MODE_DEBUG;
        break;
    }

    GameFlag_Set(FLAG_PROLOGUE_DONE);
    if (gEwramData->debugEventMenuSubStage == 1)
    {
        if (gEwramData->debugEventMenuState >= DEBUG_EVENT_MENU_STATE_PROLOGUE)
        {
            gEwramData->gameState.currentRoomDefinition = subroutine_arg0[gEwramData->debugEventMenuState - 3];

            playerStatus = &gEwramData->playerStatus;
            if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2)
            {
                Player_SetLevel(0x63);
            }
            else
            {
                Player_SetLevel(0x2D);
            }
            playerStatus->currentHP = playerStatus->maxHP;
            playerStatus->currentMP = playerStatus->maxMP;

            if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_YOKO_WOUNDED)
            {
                GameFlag_Set(FLAG_YOKO_RESCUED);
            }
        }
    }

    if (gEwramData->debugEventMenuState == DEBUG_EVENT_MENU_STATE_SELECT_EVENT)
    {
        if (gEwramData->inputData.newInput & (KEY_SELECT | KEY_B))
        {
            gEwramData->debugEventMenuState = DEBUG_EVENT_MENU_STATE_EXIT;
        }

        if (gEwramData->inputData.newInput & KEY_START)
        {
            gEwramData->gameState.currentRoomDefinition = &sCorridor01;
            return 4;
        }
    }

    return gameMode;
}

struct DebugEventMenuEntry {
    u8 *label; // string ptr
    s32 eventState;
};

/**
 * @brief Draw the paged "DEBUG MODE --usr04531--" event list, move the cursor
 * and return the chosen event state on A (1 while choosing).
 */
s32 DebugEventMenu_UpdateEventMenu(void)
{
    s32 pageStart;
    s32 prevPageStart;
    s32 index;
    u16 input;
    s32 ret;
    s32 row;

    // 080E281C
    struct DebugEventMenuEntry subroutine_arg0[] = {
        [0] = {
            .label = "EVENT02:GRA :",
            .eventState = DEBUG_EVENT_MENU_STATE_MEET_GRAHAM
        },
        [1] = {
            .label = "EVENT03:YOKO:",
            .eventState = DEBUG_EVENT_MENU_STATE_MEET_YOKO
        },
        [2] = {
            .label = "EVENT04:JB  :",
            .eventState = DEBUG_EVENT_MENU_STATE_MEET_J
        },
        [3] = {
            .label = "EVENT05:GRA :HYOUHEN",
            .eventState = DEBUG_EVENT_MENU_STATE_GRAHAM_CLAIMS_DRACULA
        },
        [4] = {
            .label = "EVENT06:YOKO:TSUISEKI",
            .eventState = DEBUG_EVENT_MENU_STATE_YOKO_PLANS_TRAP
        },
        [5] = {
            .label = "EVENT07:YOKO:SANGEKI",
            .eventState = DEBUG_EVENT_MENU_STATE_RESCUE_YOKO
        },
        [6] = {
            .label = "EVENT08:JB  :KIOKU",
            .eventState = DEBUG_EVENT_MENU_STATE_J_REGAINS_MEMORIES
        },
        [7] = {
            .label = "EVENT09:GRA :VS GRAHAM",
            .eventState = DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE
        },
        [8] = {
            .label = "EVENT10:JB  :VS BELMONDO",
            .eventState = DEBUG_EVENT_MENU_STATE_JULIUS_BATTLE
        },
        [9] = {
            .label = "EVENT11:    :VS CHAOS",
            .eventState = DEBUG_EVENT_MENU_STATE_CHAOS_BATTLE
        },
        [10] = {
            .label = "EVENT12:ENDING_BAD",
            .eventState = DEBUG_EVENT_MENU_STATE_ENDING_BAD
        },
        [11] = {
            .label = "EVENT13:ENDING_TRUE",
            .eventState = DEBUG_EVENT_MENU_STATE_ENDING_TRUE
        },
        [12] = {
            .label = "EVENT14:SYOUNIN",
            .eventState = DEBUG_EVENT_MENU_STATE_MEET_HAMMER
        },
        [13] = {
            .label = "EVENT16:YOKO HINSHI",
            .eventState = DEBUG_EVENT_MENU_STATE_YOKO_WOUNDED
        },
        [14] = {
            .label = "EVENTJB:ENDING_BELMONDO",
            .eventState = DEBUG_EVENT_MENU_STATE_ENDING_JULIUS
        },
        [15] = {
            .label = "EVENT09_05:VS GRAHAM2",
            .eventState = DEBUG_EVENT_MENU_STATE_GRAHAM_BATTLE_2
        },
        [16] = {
            .label = "EVENTED:ENDING CHAOS",
            .eventState = DEBUG_EVENT_MENU_STATE_ENDING_SEQUENCE
        },
        [17] = {
            .label = NULL,
            .eventState = 0
        },
    };

    input = gEwramData->inputData.repeatedInput;
    ret = 1;

    DMA_COPY_16(3, &sDebugEventMenuPalette, PALRAM_BASE, 0x80);
    BgCmdBuffer_WriteString(1, 1, 1, "DEBUG MODE --usr04531--"); // "DEBUG MODE --usr04531--"

    prevPageStart = ((u32 *)&gEwramData->debugMenuWork)[0];
    pageStart = (gEwramData->debugEventMenuSubStage / 17) * 17;
    ((u32 *)&gEwramData->debugMenuWork)[0] = pageStart;
    if (prevPageStart != pageStart)
    {
        DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
    }

    ((u32 *)&gEwramData->debugMenuWork)[2] = 0;
    for (index = ((u32 *)&gEwramData->debugMenuWork)[0]; subroutine_arg0[index].label != NULL; index++)
    {
        if (((s32 *)&gEwramData->debugMenuWork)[2] <= 0x10)
        {
            ((u32 *)&gEwramData->debugMenuWork)[2] += 1;
        }
    }
    ((u32 *)&gEwramData->debugMenuWork)[1] = ((u32 *)&gEwramData->debugMenuWork)[0] + ((u32 *)&gEwramData->debugMenuWork)[2];

    if (gEwramData->inputData.newInput & KEY_A)
    {
        DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
        ret = subroutine_arg0[gEwramData->debugEventMenuSubStage].eventState;
        return ret;
    }

    if (input & KEY_UP)
    {
        if ((gEwramData->debugEventMenuSubStage % 17) != 0)
        {
            gEwramData->debugEventMenuSubStage -= 1;
        }
        else
        {
            gEwramData->debugEventMenuSubStage = ((u32 *)&gEwramData->debugMenuWork)[1] - 1;
        }
    }
    else if (input & KEY_DOWN)
    {
        if ((((gEwramData->debugEventMenuSubStage + 1) % 17) == 0) || ((gEwramData->debugEventMenuSubStage + 1) >= ((s32 *)&gEwramData->debugMenuWork)[1]))
        {
            gEwramData->debugEventMenuSubStage = ((u32 *)&gEwramData->debugMenuWork)[0];
        }
        else
        {
            gEwramData->debugEventMenuSubStage += 1;
        }
    }
    else if (input & KEY_R)
    {
        if ((gEwramData->debugEventMenuSubStage + 0x11) < index)
        {
            gEwramData->debugEventMenuSubStage += 0x11;
        }
        else
        {
            gEwramData->debugEventMenuSubStage = index - 1;
        }
    }
    else if (input & KEY_L)
    {
        if (gEwramData->debugEventMenuSubStage > 0x11)
        {
            gEwramData->debugEventMenuSubStage -= 0x11;
        }
        else
        {
            gEwramData->debugEventMenuSubStage = 0;
        }
    }

    index = ((u32 *)&gEwramData->debugMenuWork)[0];
    row = 0;
    for (; index < (s32)(((u32 *)&gEwramData->debugMenuWork)[0] + ((u32 *)&gEwramData->debugMenuWork)[2]);)
    {
        BgCmdBuffer_WriteString(4, 2 + row, (index == gEwramData->debugEventMenuSubStage) ? 1 : 3, subroutine_arg0[index].label);
        index++;
        row++;
    }
    return ret;
}

s32 sDebugSoulTypeCounts[] = {
    0x37, 0x18, 0x23, 0x8
};

s32 sDebugItemTypeCounts[] = {
    0x20, 0x3B, 0x2D
};

/* Steps of DebugEventMenu_RunEventGame. */
enum {
    DEBUG_EVENT_MENU_RUN_INIT = 0,
    DEBUG_EVENT_MENU_RUN_WAIT = 1,
    DEBUG_EVENT_MENU_RUN_GAME = 2,
};

/**
 * @brief Set up a new game with all souls, items and abilities, then run
 * GameModeInGameUpdate with the debug HP/MP/position overlay and the
 * L+R level-up cheat.
 */
s32 DebugEventMenu_RunEventGame(void)
{
    s32 j;
    s32 i;
    s32 result;
    struct PlayerStatus *playerStatus;
    s16 roomY;
    s16 roomX;
    struct GameState *gameState;
    struct EwramData_EntityData *player;

    gameState = &gEwramData->gameState;
    playerStatus = &gEwramData->playerStatus;
    player = gEwramData->playerState.player;
    result = -1;

    switch (gEwramData->debugEventMenuSubStage)
    {
    case DEBUG_EVENT_MENU_RUN_INIT:
        gameState->subMode = SUB_MODE_START;
        DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x2000);
        Player_InitNewGameIfNeeded();
        gEwramData->playerStatus.equippedRedSoul = RED_SOUL_LIGHTNING_DOLL;
        gEwramData->playerStatus.equippedBlueSoul = BLUE_SOUL_BLACK_PANTHER;
        Player_EquipItem(EQUIP_KIND_WEAPON, WEAPON_INDEX(ITEM_ID_BASTARD_SWORD));

        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < sDebugSoulTypeCounts[i]; j++)
            {
                SoulInventory_AddAmountToFirstGroupTotal(i, j, 1);
            }
        }
        SoulInventory_AddAmountToSoulTotal(SOUL_TYPE_RED, RED_SOUL_WINGED_SKELETON - 1, 7);

        for (i = 3; i < 6; i++)
        {
            for (j = 0; j < sDebugItemTypeCounts[i - 3]; j++)
            {
                switch (i)
                {
                case 3:
                    gEwramData->playerStatus.itemInventory[j] = 1;
                    break;

                case 4:
                    gEwramData->playerStatus.weaponInventory[j] = 1;
                    break;

                case 5:
                    gEwramData->playerStatus.armorInventory[j] = 1;
                    break;
                }
            }
        }

        Player_SetAbility(ABILITY_BACKDASH, 1);
        Player_SetAbility(ABILITY_SLIDE, 1);
        Player_SetAbility(ABILITY_DOUBLE_JUMP, 1);
        Player_SetAbility(ABILITY_DIVE_KICK, 1);
        Player_SetAbility(ABILITY_HIGH_JUMP, 1);
        Player_SetAbility(ABILITY_TIME_STOP_IMMUNITY, 1);

        Player_ClearEquipmentAndSoulLists();
        gEwramData->gameState.currentRoomDefinition = &sGarden07;
        gEwramData->debugEventMenuSubStage = DEBUG_EVENT_MENU_RUN_WAIT;
        break;

    case DEBUG_EVENT_MENU_RUN_WAIT:
        gEwramData->debugEventMenuSubStage = DEBUG_EVENT_MENU_RUN_GAME;
        break;

    case DEBUG_EVENT_MENU_RUN_GAME:
        if ((gameState->subMode != SUB_MODE_PAUSE_MENU) && (gEwramData->debugEventMenuFlags & 4))
        {
            DMA_COPY_32(3, &sDebugPalette, PALRAM_BASE + 0x160, 0x40);
            roomX = GetEntityRoomXPositionInteger(gEwramData->playerState.player);
            roomY = GetEntityRoomYPositionInteger(gEwramData->playerState.player);
            {
                char text[29];

                sprintf(text, "HP=%3d MP=%3d", gEwramData->playerStatus.currentHP, gEwramData->playerStatus.currentMP);
                BgCmdBuffer_WriteString(0xE, 4, 0xC, (u8 *)text);

                sprintf(text, "%004x:%004x", roomX, roomY);
                BgCmdBuffer_WriteString(0xE, 5, 0xC, (u8 *)text);
            }
        }

        if (gEwramData->debugEventMenuFlags & 2)
        {
            playerStatus->equippedRedSoul = RED_SOUL_CHRONOMAGE;
            playerStatus->equippedBlueSoul = BLUE_SOUL_BLACK_PANTHER;
            playerStatus->equippedYellowSoul = YELLOW_SOUL_IRON_GOLEM;
            Player_RefreshEquipmentStats();
            playerStatus->currentExperience = 0x86470;
            Player_ApplyEarnedLevels(playerStatus);
            playerStatus->currentHP = playerStatus->maxHP;
            playerStatus->currentMP = playerStatus->maxMP;
            gEwramData->debugEventMenuFlags &= ~0x2;
        }

        result = GameModeInGameUpdate();
        if (((gEwramData->inputData.heldInput & (KEY_L | KEY_R)) == 0x300) && ((gEwramData->inputData.newInput & KEY_START) == 0x8))
        {
            if (gEwramData->debugEventMenuFlags & 4)
            {
                gEwramData->debugEventMenuFlags &= ~4;
            }
            else
            {
                gEwramData->debugEventMenuFlags |= 4;
            }
        }

        if (((gEwramData->inputData.heldInput & (KEY_L | KEY_R)) == 0x300) && ((gEwramData->inputData.newInput & KEY_B) == 0x2))
        {
            if (gEwramData->paused)
            {
                gEwramData->debugEventMenuFlags |= 2;
            }
        }
        break;
    }

    return result;
}

/* Steps of DebugEventMenu_SelectSaveSlot. */
enum {
    DEBUG_EVENT_MENU_SAVE_OPEN = 0,
    DEBUG_EVENT_MENU_SAVE_UPDATE = 1,
};

/**
 * @brief Debug event menu state 2: open the save select screen; on a choice
 * start the game at room sDebugEventMenuRoom2 (return 4), on cancel return 0.
 */
s32 DebugEventMenu_SelectSaveSlot(void)
{
    s32 result;
    struct EwramData_EntityData *entity;

    entity = &gEwramData->entityData[0x12];
    result = -1;

    switch (gEwramData->debugEventMenuSubStage)
    {
    case DEBUG_EVENT_MENU_SAVE_OPEN:
        SaveSelect_Open(entity);
        gEwramData->debugEventMenuSubStage += 1;
        break;

    case DEBUG_EVENT_MENU_SAVE_UPDATE:
        switch (SaveSelect_Update(entity))
        {
        case -1:
            result = 0;
            break;

        case 0:
            result = -1;
            break;

        case 1:
            gEwramData->gameState.currentRoomDefinition = &sDebugEventMenuRoom2;
            result = 4;
            break;
        }

        if (result != -1)
        {
            gEwramData->debugEventMenuSubStage = DEBUG_EVENT_MENU_SAVE_OPEN;
            SaveSelect_Close(entity);
        }
        break;
    }

    return result;
}
