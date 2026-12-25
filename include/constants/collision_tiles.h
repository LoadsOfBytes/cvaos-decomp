#ifndef COLLISION_TILES_CONSTANTS_H
#define COLLISION_TILES_CONSTANTS_H

/*
 * Bit flags of a BG1 collision tile byte (returned by Collision_GetTile and
 * stored in gIwramData.collisionProbeFlags / entity->floorFlags).
 */
#define COLLISION_TILE_EMPTY            0x00
#define COLLISION_TILE_FLOOR            0x01 /* solid from above (floor / landing) */
#define COLLISION_TILE_SOLID            0x02 /* solid wall / ceiling */
#define COLLISION_TILE_SOLID_MASK       (COLLISION_TILE_FLOOR | COLLISION_TILE_SOLID)
#define COLLISION_TILE_SLOPE_FLIP       0x04 /* with SLOPE_MASK: slope mirrored horizontally */
#define COLLISION_TILE_SPECIAL_FLOOR    0x04 /* without SLOPE_MASK: special floor (bits 4-5 = FLOOR_KIND_*) */
#define COLLISION_TILE_WATER            0x08 /* water tile (bit 0 distinguishes upper/lower slope-water region) */
#define COLLISION_TILE_SLOPE_BASE_MASK  0x30 /* slope base height ((tile & 0x30) >> 3) */
#define COLLISION_TILE_FLOOR_KIND_MASK  0x30 /* special floor kind ((tile & 0x30) >> 4) */
#define COLLISION_TILE_SLOPE_MASK       0xC0 /* nonzero = slope tile (steepness 1..3 in bits 6-7) */
#define COLLISION_TILE_FULL_BLOCK       0xFF /* solid 16x16 block */

/*
 * Special floor kinds decoded from (tile & COLLISION_TILE_FLOOR_KIND_MASK) >> 4
 * into entity->ext.player.floorKind when COLLISION_TILE_SPECIAL_FLOOR is set
 * on a non-slope tile.
 */
#define FLOOR_KIND_SPIKE_KNOCKBACK      0    /* SpikeDamage(..., 1) -> HIT_REACTION_KNOCKBACK */
#define FLOOR_KIND_SPIKE_FLINCH         1    /* SpikeDamage(..., 0) -> HIT_REACTION_FLINCH */
#define FLOOR_KIND_CONVEYOR_RIGHT       2    /* +gEwramData->gameState.conveyorSpeed */
#define FLOOR_KIND_CONVEYOR_LEFT        3    /* -gEwramData->gameState.conveyorSpeed */
#define FLOOR_KIND_NONE                 0xFF

#endif /* COLLISION_TILES_CONSTANTS_H */
