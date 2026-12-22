#ifndef CONSTANTS_ENTITY_STATES_H
#define CONSTANTS_ENTITY_STATES_H

/* Entity state shared by simple objects: set up once, then run. */
enum {
    OBJ_STATE_INIT = 0,
    OBJ_STATE_ACTIVE = 1,
};

/* Steps shared by sub-states that set something up once, run and possibly finish. */
enum {
    STEP_START = 0,
    STEP_RUN = 1,
    STEP_END = 2,
};

/* Entity state shared by simple soul skills: set up, run, release. */
enum {
    SKILL_STATE_INIT = 0,
    SKILL_STATE_ACTIVE = 1,
    SKILL_STATE_END = 2,
};

/* Entity state shared by the event scenes; a negative (s8) state closes the text window (Interaction_End). */
enum {
    EVENT_SCENE_START = 0,
    EVENT_SCENE_TALK = 1,
    EVENT_SCENE_END = 0x80,
};

/* entity->subState of EventSceneSomaAwakens_Update; Graham_UpdateDefeatScene waits for them */
enum {
    SOMA_AWAKENS_WAIT_LANDING = 0,
    SOMA_AWAKENS_WALK_PLAYER = 2,
    SOMA_AWAKENS_WAIT_TALK = 3,
    SOMA_AWAKENS_FLASH = 4,
    SOMA_AWAKENS_POWER_SLOW = 5,
    SOMA_AWAKENS_POWER_FAST = 6,
    SOMA_AWAKENS_POWER_END = 7,
    SOMA_AWAKENS_PRESS_BUTTON = 8,
    SOMA_AWAKENS_WALK_IN = 9,
    SOMA_AWAKENS_END_ANIM = 11,
};

#endif // CONSTANTS_ENTITY_STATES_H
