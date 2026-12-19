/*
 * Copy of sObjSizeExtents for the ARM sprite routines, generated from the ROM.
 */
#include "types.h"
#include "data/engine_data.h"

const s32 sObjSizeExtentsArm[3][4][2] = {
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

/* Eight bytes after the table; nothing refers to them. */
const u16 sObjSizeExtentsArmUnusedWords[] = {
    0x30, 0x40, 0x1041, 0,
};
