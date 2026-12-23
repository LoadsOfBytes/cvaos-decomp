#ifndef TEXT_IDS_CONSTANTS_H
#define TEXT_IDS_CONSTANTS_H

/*
 * Text ids: argument of Text_GetLocalizedEntry, which adds the offset of the
 * language (0x3C4 texts each). Names follow the English texts. A plural name
 * is the first id of a run; add the index given in the comment.
 */
/* 0x001-0x00A: speaker names of the text window (control code 7) */
#define TEXT_UNKNOWN_DROP                  0x00A /* "???"; also the drop of an enemy that was not seen yet */

/* 0x00B-0x05A: story */
#define TEXT_INTRO_STORY                   0x00B /* scrolling text of the intro cutscene */
#define TEXT_PROLOGUE                      0x00C /* waking up in the castle and the first battle */
#define TEXT_PROLOGUE_MINA                 0x00D /* talking to Mina before leaving */
#define TEXT_PROLOGUE_ARIKADO              0x00E /* talking to Arikado before leaving */
#define TEXT_MEET_GRAHAM                   0x00F
#define TEXT_MEET_YOKO                     0x010
#define TEXT_MEET_J                        0x011
#define TEXT_GRAHAM_CLAIMS_DRACULA         0x012
#define TEXT_YOKO_PLANS_TRAP               0x013
#define TEXT_RESCUE_YOKO                   0x014
#define TEXT_J_REGAINS_MEMORIES            0x015
#define TEXT_GRAHAM_BATTLE_START           0x016
#define TEXT_GRAHAM_TRANSFORMS             0x017
#define TEXT_GRAHAM_LAST_WORDS             0x018
#define TEXT_OPEN_PORTAL                   0x019
#define TEXT_GRAHAM_SEES_SOMA_POWER        0x01A
#define TEXT_GRAHAM_NOT_DRACULA            0x01B
#define TEXT_SOMA_AWAKENS                  0x01C
#define TEXT_ARIKADO_CHAOS_PATH            0x01D /* where the chaos is */
#define TEXT_ARIKADO_GO_NOW                0x01E /* the same after asking a few times */
#define TEXT_JULIUS_BATTLE_START           0x01F
#define TEXT_JULIUS_BATTLE_END             0x020
#define TEXT_CHAOTIC_REALM_MESSAGES        0x022
#define TEXT_RETURN_HOME                   0x023
#define TEXT_ENDING_FAREWELLS              0x025 /* Yoko, Hammer, Julius and Arikado */
#define TEXT_ENDING_WAKE_UP_BEST           0x026 /* at least 80 % of the souls collected */
#define TEXT_ENDING_WAKE_UP                0x027
#define TEXT_MEET_HAMMER                   0x028
#define TEXT_HAMMER_TALK_MET               0x029
#define TEXT_HAMMER_TALK_TRAP              0x02A
#define TEXT_HAMMER_TALK_RESCUE            0x02B
#define TEXT_HAMMER_TALK_AWAKENED          0x02C
#define TEXT_HAMMER_WELCOME_BACK           0x02D
#define TEXT_MINA_TALK_PROLOGUE            0x02E
#define TEXT_MINA_TALK_HAMMER              0x02F
#define TEXT_MINA_TALK_RESCUE              0x030
#define TEXT_MINA_HOW_IS_YOKO              0x031 /* opening of CONVERSATION_MINA_ABOUT_YOKO */
#define TEXT_MINA_YOKO_UNCONSCIOUS         0x032
#define TEXT_MINA_YOKO_IN_PAIN             0x033
#define TEXT_MINA_YOKO_CRIES_OUT           0x034
#define TEXT_MINA_YOKO_CLOSING             0x035
#define TEXT_MINA_HOW_ARE_YOU              0x036 /* opening of CONVERSATION_MINA_WELL / TIRED / ILL */
#define TEXT_MINA_PERFECTLY_FINE           0x037
#define TEXT_MINA_A_BIT_TIRED              0x038
#define TEXT_MINA_ALRIGHT                  0x039
#define TEXT_MINA_WELL_CLOSING             0x03A /* empty */
#define TEXT_MINA_HEADACHES                0x03B
#define TEXT_MINA_BODY_HEAVY               0x03C
#define TEXT_MINA_UNEASY                   0x03D
#define TEXT_MINA_TIRED_CLOSING            0x03E
#define TEXT_MINA_EXHAUSTED                0x03F
#define TEXT_MINA_PASSING_OUT              0x040
#define TEXT_MINA_LOSING_CONTROL           0x041
#define TEXT_MINA_ILL_CLOSING              0x042
#define TEXT_MINA_TALK_AWAKENED            0x043
#define TEXT_MINA_ACTING_STRANGE           0x044 /* every further talk without healing after that */
#define TEXT_MINA_ARIKADO_MESSAGE          0x045 /* opening of CONVERSATION_HINT, followed by a TEXT_HINT_* */
#define TEXT_HINT_GLIDE                    0x046 /* the hints are in the order of MINA_HINT_* */
#define TEXT_HINT_SWAP_HP_MP               0x047
#define TEXT_HINT_WATER_WALL               0x048
#define TEXT_HINT_INVISIBLE_ENEMY          0x049
#define TEXT_HINT_TIME_STOP                0x04A
#define TEXT_HINT_JUMP_FROM_WATER          0x04B
#define TEXT_HINT_UNDERWATER               0x04C
#define TEXT_HINT_ALTAR_DEMON              0x04D
#define TEXT_HINT_ANCIENT_BOOKS            0x04E
#define TEXT_HINT_TWISTED_SPACE            0x04F
#define TEXT_HINT_CLOSING                  0x050
#define TEXT_HINT_CLOSING_AWAKENED         0x052
#define TEXT_MINA_TALK_GRAHAM              0x053
#define TEXT_YOKO_SILENT                   0x054 /* opening of CONVERSATION_YOKO_UNCONSCIOUS */
#define TEXT_YOKO_ASLEEP                   0x055
#define TEXT_YOKO_REGAIN_CONSCIOUSNESS     0x056
#define TEXT_YOKO_DONT_DIE                 0x057
#define TEXT_YOKO_CLOSING                  0x058 /* empty */
#define TEXT_YOKO_HALLUCINATES             0x059
#define TEXT_JULIUS_KEEPS_PROMISE          0x05A

/* 0x05B-0x25C: names and descriptions of the items and souls, in the order of
 * ITEM_ID_* and of the soul numbers (first soul of a kind = 1) */
#define TEXT_ITEM_NAMES                    0x05B /* sItemNameTextIds */
#define TEXT_RED_SOUL_NAMES                0x0E3
#define TEXT_BLUE_SOUL_NAMES               0x11B
#define TEXT_YELLOW_SOUL_NAMES             0x133
#define TEXT_ABILITY_NAMES                 0x156
#define TEXT_ITEM_DESCRIPTIONS             0x15C /* sItemDescriptionTextIds */
#define TEXT_RED_SOUL_DESCRIPTIONS         0x1E4
#define TEXT_BLUE_SOUL_DESCRIPTIONS        0x21C
#define TEXT_YELLOW_SOUL_DESCRIPTIONS      0x234
#define TEXT_ABILITY_DESCRIPTIONS          0x257

/* 0x25D-0x33E: bestiary, in the order of ENEMY_ID_* */
#define TEXT_ENEMY_NAMES                   0x25D /* sEnemyNameTextIds */
#define TEXT_ENEMY_DESCRIPTIONS            0x2CE

/* 0x33F-0x349: gold */
#define TEXT_GOLD_10                       0x33F
#define TEXT_GOLD_50                       0x340
#define TEXT_GOLD_500                      0x341
#define TEXT_GOLD_1000                     0x342
#define TEXT_GOLD_1                        0x343
#define TEXT_GOLD_5                        0x344
#define TEXT_GOLD_25                       0x345
#define TEXT_GOLD_100                      0x346
#define TEXT_GOLD_250                      0x347
#define TEXT_GOLD_400                      0x348
#define TEXT_GOLD_2000                     0x349

/* 0x34A-0x392: menus */
#define TEXT_SAVE_THE_GAME                 0x34A
#define TEXT_YES                           0x34B
#define TEXT_NO                            0x34D
#define TEXT_UNSEEN_ENEMY                  0x34E /* "?????????" */
#define TEXT_NONE                          0x34F /* "---": nothing equipped, soul not owned, no drop */
#define TEXT_DO_NOT_EQUIP                  0x350
#define TEXT_NOT_EQUIPPED                  0x351
#define TEXT_BUTTONS_RESTORE_DEFAULT       0x352
#define TEXT_BUTTONS_CONFLICT              0x353
#define TEXT_MAIN_MENU_START               0x354 /* the main menu descriptions are in the order of the choices */
#define TEXT_MAIN_MENU_COPY                0x355
#define TEXT_MAIN_MENU_DELETE              0x356
#define TEXT_MAIN_MENU_CHANGE_NAME         0x357
#define TEXT_COPY_SELECT_SOURCE            0x358
#define TEXT_COPY_SELECT_TARGET            0x359
#define TEXT_DELETE_SELECT                 0x35A
#define TEXT_START_NEW_GAME                0x35B
#define TEXT_LOAD_SAVED_GAME               0x35C
#define TEXT_BLANK                         0x35E /* three spaces */
#define TEXT_CANNOT_PAUSE                  0x360
#define TEXT_CANNOT_SAVE_YET               0x361 /* not before the first save in a save room */
#define TEXT_PAUSE_MENU_SOULS              0x362 /* the pause menu descriptions are in the order of pauseMenuPage */
#define TEXT_PAUSE_MENU_EQUIPMENT          0x363
#define TEXT_PAUSE_MENU_ITEMS              0x364
#define TEXT_PAUSE_MENU_ABILITIES          0x365
#define TEXT_PAUSE_MENU_PAUSE              0x366
#define TEXT_PAUSE_MENU_BUTTONS            0x367
#define TEXT_PAUSE_MENU_BESTIARY           0x368
#define TEXT_PAUSE_THE_GAME                0x36A
#define TEXT_GAME_SAVED                    0x36B
#define TEXT_SOUL_KIND_RED                 0x36C /* the soul kinds are in the order of SOUL_TYPE_* */
#define TEXT_SOUL_KIND_BLUE                0x36D
#define TEXT_SOUL_KIND_YELLOW              0x36E
#define TEXT_SOUL_KIND_ABILITY             0x36F
#define TEXT_LINK_INTERRUPTED              0x372
#define TEXT_LINK_PREPARING                0x373
#define TEXT_LINK_TRANSMITTING             0x374
#define TEXT_LINK_TRADE_COMPLETED          0x375
#define TEXT_LINK_CONFIRM                  0x376
#define TEXT_DELETE_CONFIRM                0x377
#define TEXT_COPY_CONFIRM                  0x379
#define TEXT_NO_DATA                       0x37B
#define TEXT_SELECT_SAVED_GAME             0x37C
#define TEXT_NO_RED_SOUL                   0x37D /* how to use a red soul, shown when none is equipped */
#define TEXT_NO_BLUE_SOUL                  0x37E
#define TEXT_NO_YELLOW_SOUL                0x37F
#define TEXT_LOAD_QUICK_SAVE               0x381
#define TEXT_SELECT_DIFFICULTY             0x385
#define TEXT_SAVE_FAILED                   0x386
#define TEXT_NEW_GAME_PLUS                 0x38B /* with the save file number inserted */
#define TEXT_FILE_NUMBERS                  0x38C /* "1", "2", "3" */
#define TEXT_CANNOT_COPY_QUICK_SAVE        0x38F
#define TEXT_SOUND_TEST_BGM                0x390
#define TEXT_SOUND_TEST_VOICE              0x391
#define TEXT_SOUND_TEST_EXIT               0x392

/* 0x393-0x3AF: song titles of the sound test */
#define TEXT_SONG_CLOCK_TOWER              0x393
#define TEXT_SONG_CASTLE_CORRIDOR          0x394
#define TEXT_SONG_UNDERGROUND_RESERVOIR    0x395
#define TEXT_SONG_TOP_FLOOR                0x396
#define TEXT_SONG_DANCE_HALL               0x397
#define TEXT_SONG_INNER_QUARTERS           0x398
#define TEXT_SONG_STUDY                    0x399
#define TEXT_SONG_CHAPEL                   0x39A
#define TEXT_SONG_FLOATING_GARDEN          0x39B
#define TEXT_SONG_THE_ARENA                0x39C
#define TEXT_SONG_FORBIDDEN_AREA           0x39D
#define TEXT_SONG_CHAOTIC_REALM            0x39E
#define TEXT_SONG_HAMMERS_SHOP             0x39F
#define TEXT_SONG_NAME_ENTRY               0x3A0
#define TEXT_SONG_GAME_OVER                0x3A1
#define TEXT_SONG_CONFRONTATION            0x3A2
#define TEXT_SONG_FORMIDABLE_ENEMY         0x3A3
#define TEXT_SONG_LAST_BATTLE              0x3A4
#define TEXT_SONG_THRONE_FIGHTS            0x3A5
#define TEXT_SONG_BATTLE_WITH_CHAOS        0x3A6
#define TEXT_SONG_HEART_OF_FIRE            0x3A7
#define TEXT_SONG_PROLOGUE                 0x3A8
#define TEXT_SONG_PREMONITION              0x3A9
#define TEXT_SONG_PURIFICATION             0x3AA
#define TEXT_SONG_CREDITS                  0x3AB
#define TEXT_SONG_BLACK_SUN                0x3AC
#define TEXT_SONG_EPILOGUE                 0x3AD
#define TEXT_SONG_DRACULAS_FATE            0x3AE
#define TEXT_SONG_YOURE_NOT_ALONE          0x3AF

/* 0x3B0-0x3C3: more menus */
#define TEXT_JULIUS_MODE_HINT              0x3B0 /* enter "JULIUS" as the name */
#define TEXT_BESTIARY_ENEMY_DATA           0x3B1
#define TEXT_BESTIARY_SOUL_PERCENT         0x3B2
#define TEXT_SHOP_BUY                      0x3B4 /* the shop messages are in the order of the menu rows */
#define TEXT_SHOP_SELL                     0x3B5
#define TEXT_SHOP_LEAVE                    0x3B6
#define TEXT_AREA_NAMES                    0x3B7 /* in the order of AREA_* */

/*
 * Conversations with a random middle part: index into sConversationTextTable,
 * each list holds the opening, the closing and the texts to choose from.
 */
#define CONVERSATION_MINA_ABOUT_YOKO  0
#define CONVERSATION_MINA_WELL        1
#define CONVERSATION_MINA_TIRED       2
#define CONVERSATION_MINA_ILL         3
#define CONVERSATION_HINT             4 /* the text is given (MINA_HINT_*) */
#define CONVERSATION_YOKO_UNCONSCIOUS 5
#define CONVERSATION_HINT_AWAKENED    6 /* same hints, other closing */

/* Hints from Arikado that Mina passes on: index into the CONVERSATION_HINT texts. */
#define MINA_HINT_GLIDE           0
#define MINA_HINT_SWAP_HP_MP      1
#define MINA_HINT_WATER_WALL      2
#define MINA_HINT_INVISIBLE_ENEMY 3
#define MINA_HINT_TIME_STOP       4
#define MINA_HINT_JUMP_FROM_WATER 5
#define MINA_HINT_UNDERWATER      6
#define MINA_HINT_ALTAR_DEMON     7
#define MINA_HINT_ANCIENT_BOOKS   8
#define MINA_HINT_TWISTED_SPACE   9

#endif /* TEXT_IDS_CONSTANTS_H */
