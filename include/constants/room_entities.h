#ifndef ROOM_ENTITIES_CONSTANTS_H
#define ROOM_ENTITIES_CONSTANTS_H

/* struct RoomEntityRecord.kind: which spawn path RoomEntity_Spawn takes. */
#define ROOM_ENTITY_KIND_ENEMY         1 /* entityId indexes sEnemyData */
#define ROOM_ENTITY_KIND_OBJECT        2 /* entityId indexes sObjectUpdateFuncs / sObjectCreateFuncs */
#define ROOM_ENTITY_KIND_PICKUP_SOURCE 3

/* Object ids (sObjectUpdateFuncs index) used by name. */
#define OBJECT_ID_EVENT_SCENE_CONTROLLER 32

#endif // ROOM_ENTITIES_CONSTANTS_H
