/*
 * Generated from the ROM: sPlayerUpdateFuncs
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "structs/entity_func.h"

void Soma_Update(struct Entity *entity);
void Julius_Update(struct Entity *entity);

const EntityFunc sPlayerUpdateFuncs[] = {
    Soma_Update, Julius_Update,
};
