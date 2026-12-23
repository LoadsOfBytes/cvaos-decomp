#ifndef INPUT_PRIORITY_CONSTANTS_H
#define INPUT_PRIORITY_CONSTANTS_H

/*
 * inputData.playerInputPriority: who controls the player in this frame. The
 * smaller nonzero number wins; UpdateInput clears it again every frame.
 */
#define INPUT_PRIORITY_NONE 0 /* the real buttons */
#define INPUT_PRIORITY_HIGH 1 /* doors, elevators, shops, event scenes, some enemies */
#define INPUT_PRIORITY_LOW  2 /* most boss intros, the defeat of Chaos */

#endif /* INPUT_PRIORITY_CONSTANTS_H */
