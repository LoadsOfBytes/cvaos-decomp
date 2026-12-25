# Detailed status

Full progress numbers, known limitations and planned work. For an overview see the
[README](README.md).

## Progress

Measured on 2026-12-25 from the build output and source scans.

| Step | Progress |
|---|---|
| ROM rebuilds byte for byte | ✅ **done** |
| Game functions decompiled to C | ✅ **100 %** – only an 8-byte ARM/Thumb interworking stub has no C equivalent |
| All ROM code (`.text`) from C | **97.06 %** (891,340 / 918,324 B) – the rest is platform code normally kept in assembly (`crt0`, `m4a` mixer, BIOS stubs, header) and libgcc/libc |
| Game data tables in C | ✅ **All numeric tables are C.** **RPG tables (19 of 19)** – enemy stats and names (`sEnemyData`, `sEnemyNameTextIds`), consumables, weapons, armor and item name / description ids, red / blue / yellow soul tables, soul shots and key souls, gold and prop drops, attack multipliers and status effects are C initializers in `src/data/`, generated from the ROM, with `ENEMY_ID_*`, `ITEM_ID_*` and `SOUL_TYPE_*` constants. **367 smaller behaviour tables** (boss part layouts and the pose tables of the jointed bosses – part offsets and rest angles –, background palette cycles, trigger zones, `s16` walk profiles, inline animation scripts written with `ANIM_SCRIPT_INLINE` / `ANIM_STEP`, enemy and player animation offsets, function-pointer tables, breakable blocks and props, shop stock and shop lists with `ITEM_CATEGORY_*`, button config; 141 files, ~34.9 KB in total) are generated the same way; bytes that no code reads are kept as separate `*Unused*` arrays. **Room definitions** (368 rooms: BG layers, graphics and palette loads, transitions, entity lists with `ROOM_ENTITY_KIND_*`, `ENEMY_ID_*`, `OBJECT_ID_*` and the items placed in rooms as `ITEM_ID_*`, the per-area room lists with `AREA_*` names; ~92 KB, 14 files `src/data/room*.c`) are C as well; the tilemaps and graphics they point to stay extracted. The **castle map** (`src/data/castle_map.c`: room, save / warp flags and wall / door edges of each of the 64 x 47 cells, breakable walls with `FLAG_BROKEN_WALL_*`) uses `MAP_CELL(AREA_*, room)` and `MAP_EDGE_*`. Sound ids are still plain numbers, as in the code. Unused copies of hit boxes and of the `graph/dr_objhit.h` assert strings that the original compiler left between the tables are kept as `…Unused…` arrays. `asm/data/` now holds only graphics, palettes, tilemaps, sprite sheets, sound and text, as `.incbin` references into your baserom; they stay outside C and are not counted here |
| Functions with a name instead of an address | ✅ **100 %** (3,417 / 3,417 C functions) |
| Functions with a descriptive name | ✅ **100 %** (3,417 / 3,417 C functions; the last 4 particle spawners are named after their rendered animation: `Effect_SpawnEmberParticle`, `Effect_SpawnRingParticle` …). All 56 room-object types (doors, candles, breakable blocks, moving / crumbling / pendulum platforms, elevator, save point, wrecking ball, Legion's walking corpses, the Chaotic Realm portal, …; two types are empty), all 32 event scenes (named after their dialogue: `EventSceneMeetYoko`, `EventSceneGrahamBattleStart`, `EventSceneJuliusModeEnding` …) and the debug modes (`GameModeDebugEventMenuUpdate`; the debug menu labels them only `4531`, `2739`, `2229`, `1967`) have descriptive names |
| Local variables and parameters named | ✅ **100 %** (14,898 / 14,898) |
| Structure fields named | 🔄 **98.2 %** (3,165 / 3,223 declared; 99.99 % of accesses) – most of the rest are the offset-named slots of the raw work-area view; fields that the code only writes are named `unused_*`; fields that it reads but never writes (always 0, e.g. `gameState.mapVariant`, `konamiCodeEnableBits`) say so in a comment; the halves of 16.16 entity and camera positions are named `split.pixel` / `split.subpixel` (3,075 uses), those of velocities and accelerations keep the neutral `part16.integer` / `part16.fraction` because some entities store an angle or a counter there |
| Entity work area as typed structures | 🔄 372 per-type structures; 3 lines (a word read, an unreferenced helper and the view that runs past the work area) and 3 macros still use the raw offset view |
| Source files grouped into modules | ✅ **100 %** – the 1,701 ROM-address files (`code_XXXXXXXX.c`) are 162 complete modules (see *File layout*); no build-separated split files or `code_XXXXXXXX` names left |
| Declarations in headers | 🔄 each module's functions used by other files are declared in `include/<module>.h`; no implicit declarations; calls compiled without a prototype in the original use a declared `...Wide` alias (28 functions); functions whose code returns a halfword are declared with that result type (`Entity_GetTargetDistanceX` / `Y`, `Hit_CheckWithPlayer` …, 67 caller casts removed); 3 more aliases declare the real narrower type for the callers that used it (`Target_GetPixelXShort` / `YShort`, `Witch_SpawnOrbitParticlesSigned`); 10 functions keep caller-specific prototypes (13 local declarations); file-internal forward declarations in one block at the top of each file; ROM data declared in `include/data/` (18 tables still local; see *Known limitations*) |
| Code cleanup | 🔄 one formatting style in all source files and headers (braces on their own line, one statement per line, the same spacing everywhere); stray `{ }` scope blocks and one-use helper locals removed where the code stays identical (405 → 77 blocks), hand-written soul graphics loading replaced by shared helpers; entity callbacks typed (`EntityFunc`), file-local entity accessor macros (`#define SPEED(e) …`) replaced by the structure fields they alias (303 → 92; fields that were read through a cast now have that type; the rest name a reused generic field, such as `velX` holding an angle, or wrap a test or statement), duplicated local structures (hit boxes, OAM entry, matrix) moved to headers, comments reviewed (one doc comment per function, notes about the decompilation process removed, `TODO` 126 → 24 open questions about types), duplicated `static inline` helpers merged into shared headers, `goto` rewritten as structured `if`/`else`, `switch`, `while` or direct `return` where the compiler output stays identical (627 → 18); 99.2 % of the game functions use neither compiler tricks nor matching-only constructs such as `goto` (2 `goto` left in the game code, plus 16 in the `m4a` sound engine, the same as in other GBA decompilations; see *Known limitations*); constants kept in a local variable only to steer the compiler replaced by literals, small inline functions or the calculation they came from (349 → 151); shift-based sign tricks (`(x << 16) >> 16`, `(x << 16) < 0`) rewritten as casts where the output stays identical (51 → 0); about 110 work-area fields retyped to the signedness the code reads them with, removing about 470 casts, and byte or halfword views of shared fields replaced by named unions |
| Hard-coded addresses | ✅ none for ROM data and RAM variables – every table, graphics, palette, map and room used from C is referenced by a symbol (544 data labels added, including 280 split asset slices that eliminated all 301 raw `sym + 0x...` offsets from `src/data/`; ROM tables whose pointers were written as raw bytes are typed structures), all of them with descriptive or address-scoped names (no `sUnk_…` left; tables that only exist as unused data are named `…Unused…`); VRAM tilemap blocks and OBJ tiles are written as `BG_SCREEN_ADDR(n)` / `VRAM_OBJ` (integer forms `BG_SCREEN_ADDR_INT(n)`, `VRAM_ADDR + offset` where the code computes on integers) |
| Magic numbers as named constants | ✅ story and conversation flags (`FLAG_MET_GRAHAM` …), all runtime state bits (`STATE_BOSS_FIGHT` …) and defeated-boss bits (`BOSS_DEFEATED_DEATH` …), hit flags (`HIT_NO_DAMAGE` …), animation modes and flags (`ANIM_MODE_SCRIPT`, `ANIM_FLAG_LOOP` …), collision tile bits and special floor kinds (`COLLISION_TILE_SOLID`, `FLOOR_KIND_CONVEYOR_RIGHT` …), player action, action lock and soul state bits (`PLAYER_ACTION_AIRBORNE`, `ACTION_LOCK_WALK`, `SOUL_STATE_BAT_FORM` …), the 113 enemy numbers (`ENEMY_ID_IRON_GOLEM` …), items and equipment, soul numbers and abilities (`RED_SOUL_FLAME_DEMON`, `ABILITY_DOUBLE_JUMP` …), attack attributes (`ATTACK_ATTR_FIRE` …) and the player reaction to a hit (`HIT_REACTION_KNOCKBACK` …), languages, display register values, the scroll modes of room backgrounds (`BG_SCROLL_HALF_X` …), text ids (`TEXT_GAME_SAVED` …), button masks, hit boxes (`HITBOX(x, y, w, h)`), entity slot ranges (`ENTITY_SLOT_EFFECT_FIRST` …), music tracks and audio commands, the states of entities and the steps of menus, scenes and attacks (`MANTICORE_STATE_WALK`, `SUB_MODE_PAUSE_MENU`, `GOLEM_ATTACK_SMASH_START` …) and 19 sound effects whose role is the same at every call site (`SE_MENU_CURSOR`, `SE_DOOR` …); about 277 other sound effects keep their number (naming them needs listening) |
| Removing compiler tricks (`FAKEMATCH`) | 🔄 5 lines left in 4 of 168 C files (272 → 5; 1 added in `kyoma_demon.c`, since removed, to drop `-fno-cse-follow-jumps` and merge `kyoma_demon_attack.c`): most turned out to have a natural cause that plain C reproduces – division instead of a shift, dead stores, branch tails duplicated in the source and merged by the compiler, a hit box written as a struct initialiser instead of one packed number, two flags kept in one struct, a register written once per window, small inline helpers (also ones that return 1 or 0 to the caller, or one helper shared by two places of the same function), the type of a local variable, one variable reused in several blocks of a function, a value stored in both branches of an `if` instead of once after it, a field set again to the value it already has, early returns instead of one combined condition, a pointer local for the current list node, a second constant derived from an earlier variable (`top + 2`), a `do … while` loop after a test of the first element, a rounding macro whose result is a 16-bit value (see Known limitations for the rest) |

## Known limitations

- **`FAKEMATCH`** – 5 lines force the compiler's output (`register ... asm("rN")`
  pins and empty `asm("")`).
  The original code did not
  contain them; each is marked `/* FAKEMATCH: reason */`. Some earlier
  counts were too low by four: tricks inherited with the label `Fake` were not
  recognised. All four are now plain C. Many earlier ones turned
  out to have an ordinary cause in the source (a division instead of a shift, a
  store that the compiler removes, the same statement at the end of two branches,
  a small inline helper, the type of a local variable, one scratch variable
  reused in several blocks instead of separate block variables), so more of the rest can
  probably be rewritten the same way. What is left is (a) pins for a
  few registers that the allocator would otherwise choose differently, and
  (b) one empty `asm("")` that changes the order in which equal branch tails are
  merged.
- **Clean-function number** – the 99.2 % (3,742 / 3,773 game functions) uses the
  strict scan: it counts labelled tricks (`FAKEMATCH`), `goto`, documented
  compiler-matching casts/workarounds, and unlabelled
  shapes that are valid C but were probably not written that way (a placeholder
  local such as `zero = 0` or `m1 = -1`, a pointer to the entity's own field
  kept in a local variable, a `&gEwramData` / `struct EwramData **` pointer,
  pointer-as-int subtraction, raw byte-offset casts in macros,
  a field read through a cast, volatile typedef casts, bare `register`
  keywords, dead stores, and matching-only inline forwarders/wrappers), which
  appear in about 0.8 % of the functions (31 functions). Documenting 9 previously
  uncommented compiler-matching raw casts in boss files during the full manual
  audit on 2026-12-25 (`Arachne_UpdateAttack`, `Belmont_UpdateHitReaction`,
  `Devil_UpdatePart`, `GrahamSpiralProjectile_Update`, `GreatArmor_UpdateWalk`,
  `LegionShellPart_Update`, `EnemyStolasUpdate`, `EnemyStolasCreate`,
  `WhiteDragon_UpdateIdle`) made the scanner account for them transparently
  (22 → 31 flagged, no regression in generated code). Tightening the scan on
  2026-12-24 caught previously missed workarounds (`*(vs32 *)&` in
  `SavePoint_UpdateOrbitLight`, `register` in `WhiteDragon_UpdateAttack`, the
  raw byte flags cast in `KyomaDemon_UpdateLurk`, the `gEwramData` type-punning
  cast in `GateUpdate`, and `struct EwramData **` in `SavePointUpdate`, all
  five now rewritten as plain C; plus 24 functions using dead stores,
  matching-only inline wrappers, `&gEwramData`, or scalar field pointer locals).
  Of the 33 functions flagged then, 14 are now plain C as well (small inline
  helpers with a 16-bit result, `(i - 16) * 8` instead of a running offset, the
  order of operands); `EntityGetSlot_Inline` remains counted (pointer-as-int
  subtraction), and three more workarounds were added to the scan
  (`DebugLinkTestWalker_Update` dead store, `PART_ROTATION` in
  `Golem_UpdateAttack`, and `ORBIT_SPEED_Y` in `BaloreIntroPiece_Update`). Earlier versions reported a narrower scan
  without those unlabelled shapes; this version adopts the strict scan as the
  sole figure. Two shapes that turned out to be ordinary C are not counted:
  chained assignments (`a = b = 0`, 22 functions) compile differently from two
  separate assignments, so the original was written that way, and named constants
  kept in a local variable (`reach = 8`, `row = 0x12`, `limit = 508` …, 58
  functions) are held in a register across calls or loops in the original code,
  which a literal does not reproduce. Five debug functions with an
  unused local array (`unused[0x40]`) are not counted either: the original
  reserves that stack space and never touches it. After a review one by
  one, 14 more functions had such a shape accepted as ordinary C, which raised
  the figure by about 0.4 points without a code change: `Conversation_Setup` and
  the six `BgMap_Scroll*` functions write halfwords into the shared byte scratch
  buffer, which needs a cast, and seven event scenes return a player input mask
  that is always 0 in them; the original keeps that variable in a register for the
  whole function, and other scenes do change it. The scan may still overcount and is meant
  as a lower bound. The value fell from 97.5 % when the formatting was unified:
  16 functions had always contained a field read through a cast, but written as
  `(u8*)&` without a space, which the scan did not recognise.
  Some casts turned out to be plain C: the compiler merges tests of two adjacent
  byte fields (`animStep == 0xC && animTimer == 2`) into one halfword load, so the
  casts that read such pairs as one halfword were not needed.
  The figure covers the game code only. The library code (`m4a` sound engine,
  AgbPrint, multi-SIO, SRAM) follows the shared community decompilations used by
  other GBA projects (pokeemerald, Sonic Advance 2), keeps their `goto`, `volatile`
  and inline `asm`, and is not counted.
  Constants in local variables went from 349 to 151 (113 functions): the causes found
  include a sign flip written as `x = -x`, `% 2` instead of `& 1`, a loop counting up,
  the same statements in both branches, and arguments of small inline functions.
  In this version 11 more functions were rewritten: the order of operands
  (`W - 0xF00000 - x` instead of a `margin` local), one variable shared by two
  blocks instead of two, and text-drawing inline helpers that take the text pointer
  and the position as arguments. Most of the rest is ordinary code (`palette`,
  `row`, `reach` …); about 17 functions still use a placeholder local.
  Other shapes removed the same way: raw stack padding arrays are unused
  `struct HitResult` locals (the type neighbouring functions use), byte reads of
  the flag bytes are the bit fields (`flipX`, `bestiaryPreview` …), pointers to a
  field are arguments of small inline helpers (`ScreenToRoomX(&e->posX…)`), a
  tested value reused as 0 is a plain `0` after `if (…) return;`, and a pointer to
  the global work area (`struct EwramData **`) is an unused `ew = gEwramData` local.
- **Placeholder names** – earlier versions of the README reported "functions
  named 100 % (3,842 / 3,842)". That count included assembly labels of the sound
  engine and libgcc (`_080D86D6`, `Loop1` …) and treated every name without a
  `sub_` prefix as named. The current numbers cover only the 3,417 functions
  compiled from C and count a name as descriptive only when it says what the
  function or its object is. The last 4 (particle spawners once named by the
  number of the animation they play) were named after rendering those
  animations of the shared effect graphics (ember, ring, blood spatter). Room objects are identified from the rooms that place
  them (read from the room tables of the ROM) together with their documented
  behaviour, event scenes from the dialogue text they open and the room that
  places them; such names are inferred, not confirmed by the developers. Unidentified names are
  kept as numbers, because a wrong name is worse than a number.
- **State names** – the values of `state`, `subState` and the other step fields are
  named by enums (about 3,000 assignments and comparisons of `state` / `subState`
  and all `case` labels of the step switches). The names are inferred from what the
  code of each step does, not from watching the game, so some may be imprecise.
  43 non-zero comparisons and assignments of `state` / `subState` are still numbers:
  the field holds a counter, a "done once" flag, a variant passed to a new entity or
  an index there. Switches over `animStep` keep the frame numbers (26 `case`
  labels). The reset to 0 after a state change (533) is left as a number on purpose.
- **Matching-driven style** – some functions use `goto`, odd temporaries or casts to
  reproduce the original instruction order. Where the original code read the same
  bytes both signed and unsigned, two structures describe them (e.g. `MenuListWork` /
  `MenuListUWork`); four file-local views remain (`CameraXView`, `WreckingBallArmView`,
  `SingleSpriteOamView`, `SoulTypeIcons`).
- **Entity work area** – the per-entity area `0x4F4` … `0x50F` is a
  `union EntityWork` with one structure per entity type
  (`include/structs/entity_work.h`). The split is reconstructed from usage; a few
  views that a nested union cannot express remain as accessor macros. 3 lines
  still go through the raw offset view: an unreferenced generic helper, a word
  read the byte field would change, and the wrecking-ball chain whose block
  extends past the work area.
- **File layout** – sources live in `src/enemy/`, `src/object/`, `src/soul/`,
  `src/player/`, `src/engine/`, `src/menu/`, `src/mode/`, `src/event/` and
  `src/debug/`, each file a consecutive ROM range in its original order. File
  names describe the content (`doors`, `breakables`, `area_props`,
  `scenes_story`, `debug_event_menu` …); no file is named after an address or a
  table index any more. A file holding several unrelated objects or scenes is
  named after the main ones and lists the rest in its header comment – splitting
  it would change the order of code in the ROM. Functions at the edge of a file
  that belong to the enemy or object of the neighbouring file (entry points, a
  contact callback, the first states) were moved into that file, which keeps the
  order in the ROM, so the code of each enemy is in one file (Student Witch and
  Witch, which share a projectile, are one file; Gremlin's two entry points
  forward to Gargoyle but stay at the end of `sky_fish`, far from it in the ROM).
  Every game C file is built with the same options: `-O2` without agbcc's
  `-f2003-patch` and with no per-file `-fno-*` overrides (`box_collision.c` and
  `kyoma_demon_attack.c` were merged back into `enemy_common.c` and
  `kyoma_demon.c`, and `merman.c` no longer needs `-fno-gcse`). `-f2003-patch` is a later fix in
  the compiler's `combine` pass; no file of the game needs it and 17 files do not
  match with it, so the game was evidently built without it. The 4 ARM units
  (`*_arm.c`, IWRAM code built with the ARM compiler) are separate by design.
- **Declarations** – a function used by other files is declared in the header of
  its module (`include/<module>.h`, e.g. `src/engine/entity_common.c` →
  `include/entity_common.h`). Some original files evidently called a function
  without a prototype (implicit `int`): they use the full return register and pass
  unconverted arguments. The header keeps the definition's real types and, next
  to them, declares a second name for the same symbol with `int`-wide types, e.g.
  `extern s32 Entity_LoadGraphicsWide(...) asm("Entity_LoadGraphics");` – no code,
  only another C prototype; those files call the `...Wide` name. 28 functions have
  such an alias. Where the wide callers are the majority (e.g. `Target_IsInRect`),
  the definition itself takes `s32` and narrows on entry (`u16 left = left_;`),
  which the callee did anyway; a caller compiled with a narrower type then carries
  an explicit cast (e.g. `Entity_ShowDamage(entity, (s16)damage, 0)`). 10
  functions are still declared locally by some callers (13 declarations), mostly
  with argument types that no header describes; a comment explains such a
  declaration where the reason is known. Callers
  that use their own view of a shared structure pass it with an explicit pointer
  cast. ROM data used from C is declared in `include/data/` by topic, together
  with the structures that describe the tables: `player_data.h`, `enemy_data.h`,
  `object_data.h`, `scene_data.h`, `menu_data.h`, `engine_data.h`,
  `castle_map.h`, `rooms.h`, and `graphics.h` for the extracted graphics,
  palettes, tilemaps and sprite sheets; 18 tables are still declared locally – 12 because
  different files read them through different types (e.g. `u8[]` vs. a
  structure), 6 because their element type is defined differently in different
  C files.

## Planned work

- Game data: all numeric tables are C (done). Graphics, palettes, tilemaps and
  sound could later move to `.png` / `.bin` files extracted from your baserom.
- Finish the entity structures and name the remaining fields.
- Reduce `FAKEMATCH` further.
- Declarations: the remaining 10 caller-specific prototypes (13 local
  declarations).
- Readability: replace the remaining `goto` and register pins. Magic numbers
  are named for story/conversation flags (`constants/game_flags.h`), runtime
  state and defeated-boss bits (`constants/game_state_flags.h`), hit flags
  (`constants/hit_flags.h`), player action / action lock / soul state bits and enemy
  numbers (`constants/player_action_flags.h`, `action_lock_flags.h`,
  `soul_state_flags.h`, `enemy_ids.h`), items and equipment (`item_ids.h`,
  `equipment.h`), souls and abilities (`soul_ids.h`), attack attributes
  (`attack_attributes.h`), the player reaction to a hit (`hit_reactions.h`),
  who controls the player (`input_priority.h`), languages (`languages.h`),
  display registers
  (`gba/display.h`, `room_display.h`), background scroll modes
  (`bg_scroll_modes.h`), text ids (`text_ids.h`), placement
  parameters of room objects (`room_entities.h`, `event_scenes.h`, `bg_palette_cycles.h`), entity slot ranges (`constants/entity_slots.h`),
  music tracks, audio commands and 19 sound effects whose role is clear from
  every call site (`constants/songs.h`), the states and steps of the entities,
  menus and scenes (local `enum`s, `constants/game_sub_modes.h`), animation,
  status effect, forced input, enemy and per-entity flag bits (`constants/anim_flags.h`,
  `status_effects.h`, `input_overrides.h`, `enemy_flags.h`, `enum`s after the work
  structures in `structs/entity_work.h`), 16-bit angles (`ANGLE_90`, `Cos`)
  and 16.16 fixed-point speeds (`Q16(1.5)`, `fixed_point.h`). Still
  numeric: the other ~277 sound effects (they need listening to name) and
  states without a dispatcher function.
