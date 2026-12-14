/*
 * Buer: create, head, active / charge / death states, charge effect, movement and the head helpers.
 */
#include "core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "sound.h"
#include <string.h>
#include "player_core.h"
#include "bael.h"
#include "buer.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "entity_inline.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "obj_palette.h"
#include "bg_and_collision.h"

void BuerHead_Update(struct EwramData_EntityData *entity);
void Buer_AllocateAffine(struct EwramData_EntityData *entity);
s32 Buer_CheckCleanup(struct EwramData_EntityData *entity);
s32 Buer_OffsetBySign(s32 value, s32 offset);
void Buer_RestoreXAtProbe(struct EwramData_EntityData *entity, s32 savedX);
void Buer_SpawnChargeEffect(s32 x_, s32 y_, s32 kind_, u32 flip);
void Buer_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void Buer_UpdateEntry(struct EwramData_EntityData *entity);
void Buer_CreateHead(struct EwramData_EntityData *);
void Buer_UpdateCharge(struct EwramData_EntityData *entity);

/* States of Buer (entity->state), named after the update function the dispatcher calls. */
enum {
    BUER_STATE_ENTRY = 1,
    BUER_STATE_ACTIVE = 2,
    BUER_STATE_DEATH = 3,
    BUER_STATE_PREVIEW = 4,
};

/* entity->subState of Buer_UpdateActive */
enum {
    BUER_ACTIVE_PATROL = 0,
    BUER_ACTIVE_CHARGE = 1,
    BUER_ACTIVE_TURN = 2,
};

/* Buer: load graphics, create its linked parts and set initial collision
 * and movement state. */
void EnemyBuerCreate(struct EwramData_EntityData *entity)
{
    u8 *palette = sBaelBuerPalette;
    u8 *sprites = sBaelBuerSpriteSheet;
    u8 *graphics = sBaelBuerGfx;
    if (!Entity_LoadGraphics(entity, graphics, palette, 0, sprites))
    {
        EntityDelete(entity);
        return;
    }
    entity->spriteLayer = 20;
    Enemy_ResetFromTemplate(entity);
    entity->animFrame = 0;
    entity->scrollWithBg = 1;
    entity->ext.wheel.speed = 0x8000;
    entity->accelY.whole = Q16(0.25);
    if (entity->spawnParam0 == 0) Entity_SetStateAndStage(entity, 0, 1);
    else Entity_SetStateAndStage(entity, 0, 2);
    Buer_CreateHead(entity);
    Buer_AllocateAffine(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        Entity_SetStateAndStage(entity, 0, 4);
    }
    else
    {
        Hit_Enable(entity, 8, Buer_DamagePlayerOnContact, Buer_OnHit);
        HitBox_SetAttackRaw(entity, HITBOX(-20, -20, 40, 40));
        HitBox_SetBodyRaw(entity, HITBOX(-20, -20, 40, 40));
        Entity_SnapToGround(entity);
        entity->posY.part16.integer -= 24;
    }
}

/**
 * @brief Create the linked frame-1 head sharing graphics and palette; store
 * mutual slot indices and face it according to movement speed.
 */
void Buer_CreateHead(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = Entity_CreateObject(BuerHead_Update);

    if (child != NULL)
    {
        ENTITY_PARENT_INDEX(child) = ENTITY_INDEX(entity);
        ENTITY_PARENT_INDEX(entity) = ENTITY_INDEX(child);
        child->spriteLayer = entity->spriteLayer - 1;
        child->basePalette = entity->basePalette;
        child->flipX = entity->flipX;
        Sprite_Attach(child, sBaelBuerSpriteSheet, Sprite_GetTileSlot(entity), child->basePalette);
        child->animFrame = 1;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
        child->posX.whole = entity->posX.whole;
        child->posY.whole = entity->posY.whole;
        if (entity->ext.wheel.speed >= 0)
            child->flipX = 1;
        else
            child->flipX = 0;
    }
}

/* Bael/Alastor part behaviour 0x080CBAEC. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * @brief Move, choose a charge from target proximity and linked-head facing, or
 * periodically reverse facing and reconsider movement.
 */
void Buer_UpdateActive(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *other = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 timer;

    if (Buer_CheckCleanup(entity))
        return;
    switch (entity->subState)
    {
        case BUER_ACTIVE_PATROL:
            Buer_MoveAndRotate(entity, 0);
            if (Target_IsNearEntity(entity, 0xC0, 0x30)
                && ((!other->flipX && (s8)Entity_GetTargetDirection(entity) == -1)
                    || (other->flipX && (s8)Entity_GetTargetDirection(entity) == 1)))
            {
                entity->subState = BUER_ACTIVE_CHARGE;
                entity->stage = 0;
            }
            timer = entity->timer + 1;
            entity->timer = timer;
            if ((u8)timer == 0xFF)
            {
                entity->timer = 0;
                if (!(RandomNumberGenerator() % 2))
                    entity->subState = BUER_ACTIVE_TURN;
                entity->stage = 0;
            }
            break;
        case BUER_ACTIVE_CHARGE:
            Buer_UpdateCharge(entity);
            break;
        case BUER_ACTIVE_TURN:
            switch (entity->stage)
            {
                case 0:
                    entity->timer = RandomNumberGenerator() % 32 + 32;
                    entity->stage++;
                case 1:
                    other->flipX = 1 - other->flipX;
                    entity->stage++;
                case 2:
                    if (Target_IsNearEntity(entity, 0x60, 0x30))
                    {
                        entity->subState = BUER_ACTIVE_CHARGE;
                        entity->stage = 0;
                    }
                    timer = entity->timer - 1;
                    entity->timer = timer;
                    if ((u8)timer == 0xFF)
                    {
                        if (!(RandomNumberGenerator() % 2))
                        {
                            entity->subState = BUER_ACTIVE_PATROL;
                            entity->stage = 0;
                            entity->timer = 0;
                            // speed is read as signed here
                            if (other->flipX)
                                entity->ext.wheel.speed = ABS(entity->ext.wheel.speed);
                            else
                                entity->ext.wheel.speed = -ABS(entity->ext.wheel.speed);
                        }
                        else
                            entity->stage = 0;
                    }
                    break;
            }
            break;
    }
}

/**
 * @brief Accelerate toward the sampled side, rotate and emit paired effects;
 * then run a 32-tick collision-adjusted movement phase.
 */
void Buer_UpdateCharge(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 work = entity->stage;
    switch (work)
    {
        case 0:
            if (Entity_GetTargetDistanceX(entity) > 0)
                entity->ext.wheel.direction = work;
            else
                entity->ext.wheel.direction = 1;
            entity->timer = 80;
            entity->stage++;
        case 1:
        {
            u32 timer;
            work = entity->posX.whole;
            Entity_Walk(entity,entity->ext.wheel.speed,sBuerWalkProfile,6);
            Buer_RestoreXAtProbe(entity,work);
            if (entity->ext.wheel.direction)
            {
                entity->ext.wheel.speed += 0xCCC;
                if (entity->ext.wheel.speed > 0x20000)
                {
                    entity->ext.wheel.speed = 0x20000;
                    entity->timer = 0;
                }
                if (entity->ext.wheel.speed > 0)
                    part->flipX = 1;
                if (entity->timer > 50)
                    entity->ext.wheel.angle += 0x400;
                else
                    entity->ext.wheel.angle += 0x800;
            }
            else
            {
                entity->ext.wheel.speed -= 0xCCC;
                if (entity->ext.wheel.speed < -0x20000)
                {
                    entity->ext.wheel.speed = -0x20000;
                    entity->timer = 0;
                }
                if (entity->ext.wheel.speed < 0)
                    part->flipX = 0;
                if (entity->timer > 50)
                    entity->ext.wheel.angle -= 0x400;
                else
                    entity->ext.wheel.angle -= 0x800;
            }
            ObjAffine_Set(entity->ext.wheel.angle,0x10000,0x10000,0,0,entity->affineIndex);
            timer = entity->timer;
            if ((u8)(timer % 3) == 0 && timer > 50)
            {
                s16 *x;
                s32 initialX;
                if ((u8)(timer % 9) == 0)
                    PlaySong(0x84);
                x = (s16 *)&entity->posX.part16.integer;
                initialX = *x;
                Buer_SpawnChargeEffect(initialX,(s16)(entity->posY.part16.integer+24),0,entity->ext.wheel.direction==0);
                Buer_SpawnChargeEffect(*x,(s16)(entity->posY.part16.integer+24),1,entity->ext.wheel.direction==0);
            }
            if (--entity->timer == 0xFF)
            {
                s32 direction = entity->ext.wheel.direction;
                if (direction != 0)
                    direction = 1;
                entity->ext.wheel.direction = direction;
                entity->stage++;
                entity->timer = 32;
            }
            break;
        }
        case 2:
        {
            s32 collision;
            work = entity->posX.whole;
            collision = Entity_Walk(entity,entity->ext.wheel.speed,sBuerWalkProfile,6);
            Buer_RestoreXAtProbe(entity,work);
            if (collision & 0x40)
                entity->ext.wheel.speed = Buer_OffsetBySign(entity->ext.wheel.speed,-0x333);
            else if (collision & 0x20)
                entity->ext.wheel.speed = Buer_OffsetBySign(entity->ext.wheel.speed,0x333);
            entity->ext.wheel.angle += entity->ext.wheel.speed / 64;
            ObjAffine_Set(entity->ext.wheel.angle,0x10000,0x10000,0,(work = 0),entity->affineIndex);
            if (--entity->timer == 0xFF)
                entity->stage = work;
            break;
        }
    }
}

/**
 * @brief Shake the linked head, slow rotation, emit effects, delete the head,
 * then free the affine slot after the final fragment burst.
 */
void Buer_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 oldX = entity->posX.whole;
    s32 oldY = entity->posY.whole;
    switch (entity->subState)
    {
        case 0:
            entity->hit.flags |= HIT_NO_ATTACK;
            PlaySong(SE_ENEMY_DEATH);
            part->drawSkip = 1;
            part->palette = part->basePalette;
            part->state++;
            entity->timer = 0x60;
            entity->palette = entity->basePalette;
            entity->subState++;
            if (entity->ext.wheel.speed >= 0)
                entity->ext.wheel.speed = 0x20000;
            else
                entity->ext.wheel.speed = -0x20000;
        case 1:
            if ((u8)((u32)entity->timer % 7) == 0)
                Effect_SpawnRandom(part->posX.whole,part->posY.whole,0x100000,0x100000,part->spriteLayer-1);
            if ((u8)((u32)entity->timer % 3) == 0)
            {
                part->ext.wheelDeath.shake[0] = 1;
                part->ext.wheelDeath.shake[1] = 1;
                part->posX.part16.integer += 1;
                part->posY.part16.integer += part->ext.wheelDeath.shake[1];
            }
            else
            {
                part->posX.part16.integer -= part->ext.wheelDeath.shake[0];
                part->posY.part16.integer -= part->ext.wheelDeath.shake[1];
                if (part->ext.wheelDeath.shake[0] != 0)
                    part->ext.wheelDeath.shake[0] = 0;
                if (part->ext.wheelDeath.shake[1] != 0)
                    part->ext.wheelDeath.shake[1] = 0;
            }
            if (entity->ext.wheel.speed >= 0)
            {
                entity->ext.wheel.speed -= 0x380;
                if (entity->ext.wheel.speed <= 0x3FFF)
                    entity->ext.wheel.speed = 0x4000;
            }
            else
            {
                entity->ext.wheel.speed += 0x380;
                if (entity->ext.wheel.speed > -0x4000)
                    entity->ext.wheel.speed = -0x4000;
            }
            entity->ext.wheel.angle += entity->ext.wheel.speed / 64;
            ObjAffine_Set(entity->ext.wheel.angle,0x10000,0x10000,0,0,entity->affineIndex);
            Entity_Walk(entity,0,sBuerWalkProfile,2);
            part->posX.whole += entity->posX.whole-oldX;
            part->posY.whole += entity->posY.whole-oldY;
            if (--entity->timer == 0xFF)
            {
                part->deleteRequested = 1;
                entity->timer = 0x80;
                entity->subState++;
                entity->drawSkip = 1;
            }
            break;
        case 2:
            if (((u32)entity->timer % 2) == 0)
            {
                u32 timer;
                Effect_SpawnRandom(oldX,oldY,0x200000,0x200000,entity->spriteLayer-1);
                timer = entity->timer;
                if ((u8)(timer % 20) == 0 && timer > 28)
                    PlaySong(SE_ENEMY_DEATH);
            }
            Buer_MoveAndRotate(entity,1);
            if (--entity->timer == 0xFF)
                entity->subState++;
            break;
        case 3:
        {
            s16 positions[8][2];
            s32 i;
            memcpy(positions,sBuerPositions,sizeof(positions));
            for (i=0; i<8; i++)
                Effect_SpawnAt(entity->posX.whole + (positions[i][0]<<16),entity->posY.whole + (positions[i][1]<<16) + 0x40000,entity->spriteLayer-1);
            PlaySong(SE_ENEMY_DEATH);
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            break;
        }
    }
}

/**
 * @brief Use cached Buer graphics and palette 6, run the selected animation
 * with acceleration, then request deletion when animation finishes.
 */
void BuerChargeEffect_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
        case 0:
        {
            s32 gfx = ObjGfx_Find(sBaelBuerGfx);

            if (gfx < 0)
            {
                EntityDelete(entity);
                return;
            }
            entity->basePalette = 6;
            Sprite_Attach(entity, sBaelBuerSpriteSheet, gfx, 6);
            entity->drawFunc = Sprite_DrawEntity;
            Anim_StartIndexed(entity, entity->ext.wheel.effectAnim, 0, 0);
            entity->spriteLayer = 0x11;
            entity->scrollWithBg = 1;
            entity->state++;
        }
        case 1:
            EntityAccelerateAndMove(entity, 0x80000);
            break;
    }
    if (Anim_Update(entity) == 3)
        entity->deleteRequested = 1;
}

/**
 * @brief Walk with the selected collision mode, adjust speed from contact
 * flags, rotate and update the linked head facing.
 */
void Buer_MoveAndRotate(struct EwramData_EntityData *entity,s32 mode)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 oldX = entity->posX.whole;
    s32 options = 2;
    s32 collision;
    s32 sample;
    if (mode == 0)
        options = 6;
    collision = Entity_Walk(entity,entity->ext.wheel.speed,sBuerWalkProfile,options);
    sample = 24;
    if (entity->ext.wheel.speed < 0)
        sample = -24;
    if (Entity_IsOffsetOutsideRoom(entity,sample,0))
        entity->posX.whole = oldX;
    if (collision & 0x40)
    {
        if (entity->ext.wheel.speed > 0)
            entity->ext.wheel.speed -= 0x333;
        else
            entity->ext.wheel.speed += 0x333;
    }
    else if (collision & 0x20)
    {
        if (entity->ext.wheel.speed > 0)
            entity->ext.wheel.speed += 0x333;
        else
            entity->ext.wheel.speed -= 0x333;
    }
    else
    {
        if (entity->ext.wheel.speed >= 0)
        {
            entity->ext.wheel.speed -= 0x40;
            if (entity->ext.wheel.speed <= 0x3FFF)
                entity->ext.wheel.speed = 0x4000;
        }
        else
        {
            entity->ext.wheel.speed += 0x40;
            if (entity->ext.wheel.speed > -0x4000)
                entity->ext.wheel.speed = -0x4000;
        }
    }
    entity->ext.wheel.angle += entity->ext.wheel.speed / 64;
    if ((collision & 3) || (mode == 0 && !(collision & 8)))
        entity->ext.wheel.speed = -entity->ext.wheel.speed / 2;
    ObjAffine_Set(entity->ext.wheel.angle,0x10000,0x10000,0,0,entity->affineIndex);
    if (entity->ext.wheel.speed >= 0)
        part->flipX = 1;
    else
        part->flipX = 0;
}

void EnemyBuerUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state == BUER_STATE_PREVIEW)
    {
        Buer_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state == BUER_STATE_DEATH)
    {
        Buer_UpdateDeath(entity);
        return;
    }
    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        Hit_CheckWithPlayer(&result,entity);
        return;
    }
    switch (entity->state)
    {
        case BUER_STATE_ENTRY: Buer_UpdateEntry(entity); break;
        case BUER_STATE_ACTIVE: Buer_UpdateActive(entity); break;
        case BUER_STATE_DEATH: Buer_UpdateDeath(entity); break;
    }
    if (entity->state != BUER_STATE_DEATH)
        Hit_CheckWithPlayer(&result,entity);
}

/**
 * @brief While state is 0, copy the linked body position. Death advances the
 * state so the head can shake independently.
 */
void BuerHead_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *body = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    if (entity->state == 0)
    {
        entity->posX.whole = body->posX.whole;
        entity->posY.whole = body->posY.whole;
    }
}

/**
 * @brief Allocate and initialize an affine slot; delete the entity on
 * allocation failure.
 */
void Buer_AllocateAffine(struct EwramData_EntityData *entity)
{
    u16 affineIndex = ObjAffine_Alloc(1);

    if ((s16)affineIndex < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->affineIndex = affineIndex;
    entity->affine = 1;
    ObjAffine_Set(0x10000, 0x10000, 0x10000, 0, 0, entity->affineIndex);
}

/**
 * @brief Check cleanup, move with mode 1 and enter active BUER_STATE_ACTIVE when the
 * downward probe at offset 92 succeeds.
 */
void Buer_UpdateEntry(struct EwramData_EntityData *entity)
{
    s32 cleanedUp = Buer_CheckCleanup(entity);

    if (cleanedUp == 0)
    {
        Buer_MoveAndRotate(entity, 1);
        if (Entity_IsOffsetOutsideRoom(entity, 0, 0x5C))
        {
            entity->state = BUER_STATE_ACTIVE;
            entity->stage = cleanedUp;
            entity->subState = cleanedUp;
        }
    }
}

/**
 * @brief Move upward 32 pixels once and rotate frame 0 by 0x100 per tick.
 * Bestiary preview (BUER_STATE_PREVIEW).
 */
void Buer_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            entity->posY.part16.integer -= 0x20;
            entity->animFrame = 0;
            entity->subState++;
        case 1:
            entity->ext.wheel.angle += 0x100;
            ObjAffine_Set(entity->ext.wheel.angle, 0x10000, 0x10000, 0, 0, entity->affineIndex);
            break;
    }
}

/**
 * @brief CC4E4 | Player_ApplyContactDamage with (attack, 1, 0, 1) at the entity
 * position.
 */
void Buer_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 1;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Apply damage; on death drop rewards and enter BUER_STATE_DEATH. A hit in
 * BUER_STATE_ACTIVE / BUER_ACTIVE_PATROL advances to BUER_ACTIVE_CHARGE.
 */
void Buer_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->state = BUER_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
    if (entity->state != BUER_STATE_ENTRY)
    {
        if (entity->state == BUER_STATE_ACTIVE && entity->subState == BUER_ACTIVE_PATROL)
        {
            entity->subState = BUER_ACTIVE_CHARGE;
            entity->stage = 0;
        }
    }
}

/**
 * @brief Add the supplied step when the value is positive; subtract it when the
 * value is zero or negative.
 */
s32 Buer_OffsetBySign(s32 value, s32 offset)
{
    if (value > 0)
        value += offset;
    else
        value -= offset;
    return value;
}

/**
 * @brief When Entity_IsOutsideRoomMap succeeds, free the affine slot and delete
 * the body and linked head; return 1, otherwise 0.
 */
s32 Buer_CheckCleanup(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *head = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 deleted = 0;

    if (Entity_IsOutsideRoomMap(entity))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        EntityDelete(head);
        entity->state = BUER_STATE_DEATH;
        entity->stage = deleted;
        entity->subState = deleted;
        deleted = 1;
    }
    return deleted;
}

/**
 * @brief Probe 24 pixels along the signed movement direction; on success
 * restore the supplied fixed-point X coordinate.
 */
void Buer_RestoreXAtProbe(struct EwramData_EntityData *entity, s32 savedX)
{
    s32 probeX = 0x18;

    if (entity->ext.wheel.speed < 0)
        probeX = -probeX;
    if (Entity_IsOffsetOutsideRoom(entity, probeX, 0))
        entity->posX.whole = savedX;
}

/**
 * @brief Create a charge effect at pixel coordinates with the supplied
 * animation index and inverted facing flag.
 */
void Buer_SpawnChargeEffect(s32 x_, s32 y_, s32 kind_, u32 flip)
{
    u16 x = x_;
    u16 y = y_;
    u8 kind = kind_;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BuerChargeEffect_Update);

    if (child != NULL)
    {
        child->ext.wheel.effectAnim = kind;
        child->posX.part16.integer = x;
        child->posY.part16.integer = y;
        child->flipX = flip ^ 1;
    }
}
