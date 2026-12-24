#ifndef ENTITY_FUNC_H
#define ENTITY_FUNC_H

struct Entity;

/* Per-frame callback of an entity: Entity.updateFunc / drawFunc,
 * also the update function passed to the entity creation helpers. */
typedef void (*EntityFunc)(struct Entity *);

#endif // ENTITY_FUNC_H
