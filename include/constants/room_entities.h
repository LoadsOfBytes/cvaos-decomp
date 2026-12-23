#ifndef ROOM_ENTITIES_CONSTANTS_H
#define ROOM_ENTITIES_CONSTANTS_H

/* struct RoomEntityRecord.kind: which spawn path RoomEntity_Spawn takes. */
#define ROOM_ENTITY_KIND_ENEMY         1 /* entityId indexes sEnemyData */
#define ROOM_ENTITY_KIND_OBJECT        2 /* entityId indexes sObjectUpdateFuncs / sObjectCreateFuncs */
#define ROOM_ENTITY_KIND_PICKUP_SOURCE 3
/* Items placed in a room. spawnParam0 is the collectedPickupFlags bit, the
 * item is entityId = ITEM_CATEGORY_* (spawnParam1 = index in the category)
 * or ROOM_ITEM_SOUL_BASE + SOUL_TYPE_* (spawnParam1 = soul number). */
#define ROOM_ENTITY_KIND_ITEM            4 /* Soma only, until collected */
#define ROOM_ENTITY_KIND_HARD_MODE_ITEM  5 /* as ITEM, only in hard mode; no souls */
#define ROOM_ENTITY_KIND_COMPLETION_ITEM 6 /* as ITEM, only with all souls and none of the item owned */

/* struct RoomEntityRecord.flags. A record is normally spawned once the camera
 * comes near it. Only the low nibble is read; one record also has bit 4 set. */
#define ROOM_ENTITY_SPAWN_ON_ENTRY      0x1 /* spawned with the room, wherever the camera is */
#define ROOM_ENTITY_SPAWN_ON_ENTRY_MASK 0xF

/* entityId of a soul container: ROOM_ITEM_SOUL_BASE + SOUL_TYPE_*. */
#define ROOM_ITEM_SOUL_BASE 5

/* Last record of every room entity list. */
#define ROOM_ENTITY_LIST_END { .x = 0x7FFF, .y = 0x7FFF }

/* Object ids (struct RoomEntityRecord.entityId for ROOM_ENTITY_KIND_OBJECT):
 * index into sObjectCreateFuncs / sObjectUpdateFuncs, named after the
 * create function. */
#define OBJECT_ID_GATE                      0
#define OBJECT_ID_PUSH_BLOCK_GROUP          1
#define OBJECT_ID_BOSS_DOOR                 2
#define OBJECT_ID_LINK_PLAY_DOOR            3
#define OBJECT_ID_ONE_WAY_BOSS_DOOR         4
#define OBJECT_ID_PROXIMITY_DOOR            5
#define OBJECT_ID_BARRIER_DOOR              6
#define OBJECT_ID_ROOM_EFFECT               7
#define OBJECT_ID_BREAKABLE_BLOCK           8
#define OBJECT_ID_CRUMBLING_WALL            9
#define OBJECT_ID_BOSS_SPAWNER              10 /* BossFlagEnemySpawner */
#define OBJECT_ID_FLAG_SPAWNER              11 /* GameFlagEnemySpawner */
#define OBJECT_ID_TRIGGER_ZONE              12
#define OBJECT_ID_SWINGING_PLATFORM         13
#define OBJECT_ID_BREAKABLE_PROP            14
#define OBJECT_ID_CANDLE                    15
#define OBJECT_ID_BOSS_RUSH_RESULT          16
#define OBJECT_ID_BOSS_RUSH_TIMER_STARTER   17
#define OBJECT_ID_ROOM_DECORATION           18
#define OBJECT_ID_WRECKING_BALL             19
#define OBJECT_ID_ROLLER                    20
#define OBJECT_ID_CHAOTIC_REALM_PORTAL      21
#define OBJECT_ID_CHAOTIC_REALM_VORTEX      22
#define OBJECT_ID_ELEVATOR                  23
#define OBJECT_ID_BREAKABLE_COIN_CONTAINER  24
#define OBJECT_ID_SPINNING_BLADE            25
#define OBJECT_ID_EMPTY_1A                  26
#define OBJECT_ID_CONVEYOR_SWITCH           27
#define OBJECT_ID_SAVE_POINT                28
#define OBJECT_ID_SAVE_WARP_ROOM_WALL       29
#define OBJECT_ID_EMPTY_1E                  30
#define OBJECT_ID_WARP_ROOM                 31
#define OBJECT_ID_EVENT_SCENE_CONTROLLER    32
#define OBJECT_ID_CRUSHER                   33
#define OBJECT_ID_INPUT_CHALLENGE_PLATFORM  34
#define OBJECT_ID_ARENA_ANIMATED_PROP       35
#define OBJECT_ID_FLICKERING_FLAME          36
#define OBJECT_ID_LEGION_WALKING_CORPSE     37
#define OBJECT_ID_POP_UP_TRAP               38
#define OBJECT_ID_POP_UP_TRAP_LARGE         39
#define OBJECT_ID_POP_UP_TRAP_SMALL         40
#define OBJECT_ID_VERTICAL_PLATFORM         41
#define OBJECT_ID_HORIZONTAL_PLATFORM       42
#define OBJECT_ID_GARDEN_ANIMATED_PROP      43
#define OBJECT_ID_DRIFTING_CLOUDS           44
#define OBJECT_ID_REACTIVE_PROP             45
#define OBJECT_ID_PROXIMITY_BURST           46
#define OBJECT_ID_JULIUS_ARENA_PROP         47
#define OBJECT_ID_LEAF_SPAWNER              48
#define OBJECT_ID_JULIUS_ARENA_DEBRIS       49
#define OBJECT_ID_CRUMBLING_PLATFORM        50
#define OBJECT_ID_SPARK_EMITTER             51
#define OBJECT_ID_PENDULUM_PLATFORM         52
#define OBJECT_ID_FLOOR_SWITCH_GATE         53
#define OBJECT_ID_ROTATING_PLATFORM         54
#define OBJECT_ID_SWING_DOOR                55
#define OBJECT_ID_COUNT                     56

/*
 * Placement parameters (struct RoomEntityRecord.spawnParam0 / spawnParam1,
 * copied to the entity). Their meaning depends on the object or enemy; plain
 * quantities (pixels, frames, counts, table variants) stay numeric.
 */

/* Enemies. spawnParam1 of Zombie, Merman, Winged Skeleton and Une: hidden
 * spawner, spawnParam0 limits how many of its enemies live at once (Merman:
 * always three, spawnParam0 has to be MERMAN_SWIMS). Ghost has the spawn delay in frames
 * there instead, zero is a single ghost. */
#define ENEMY_PARAM_SPAWNER 1
/* spawnParam0 of the enemies below selects a variant. It is a quantity for Bone
 * Pillar and Fish Head (number of heads), Axe, Bomber and Disc Armor (walk
 * cycles before they turn around), Quezlcoatl (distance from the room edge
 * where it turns, zero is 15 px) and Ghost Dancer (palette). Skeleton Knight
 * does not read it. */
#define KYOMA_DEMON_LURKS       0
#define KYOMA_DEMON_MIRROR_ONLY 1 /* no demon, only the reflection of the player */
#define MERMAN_LEAPS_OUT 0 /* leaps out of the water and walks on land */
#define MERMAN_SWIMS     1 /* starts in the water; the children of a spawner */
#define MIMIC_IN_PICKUP_SOURCE 0 /* drops out of a fake pickup source that is hit */
#define MIMIC_ON_FLOOR         1 /* waits closed for the player to step on it */
#define NEEDLES_STILL   0
#define NEEDLES_BOBBING 1
#define NIGHTMARE_RIDERLESS  0 /* its back is solid, the player can stand on it */
#define NIGHTMARE_WITH_RIDER 1
#define PEEPING_EYE_FOREGROUND 0
#define PEEPING_EYE_BACKGROUND 1 /* drawn behind the room, cannot be hit and does not hurt */
#define PERSEPHONE_GREETS_AT_RANDOM 0 /* the voice plays every other time */
#define PERSEPHONE_ALWAYS_GREETS    1
#define SKULL_ARCHER_STANDS  0
#define SKULL_ARCHER_PATROLS 1
#define SLIME_ON_FLOOR   0 /* spawnParam1 is the palette */
#define SLIME_ON_CEILING 1
#define SUCCUBUS_DISGUISED 0
#define SUCCUBUS_AWAKE     1
#define WHITE_DRAGON_FACES_LEFT  0
#define WHITE_DRAGON_FACES_RIGHT 1
/* spawnParam0 of a boss: the boss encounter, gone once the boss is defeated.
 * Zero is an ordinary enemy of that kind or a fight of the boss rush. */
#define ENEMY_PARAM_BOSS 1
/* spawnParam0 and spawnParam1 of a Fleaman or Ripper dropped by Altair. */
#define ENEMY_PARAM_CARRIED 0xFF
/* Altair, spawnParam0: side of the room a spawned Altair flies in from. */
#define ALTAIR_FROM_LEFT  2
#define ALTAIR_FROM_RIGHT 3
/* Altair, spawnParam1: the enemy it carries. */
#define ALTAIR_CARRIES_FLEAMAN 1
#define ALTAIR_CARRIES_RIPPER  2
/* Medusa Head, spawnParam1 (bits). */
#define MEDUSA_HEAD_PETRIFIES 1 /* other palette, its touch petrifies */
#define MEDUSA_HEAD_SPAWNER   2 /* as ENEMY_PARAM_SPAWNER */
/* Chaos, spawnParam1. */
#define CHAOS_SECOND_FORM 1

/* Boss doors, spawnParam0; spawnParam1 is the boss (BOSS_EVENT_*). */
#define BOSS_DOOR_OPEN     0 /* opens for the player, locks behind them */
#define BOSS_DOOR_LOCKED   1 /* opens once the boss is defeated */
#define BOSS_DOOR_NO_EXIT  3 /* never opens again */

/* OBJECT_ID_ROOM_EFFECT, spawnParam0. */
#define ROOM_EFFECT_PARTICLES_AND_SPRITES 0 /* spawnParam1: particle count and sprite offset variant */
#define ROOM_EFFECT_PALETTE_CYCLE         1 /* spawnParam1: BG_PALETTE_CYCLE_* */
#define ROOM_EFFECT_PARTICLES             2 /* spawnParam1: particle count variant */
#define ROOM_EFFECT_GRAYSCALE             3 /* tinted grayscale background, conveyors stand still */
#define ROOM_EFFECT_MUSIC                 4 /* spawnParam1: song that replaces the area music */

/* OBJECT_ID_BREAKABLE_PROP, spawnParam1: index into sBreakablePropDrops. */
#define PROP_DROP_SMALL_MANA 0
#define PROP_DROP_LARGE_MANA 1
#define PROP_DROP_GOLD_1     2
#define PROP_DROP_GOLD_10    3
#define PROP_DROP_GOLD_50    4
#define PROP_DROP_GOLD_100   5
#define PROP_DROP_GOLD_500   6
#define PROP_DROP_GOLD_1000  7

/* OBJECT_ID_CANDLE, spawnParam0: ITEM_CATEGORY_* of the drop (spawnParam1 is
 * its index) and in the high byte the OBJ palette, 0 for the usual one. */
#define CANDLE_PALETTE(palette) ((palette) << 8)

/* OBJECT_ID_VERTICAL_PLATFORM and OBJECT_ID_HORIZONTAL_PLATFORM, spawnParam1:
 * look (sVerticalPlatformVariants, sHorizontalPlatformVariants); spawnParam0
 * is the room coordinate of the other end of the ride. */
#define PLATFORM_GARDEN      0
#define PLATFORM_GARDEN_2    1
#define PLATFORM_RESERVOIR   2
#define PLATFORM_CLOCK_TOWER 3

/* OBJECT_ID_CRUMBLING_PLATFORM, spawnParam1. */
#define CRUMBLING_PLATFORM_HALF 1 /* 16 instead of 32 px wide */

/* OBJECT_ID_PENDULUM_PLATFORM, spawnParam0; spawnParam1 is the acceleration. */
#define PENDULUM_STARTS_LEFT  0
#define PENDULUM_STARTS_RIGHT 1

/* OBJECT_ID_SPINNING_BLADE, spawnParam1; spawnParam0 is the time of the long
 * steps in frames. */
#define SPINNING_BLADE_MIRRORED 1

/* OBJECT_ID_FLOOR_SWITCH_GATE, spawnParam0; both parts share the flag. */
#define FLOOR_SWITCH_GATE_SWITCH 0
#define FLOOR_SWITCH_GATE_GATE   1

/* OBJECT_ID_LEGION_WALKING_CORPSE, spawnParam0: spawn points and end of the
 * walk, one set per room (sLegionWalkingCorpsePoints). */
#define LEGION_CORPSE_PATH_RESERVOIR_34 0
#define LEGION_CORPSE_PATH_RESERVOIR_16 1
#define LEGION_CORPSE_PATH_RESERVOIR_36 2
#define LEGION_CORPSE_PATH_RESERVOIR_35 3
/* spawnParam1; zero is a corpse that first stands up. */
#define LEGION_CORPSE_SPAWNER 1
#define LEGION_CORPSE_WALKING 2 /* walks from the start */

#endif // ROOM_ENTITIES_CONSTANTS_H
