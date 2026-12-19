/*
 * Pose lists of the Creaking Skull soul (rows of sSkillCreakingSkullAngles), from the ROM.
 */
#include "types.h"
#include "data/player_data.h"

const u16 *const sSkillCreakingSkullFrames[] = {
    sSkillCreakingSkullAngles[0],
    sSkillCreakingSkullAngles[1],
    NULL,
};

const u16 *const sSkillCreakingSkullBiteFrames[] = {
    sSkillCreakingSkullAngles[0],
    sSkillCreakingSkullAngles[2],
    sSkillCreakingSkullAngles[3],
    sSkillCreakingSkullAngles[4],
    sSkillCreakingSkullAngles[5],
    sSkillCreakingSkullAngles[6],
    sSkillCreakingSkullAngles[7],
    sSkillCreakingSkullAngles[0],
    NULL,
};
