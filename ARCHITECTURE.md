# How the game code works

A guided tour for people who open this repository for the first time. It explains
what single functions cannot show: what runs when, how the parts fit together and
which conventions the code follows. It names files and functions, not line numbers.

You should know C. Knowing the Game Boy Advance helps, but is not required.

> Everything here was read from the code. As with the names (see the README), an
> explanation can still be wrong even though the ROM matches. Corrections are welcome.

**Contents:**
[1 Where to start](#1-where-to-start) ·
[2 One frame](#2-one-frame) ·
[3 Game modes](#3-game-modes) ·
[4 Entities](#4-entities) ·
[5 Reading an enemy: Zombie](#5-reading-an-enemy-zombie) ·
[6 Rooms and the camera](#6-rooms-and-the-camera) ·
[7 Player, souls and hits](#7-player-souls-and-hits) ·
[8 Graphics and sound](#8-graphics-and-sound) ·
[9 Units and glossary](#9-units-and-glossary) ·
[10 Why some code looks odd](#10-why-some-code-looks-odd)

## 1. Where to start

| I want to see … | Open |
|---|---|
| the main loop | `src/main.c`, `AgbMain` |
| what happens while playing | `src/mode/in_game.c`, `GameModeInGameUpdate` |
| how objects are created, updated and deleted | `src/engine/core.c` |
| an enemy | `src/enemy/<name>.c`; its stats are in `src/data/enemy_data.c` |
| a room object (door, platform, candle …) | `src/object/`; the list is `sObjectCreateFuncs` in `src/engine/room_entities.c` |
| Soma or Julius | `src/player/player_soma.c`, `src/player/player_julius.c`; shared code in `player_core.c` and `include/player_physics.h` |
| a soul | `src/soul/`; the tables are `src/data/soul_info_red.c`, `soul_info_blue.c`, `soul_info_yellow.c` |
| what is placed in a room | `src/data/rooms_<area>.c` |
| collision between an attack and a body | `src/engine/hitbox.c` |
| collision with walls and floors | `src/engine/bg_and_collision.c` |
| menus and the text window | `src/menu/` |
| story scenes | `src/event/` |
| all variables of the running game | `include/structs/ewram.h`, `struct EwramData` |
| names of numbers | `include/constants/` |

Almost all state lives in one big structure, reached through `gEwramData`. A few
time-critical or hardware-related variables are in `gIwramData` and
`gDisplayRegisters`. Constant tables come from `src/data/`.

## 2. One frame

`AgbMain` repeats this loop, once per frame:

```text
AgbMain
 ├─ Obj_ResetBuffers          forget the sprites of the last frame
 ├─ UpdateInput               read the buttons
 ├─ GameModeUpdate            run the current game mode; all game logic is in here
 ├─ Obj_BuildOamFast          sort the sprites into the output buffer
 ├─ Palette_Update            colour animations and fades
 ├─ Link_WaitForFrame         sleep until the next vertical blank (or the link cable partner)
 └─ copy to the hardware      display registers, queued DMA, tilemaps, palettes, sprites
```

Game logic therefore never writes a sprite to the screen directly. It fills buffers,
and the buffers are copied while the screen is not being drawn.

`VblankInterrupt` runs separately on every vertical blank. It handles sound, the link
cable and the start of per-line (H-blank) effects.

Holding A + B + Start + Select restarts the game: `SoftResetCheck` ends the loop.

## 3. Game modes

`gEwramData->gameMode` selects one function in `GameModeUpdate`: logo, title screen,
main menu, in-game, game over, credits and so on (`enum GameMode` in
`include/constants/main.h`). The function returns the next mode, or
`GAME_MODE_SAME_MODE` to stay. Developer menus and test rooms that were left in the
ROM are in `src/debug/`.

While playing, `GameModeInGameUpdate` has a second level, `gameState.subMode`
(`include/constants/game_sub_modes.h`). The important ones:

| Sub-mode | What runs |
|---|---|
| `SUB_MODE_START` | fade out, build the scene, fade in |
| `SUB_MODE_PLAY` | normal play |
| `SUB_MODE_ROOM_TRANSITION` | the player walked out of the room |
| `SUB_MODE_PAUSE_MENU`, `SUB_MODE_MAP_SCREEN`, `SUB_MODE_SHOP` | the screen replaces play until it returns nonzero |
| `SUB_MODE_DEATH` | the player died |

One frame of `SUB_MODE_PLAY`:

```text
Entity_UpdateAll              player, enemies, projectiles, effects: update, then draw
InGame_UpdateTimerAndHud      unless paused
ScreenShake_Update
Room_IsPlayerInside?
 ├─ no   RoomTransition_Begin
 └─ yes  RoomEntity_SpawnOnScroll    create the objects the camera is getting close to
         Select opens the map, Start opens the pause menu
```

## 4. Entities

Nearly everything that moves or is drawn as a sprite is an **entity**: the player,
enemies, projectiles, doors, candles, pickups, dust, HUD icons, menu cursors. All use
the same `struct Entity`, stored in the array `gEwramData->entityData`. An index into
this array is called a **slot**.

### Slots

The slot decides what an entity may be and the order of updates
(`include/constants/entity_slots.h`):

| Slots | Used for |
|---|---|
| `0x00` | the player |
| `0x01` | link-cable partner |
| `0x02`–`0x10` | weapons and souls attached to the player |
| `0x11`–`0x1A` | icons, HUD, boss rush timer |
| `0x1B`–`0x48` | room enemies and objects, and their attacks |
| `0x49`–`0xCF` | particles, debris and other effects |
| `0xD0`–`0xDF` | reserved: updated by `Entity_UpdateReserved`, so they keep running while paused |

Lower slots are updated first, so enemies see where the player is *in this frame*.

### Life of an entity

```text
EntityCreateInRange(first, last, updateFunc)
    takes the first free slot in the range, clears it, returns NULL if all are used
        │
        ▼
every frame, in Entity_UpdateAll
    updateFunc(entity)        think, move, animate, check hits     (skipped while paused)
    drawFunc(entity)          submit the sprite                    (also while paused)
        │
        ▼
entity->deleteRequested = 1   the slot is freed right after its update
EntityDelete(entity)          the slot is freed immediately
```

A slot is free when its `updateFunc` is `NULL`. Creating an entity can fail, so the
code checks for `NULL`. A few large enemies also allocate a table of their body parts
with `Heap_Alloc`; it is a small heap of its own, not the C library's.

### Fields worth knowing first

| Field | Meaning |
|---|---|
| `posX`, `posY` | position **on the screen**, not in the room (see [section 6](#6-rooms-and-the-camera)) |
| `velX`, `velY`, `accelX`, `accelY` | speed and acceleration per frame |
| `flipX` | mirrored horizontally. Careful: enemies face **right** when it is set, the player faces **left** |
| `state` | what the entity is doing: walking, attacking, dying |
| `subState` | the step within that state |
| `stage`, `timer` | further steps and a frame counter, free for each type to use |
| `ext` | fields that only this type of entity has |
| `hit` | attack box and body box data (see [section 7](#7-player-souls-and-hits)) |
| `spawnParam0`, `spawnParam1` | parameters from the room data, for example a variant or a count |

`ext` is a union. Each type has its own structure in `include/structs/entity_work.h`,
such as `ext.zombie` or `ext.golem`. Read only the member that belongs to the entity
you have; the others are the same bytes with a different meaning. `ext.raw` is the
unnamed view of those bytes.

### States

Most update functions are a `switch` over `state`, and each state function is a
`switch` over `subState`. The values are `enum`s near the top of the same file.
`entity->subState++` means "go to the next step in the `enum`", so the order of the
entries matters.

## 5. Reading an enemy: Zombie

`src/enemy/zombie.c` is short and shows almost everything that larger enemies do.

**1. The table entry.** `sEnemyData` in `src/data/enemy_data.c` holds, for every
`ENEMY_ID_*`, its two functions, HP, experience, drops, soul and weaknesses:

```c
[ENEMY_ID_ZOMBIE] = {
    .createFunc = EnemyZombieCreate,
    .updateFunc = EnemyZombieUpdate,
```

**2. The placement.** A room lists it with a position and parameters. This record in
`src/data/rooms_corridor.c` is a *spawner*, an invisible zombie that keeps creating
others, at most `spawnParam0` at a time:

```c
{ .x = 128, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE,
  .flags = ROOM_ENTITY_SPAWN_ON_ENTRY, .spawnParam0 = 2, .spawnParam1 = ENEMY_PARAM_SPAWNER },
```

**3. `EnemyZombieCreate` runs once.** It

- becomes a spawner and returns, if `spawnParam1` is set;
- loads the graphics, or deletes the entity if there is no room for them;
- starts animation 0 and fills in the stats from the table;
- enables hits and registers two callbacks: `Zombie_DamagePlayerOnContact` (I hit
  someone) and `Zombie_OnHit` (someone hit me);
- puts the zombie on the ground and turns it towards its target.

**4. `EnemyZombieUpdate` runs every frame.** In this order it

- starts the removal when the zombie is too far off the screen;
- if the enemy is stunned, only checks hits and stops here;
- runs the function of the current `state`;
- advances the animation and, when the picture changed, the hit boxes;
- checks hits with `Enemy_CheckHitPlayer`.

**5. The state machine.**

```text
ZOMBIE_STATE_SPAWNER                      1 chance in 32 per frame to create a zombie

ZOMBIE_STATE_EMERGING_WALKING_SINKING
    ZOMBIE_WALK_EMERGE   rise from the ground until the animation ends
    ZOMBIE_WALK_WALK     walk until a wall, a slope or the end of ext.zombie.timer
    ZOMBIE_WALK_STOP     stand still for 60 frames
    ZOMBIE_WALK_SINK     sink back into the ground
        │
        ▼
ZOMBIE_STATE_FRAGMENT_DEATH               blink out, then deleteRequested
```

**6. Death.** `Zombie_OnHit` computes the damage, shows the number and subtracts it
from `hp`. At zero it calls `Enemy_DropRewards` (experience, items, soul), throws two
body pieces, which are entities of their own, and switches to the death state.

The fourth state, `ZOMBIE_STATE_STATIONARY_ANIMATION`, is only for the bestiary
preview. Many enemies have one.

Other enemies follow the same pattern. Large enemies and bosses such as `golem.c`,
`big_golem.c`, `great_armor.c` or `devil.c` add a **skeleton of joints**: a table of
body parts, each turning around another part, moved towards the pose in
`ext.joint.pose`.

## 6. Rooms and the camera

A room is a `struct RoomDefinition` in `src/data/rooms_<area>.c`: up to three
background layers, graphics and palettes to load, the list of entities and the exits.
Room size is counted in **cells** of 256 × 256 pixels; a room one cell wide is as wide
as the screen (240).

**Two coordinate systems.** `entity->posX` is relative to the left edge of the
*screen*. The scroll position of background 1 (`gEwramData->bgInfo[1]`) is the camera:

```text
room position = entity->posX + gEwramData->bgInfo[1].xPos
```

When the camera moves, `Entity_ScrollWithBg` shifts every entity that has
`scrollWithBg` set by the same distance the other way. Entities without it, such as
HUD icons, stay fixed on the screen. Collision functions such as `Collision_GetTile`
expect *room* coordinates, which is why the sum above appears so often.

**The camera** follows the player at the end of the player's own update, through
`Camera_ScrollWithPriority`. Bosses and story scenes call the same function with a
higher priority to take control.

**Entities appear gradually.** The entity list is sorted along the longer side of the
room. `RoomEntity_SpawnOnScroll` creates each record as the camera gets close;
records with `ROOM_ENTITY_SPAWN_ON_ENTRY` are created with the room. `kind` says what
the record is (enemy, object, item …) and `entityId` which one. Each record is created
once per visit.

**Changing rooms.** When `Room_IsPlayerInside` fails, the screen goes black and
`RoomTransition_Update` works in steps: delete the old entities, find the exit for the
player's cell, call `Room_Load`, scroll the camera into place, resume.

**Tiles.** `Collision_GetTile` returns one byte per 8 × 8 tile. The bits (solid,
platform, slope and its direction) are described above that function.

**Progress** such as opened walls and seen scenes is kept as `FLAG_*` bits, set with
`GameFlag_Set` and read with `GameFlag_GetMask`.

## 7. Player, souls and hits

`Soma_Update` and `Julius_Update` are the update functions of slot 0. Both process the
last hit, collide with the room, run the current `PLAYER_STATE_*`, choose an animation
and move the camera. Lasting data (HP, equipment, inventory) is in
`gEwramData->playerStatus`; data of the moment (locks, targets, active souls) is in
`gEwramData->playerState`.

**Souls** come in four kinds (`include/constants/soul_types.h`):

| Kind | In the game | In the code |
|---|---|---|
| red | cast with Up + attack | creates an entity; one `updateFunc` per soul in `sSomaRedSoulInfo` |
| blue | held or toggled, costs MP over time | `sBlueSoulInfo` |
| yellow | passive | `sYellowSoulInfo` |
| ability | always active | `Player_HasAbility` |

**Hits.** An entity that takes part in fighting has an *attack box* and a *body box*,
usually updated by the animation.

```text
Hit_Enable(entity, type, onHit, onHurt)          only the attack box hurts
Hit_EnableContact(entity, type, onHit, onHurt)   touching the body hurts too
```

When an attack box overlaps a body box, the attacker's `onHit` and the victim's
`onHurt` are called. The victim remembers the attack `type` for some frames
(`hitBy`, `hitTimer`), so one swing does not hit on every frame. `HIT_NO_ATTACK` and
`HIT_NO_DAMAGE` switch off one direction.

The enemy side does the checking (`Hit_CheckWithPlayer`), against the player, the
weapon and the active souls. Damage *to an enemy* goes through `Hit_ResolveDamage`,
damage *to the player* through `Player_ApplyContactDamage`.

## 8. Graphics and sound

**Sprites.** Three things are combined when an entity gets its picture:

```text
ObjGfx_LoadResource / ObjGfx_Find    the tiles, loaded once and shared by users
Sprite_Attach                        gives the entity tiles, a sprite sheet and a palette
Anim_StartIndexed(entity, n, mode, flags)    starts script n of that sheet
                                     (ANIM_MODE_*, ANIM_FLAG_*: constants/anim_flags.h)
```

`Anim_Update` then advances the script and sets `animFrame`. `animDone` is set at the
end of the script. `Sprite_DrawEntity` is the usual `drawFunc`. `spriteLayer`
(0 to 31) decides what is in front: smaller numbers are closer to the viewer.

**Backgrounds.** BG1 to BG3 belong to the room, BG1 being the one the player walks on.
BG0 holds the HUD and text and is not part of the room data. How the other layers move
with the camera is given by `BG_SCROLL_*` (`include/constants/bg_scroll_modes.h`). Text
and newly scrolled-in rows and columns go through a queue (`BgCmdBuffer_*`), copied
during the next vertical blank.

**Palettes.** Code changes the `base` colours; fades and effects are applied to a
separate `output` copy every frame. That is why a fade never destroys the original
colours. `BgPalette_StartColorFade` and `ObjPalette_StartColorFade` fade everything
towards one colour.

**Text** is stored in the ROM, outside C, and used through `TEXT_*` numbers. The text
window (`src/menu/text_window.c`) also interprets commands inside the text.

**Sound.** `PlaySong` plays music and sound effects and also accepts commands such as
`AUDIO_STOP`. Known numbers are in `include/constants/songs.h`; most effects are still
plain numbers because naming them needs listening. The driver itself is Nintendo's
`m4a` library.

**Saving.** `src/engine/save_data.c` copies the progress to and from the cartridge's
save memory; `src/engine/sram.c` handles the header and slot locks.

## 9. Units and glossary

| Notation | Meaning |
|---|---|
| `Q16(1.5)`, `0x18000` | 16.16 fixed point: the upper 16 bits are whole pixels, so `0x10000` is one pixel |
| `posX.whole` | the full fixed-point value |
| `posX.split.pixel` | only the whole pixels |
| `ANGLE_90`, `0x4000` | angles: a full turn is `0x10000` |
| `timer = 60` | frames; the console shows about 60 per second |
| screen | 240 × 160 pixels; y grows downwards, so a negative `velY` moves up |
| `/* 0x0052C */` in structures | offset from the start of `struct EwramData`; for entities it is the address in slot 0 |

| Word | Meaning |
|---|---|
| entity | one element of `entityData` |
| slot | its index; there are also separate sprite slots and save slots |
| spawner | an invisible entity that creates others |
| part, segment | a body part that is an entity or a joint of its own and follows an owner |
| owner, parent | the entity that created this one |
| pose | target angles of all joints of a boss |
| profile | table of movement distances, one per animation step |
| sheet | frames and animation scripts of one sprite |
| BG, OBJ, OAM | GBA terms: background layer, sprite, list of hardware sprites |

## 10. Why some code looks odd

The source must compile to exactly the original bytes with a compiler from the 1990s.
A rewrite that looks cleaner often changes the ROM. Typical traces:

| You see | Reason |
|---|---|
| `(s8)--entity->timer > 0` | the original treats the unsigned field as signed here |
| `static inline` helpers used once or twice | the compiler only repeats the original code when it is written that way |
| the same statements in both branches of an `if` | the compiler merges them; written once, the result differs |
| `ELEMENT_AT(array, i)` instead of `&array[i]` | the original adds the operands in the other order |
| a declaration with `asm("Name")` at the end | the same function under a second prototype, because callers pass different types |
| `POSE(…)`, `STOMP(…)`, `ATTACH_PART(…)` in boss files | local shorthand macros, defined just above the function; many use `entity` and other locals of that function |
| `/* FAKEMATCH: … */` | a real compiler trick that the original surely did not have; only a few are left |

Some files (`*_arm.c`) are compiled to ARM instead of Thumb code. They run from fast
memory and mostly have a slower twin with the same purpose in a normal file.

**Before changing anything:** run `make -j && make check`. If the check fails, the code
is no longer identical to the original. See [CONTRIBUTING.md](CONTRIBUTING.md).
