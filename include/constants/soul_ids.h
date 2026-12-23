#ifndef SOUL_IDS_CONSTANTS_H
#define SOUL_IDS_CONSTANTS_H

/*
 * Soul numbers, 1-based per kind (SOUL_TYPE_*): the values of
 * playerStatus.equipped*Soul, the indices of sSomaRedSoulInfo, sBlueSoulInfo
 * and sYellowSoulInfo, and the numbers stored in the enemy and room data. The
 * soul inventory counts from zero (number - 1). Names are the ones the game
 * prints.
 */
#define SOUL_NONE 0

/* SOUL_TYPE_RED */
#define RED_SOUL_WINGED_SKELETON 1
#define RED_SOUL_BAT             2
#define RED_SOUL_SKELETON        3
#define RED_SOUL_MERMAN          4
#define RED_SOUL_AXE_ARMOR       5
#define RED_SOUL_SKULL_ARCHER    6
#define RED_SOUL_KILLER_FISH     7
#define RED_SOUL_BLUE_CROW       8
#define RED_SOUL_ZOMBIE_SOLDIER  9
#define RED_SOUL_GHOST           10
#define RED_SOUL_SIREN           11
#define RED_SOUL_TINY_DEVIL      12
#define RED_SOUL_DURGA           13
#define RED_SOUL_ROCK_ARMOR      14
#define RED_SOUL_STUDENT_WITCH   15
#define RED_SOUL_ARACHNE         16
#define RED_SOUL_FLEAMAN         17
#define RED_SOUL_EVIL_BUTCHER    18
#define RED_SOUL_WAITER_SKELETON 19
#define RED_SOUL_ALTAIR          20
#define RED_SOUL_MUDMAN          21
#define RED_SOUL_COCKATRICE      22
#define RED_SOUL_WEREWOLF        23
#define RED_SOUL_HARPY           24
#define RED_SOUL_UNE             25
#define RED_SOUL_NEEDLES         26
#define RED_SOUL_MAN_EATER       27
#define RED_SOUL_UKOBACK         28
#define RED_SOUL_FISH_HEAD       29
#define RED_SOUL_DISC_ARMOR      30
#define RED_SOUL_NIGHTMARE       31
#define RED_SOUL_SLIME           32
#define RED_SOUL_DRYAD           33
#define RED_SOUL_RIPPER          34
#define RED_SOUL_WEREJAGUAR      35
#define RED_SOUL_WERETIGER       36
#define RED_SOUL_BIPHRON         37
#define RED_SOUL_MANDRAGORA      38
#define RED_SOUL_BEAM_SKELETON   39
#define RED_SOUL_SKULL_MILLIONE  40
#define RED_SOUL_GIANT_SKELETON  41
#define RED_SOUL_GLADIATOR       42
#define RED_SOUL_DEMON_LORD      43
#define RED_SOUL_FLAME_DEMON     44
#define RED_SOUL_LIGHTNING_DOLL  45
#define RED_SOUL_VALKYRIE        46
#define RED_SOUL_BOMBER_ARMOR    47
#define RED_SOUL_RED_MINOTAUR    48
#define RED_SOUL_LEGION          49
#define RED_SOUL_BALORE          50
#define RED_SOUL_KILLER_DOLL     51
#define RED_SOUL_NEMESIS         52
#define RED_SOUL_KILLER_MANTLE   53
#define RED_SOUL_KYOMA_DEMON     54
#define RED_SOUL_CHRONOMAGE      55

/* SOUL_TYPE_BLUE */
#define BLUE_SOUL_FLYING_ARMOR   1
#define BLUE_SOUL_GIANT_BAT      2
#define BLUE_SOUL_BLACK_PANTHER  3
#define BLUE_SOUL_BUER           4
#define BLUE_SOUL_WITCH          5
#define BLUE_SOUL_GIANT_GHOST    6
#define BLUE_SOUL_FINAL_GUARD    7
#define BLUE_SOUL_GREAT_ARMOR    8
#define BLUE_SOUL_CATOBLEPAS     9
#define BLUE_SOUL_BONE_PILLAR    10
#define BLUE_SOUL_CAGNAZZO       11
#define BLUE_SOUL_BIG_GOLEM      12
#define BLUE_SOUL_SHADOW_KNIGHT  13
#define BLUE_SOUL_CREAKING_SKULL 14
#define BLUE_SOUL_MEDUSA_HEAD    15
#define BLUE_SOUL_PERSEPHONE     16
#define BLUE_SOUL_ALURA_UNE      17
#define BLUE_SOUL_DEVIL          18
#define BLUE_SOUL_MANTICORE      19
#define BLUE_SOUL_CURLY          20
#define BLUE_SOUL_SKY_FISH       21
#define BLUE_SOUL_IMP            22
#define BLUE_SOUL_ALASTOR        23
#define BLUE_SOUL_DEATH          24

/* SOUL_TYPE_YELLOW */
#define YELLOW_SOUL_UNDINE          1
#define YELLOW_SOUL_SKULA           2
#define YELLOW_SOUL_ZOMBIE_OFFICER  3
#define YELLOW_SOUL_IRON_GOLEM      4
#define YELLOW_SOUL_DEAD_WARRIOR    5
#define YELLOW_SOUL_PEEPING_EYE     6
#define YELLOW_SOUL_SUCCUBUS        7
#define YELLOW_SOUL_FLESH_GOLEM     8
#define YELLOW_SOUL_TSUCHINOKO      9
#define YELLOW_SOUL_GIANT_WORM      10
#define YELLOW_SOUL_WOODEN_GOLEM    11
#define YELLOW_SOUL_ZOMBIE          12
#define YELLOW_SOUL_LUBICANT        13
#define YELLOW_SOUL_HEADHUNTER      14
#define YELLOW_SOUL_BASILISK        15
#define YELLOW_SOUL_ERINYS          16
#define YELLOW_SOUL_MIMIC           17
#define YELLOW_SOUL_ARC_DEMON       18
#define YELLOW_SOUL_POISON_WORM     19
#define YELLOW_SOUL_ECTOPLASM       20
#define YELLOW_SOUL_GARGOYLE        21
#define YELLOW_SOUL_SKELETON_KNIGHT 22
#define YELLOW_SOUL_MINOTAUR        23
#define YELLOW_SOUL_GOLEM           24
#define YELLOW_SOUL_TRITON          25
#define YELLOW_SOUL_WHITE_DRAGON    26
#define YELLOW_SOUL_QUEZLCOATL      27
#define YELLOW_SOUL_GORGON          28
#define YELLOW_SOUL_DEAD_CRUSADER   29
#define YELLOW_SOUL_RED_CROW        30
#define YELLOW_SOUL_LILITH          31
#define YELLOW_SOUL_BAEL            32
#define YELLOW_SOUL_STOLAS          33
#define YELLOW_SOUL_GHOST_DANCER    34
#define YELLOW_SOUL_GREMLIN         35

/* SOUL_TYPE_ABILITY */
#define ABILITY_SOUL_GRAVE_KEEPER    1
#define ABILITY_SOUL_SKELETON_BLAZE  2
#define ABILITY_SOUL_MALPHAS         3
#define ABILITY_SOUL_KICKER_SKELETON 4
#define ABILITY_SOUL_HIPPOGRYPH      5
#define ABILITY_SOUL_GALAMOTH        6

/* The same abilities counted from zero, as Player_HasAbility and
 * Player_SetAbility take them. */
#define ABILITY_BACKDASH           (ABILITY_SOUL_GRAVE_KEEPER - 1) /* backdash */
#define ABILITY_SLIDE              (ABILITY_SOUL_SKELETON_BLAZE - 1) /* slide */
#define ABILITY_DOUBLE_JUMP        (ABILITY_SOUL_MALPHAS - 1) /* second jump in the air */
#define ABILITY_DIVE_KICK          (ABILITY_SOUL_KICKER_SKELETON - 1) /* kick straight down from a jump */
#define ABILITY_HIGH_JUMP          (ABILITY_SOUL_HIPPOGRYPH - 1) /* super jump */
#define ABILITY_TIME_STOP_IMMUNITY (ABILITY_SOUL_GALAMOTH - 1) /* moves while the time is stopped */

#endif /* SOUL_IDS_CONSTANTS_H */
