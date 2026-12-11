#ifndef DATA_CASTLE_MAP_H
#define DATA_CASTLE_MAP_H

/* Castle map: room, save / warp flags and wall / door edges of each map cell (src/data/castle_map.c). */

#include "types.h"

extern const u16 sMapCellRoomInfo[]; /* castle map cells, see constants/castle_map.h */
extern const u8 sMapCellEdges[];
extern const s8 sBreakableWallMapEdges[][2]; /* indexed by FLAG_BROKEN_WALL_* */

#endif /* DATA_CASTLE_MAP_H */
