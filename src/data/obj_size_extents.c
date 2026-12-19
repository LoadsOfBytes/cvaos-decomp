/*
 * OBJ size tables of the sprite engine, generated from the ROM.
 */
#include "types.h"
#include "data/engine_data.h"

/* Width and height (16.16) of each OBJ shape and size. */
const s32 sObjSizeExtents[3][4][2] = {
    {
        {
            0x40000, 0x40000,
        },
        {
            0x80000, 0x80000,
        },
        {
            0x100000, 0x100000,
        },
        {
            0x200000, 0x200000,
        },
    },
    {
        {
            0x80000, 0x40000,
        },
        {
            0x100000, 0x40000,
        },
        {
            0x100000, 0x80000,
        },
        {
            0x200000, 0x100000,
        },
    },
    {
        {
            0x40000, 0x80000,
        },
        {
            0x40000, 0x100000,
        },
        {
            0x80000, 0x100000,
        },
        {
            0x100000, 0x200000,
        },
    },
};

/* Four bytes after the table; nothing refers to them. */
const u8 sObjSizeExtentsUnusedBytes[] = {
    0, 4, 8, 0,
};
