/*
 * Room objects 0x19-0x1B: spinning blade, conveyor switch and an empty object.
 */
#include "spinning_blade.h"
#include "core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "bg_and_collision.h"
#include "gameplay.h"
#include "save_point_entity.h"
#include "bg_effects.h"
#include "structs/entity_render_flags.h"
#include "map_flags.h"
#include "save_data.h"
#include "enemy_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "save_point.h"
#include "text12.h"
#include "data/graphics.h"
#include "data/object_data.h"
#include "elevator_portal.h"
#include "gba/memory.h"
#include "entity_hit.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/attack_attributes.h"
#include "math_inline.h"

/* Object 19: move along a timed path of steps (sSpinningBladeSteps), then despawn. */

/* States of ConveyorSwitch (entity->state). */
enum {
    CONVEYOR_SWITCH_STATE_WAIT = 0,
    CONVEYOR_SWITCH_STATE_PRESSED = 1,
};

/**
 * @brief Player contact callback of object 0x19: contact damage of 2/3 of the
 * strength-based value used by CrusherCreate, at the entity position.
 */
void SpinningBlade_OnPlayerContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;
    s32 power;

    contactDamage.attributes = ATTACK_ATTR_SLASH;
    contactDamage.unused = 0;
    power = (gEwramData->playerState.equipmentDefenseBonus >> 1) + (gEwramData->playerState.equipmentDefenseBonus >> 2);
    power += gEwramData->playerStatus.maxHP >> 4;
    power = (u16)power;
    contactDamage.attack = power * 2 / 3;
    contactDamage.reaction = HIT_REACTION_KNOCKBACK;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

static inline void SpinningBladeNextStep(struct EwramData_EntityData *entity, s32 step)
{
    const struct SpinningBladeStep *next;

    entity->state = step;
    next = &sSpinningBladeSteps[step];
    entity->velX.whole = next->velX;
    entity->velY.whole = next->velY;
    if (entity->spawnParam1 != 0)
        entity->velX.whole = -entity->velX.whole;
    if (next->time != 0)
        entity->ext.spinningBlade.stepTime = next->time;
    else
        entity->ext.spinningBlade.stepTime = entity->spawnParam0 << 16;
}

/** Init: graphics, affine slot, hitboxes, spin direction and the first step. */
void SpinningBladeCreate(struct EwramData_EntityData *entity)
{
    u16 slot;
    const struct SpinningBladeStep *motion;
    if (!Entity_LoadGraphics(entity, sSpinningBladeGfx, sSpinningBladePalette, 0, sSpinningBladeSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->drawFunc = SpinningBlade_Draw;
    entity->affineIndex = slot;
    entity->affine = 1;
    entity->spriteLayer = 10;
    Hit_Enable(entity, 8, SpinningBlade_OnPlayerContact, SpinningBlade_OnHit);
    HitBox_SetAttackRaw(entity, HITBOX(-6, -6, 12, 12));
    HitBox_SetBodyRaw(entity, HITBOX(-6, -6, 12, 12));
    entity->ext.spinningBlade.spin = 0x400;
    entity->flipX = entity->spawnParam1;
    entity->spawnParam1 = entity->flipX;
    if (entity->spawnParam1 != 0)
        entity->ext.spinningBlade.spin = -entity->ext.spinningBlade.spin;
    entity->spawnParam0 += 14;
    motion = &sSpinningBladeSteps[entity->state];
    entity->velX.whole = motion->velX;
    entity->velY.whole = motion->velY;
    if (entity->spawnParam1 != 0)
        entity->velX.whole = -entity->velX.whole;
    if (motion->time == 0)
        entity->ext.spinningBlade.stepTime = entity->spawnParam0 << 16;
    else
        entity->ext.spinningBlade.stepTime = motion->time;
    entity->ext.spinningBlade.stepTime >>= 1;
    entity->scrollWithBg = 1;
}

/* Move by the step velocity; count the step time down or start the next step. */
static inline void SpinningBladeStep(struct EwramData_EntityData *entity, s32 next)
{
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    if (entity->ext.spinningBlade.stepTime > 0)
        entity->ext.spinningBlade.stepTime -= 0x10000;
    else
        SpinningBladeNextStep(entity, next);
}

/* States of SpinningBlade (entity->state): index of sSpinningBladeSteps, left and right
 * are swapped when mirrored. */
enum {
    SPINNING_BLADE_STATE_RIGHT = 0,
    SPINNING_BLADE_STATE_DOWN = 1,
    SPINNING_BLADE_STATE_LEFT = 2,
    SPINNING_BLADE_STATE_UP = 3,
};

void SpinningBladeUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (Entity_IsNearScreen(entity) == 0)
    {
        entity->hidden = 1;
        return;
    }
    entity->hidden = 0;
    entity->ext.spinningBlade.angle += entity->ext.spinningBlade.spin;
    switch (entity->state)
    {
    case SPINNING_BLADE_STATE_RIGHT:
        SpinningBladeStep(entity, SPINNING_BLADE_STATE_DOWN);
        break;
    case SPINNING_BLADE_STATE_DOWN:
        SpinningBladeStep(entity, SPINNING_BLADE_STATE_LEFT);
        break;
    case SPINNING_BLADE_STATE_LEFT:
        SpinningBladeStep(entity, SPINNING_BLADE_STATE_UP);
        break;
    case SPINNING_BLADE_STATE_UP:
        SpinningBladeStep(entity, SPINNING_BLADE_STATE_RIGHT);
        break;
    }
    Hit_CheckWithPlayer(&result, entity);
    ObjAffine_Set((s16)entity->ext.spinningBlade.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief Hit callback of object 0x19: sound 0x69 and a hit effect at a random
 * spot (0..15 px) from the entity.
 */
void SpinningBlade_OnHit(struct EwramData_EntityData *entity)
{
    s32 x;

    PlaySong(SE_METAL_HIT);
    x = (s16)entity->posX.split.pixel + RandomSigned(0x10);
    HitEffect_Spawn(x, (s16)entity->posY.split.pixel + RandomSigned(0x10), 0);
}

/**
 * @brief Draw frame 0 without and frame 1 with affine.
 */
void SpinningBlade_Draw(struct EwramData_EntityData *entity)
{
    entity->affine = 0;
    entity->animFrame = 0;
    Sprite_Draw(entity);
    entity->affine = 1;
    entity->animFrame = 1;
    Sprite_Draw(entity);
}

void ConveyorSwitchCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphicsWide(entity, sConveyorSwitchGfx, sAreaPropsPalette, 1, sConveyorSwitchSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 2, 0, 0);
    Anim_Update(entity);
    entity->spriteLayer = 3;
    Hit_Enable(entity, 11, NULL, 0);
    HitBox_SetBodyRaw(entity, HITBOX(-8, -16, 16, 16));
    entity->hit.flags |= HIT_NO_ATTACK;
    entity->hit.flags |= HIT_NO_DAMAGE;
    gEwramData->gameState.conveyorSpeed = -0x14000;
}

void ConveyorSwitchUpdate(struct EwramData_EntityData *entity)
{
    s32 index;
    u16 color;
    const u16 *colors;
    Player_QueueEntity(entity, 0);
    switch (entity->state)
    {
    case CONVEYOR_SWITCH_STATE_WAIT:
        if (gEwramData->playerState.standingPlatform == entity)
        {
            entity->subState ^= 1;
            HitBox_SetBodyRaw(entity, HITBOX(-8, -12, 16, 12));
            Anim_StartIndexed(entity, entity->subState + 2, 0, 0);
            PlaySong(0x133);
            entity->state = CONVEYOR_SWITCH_STATE_PRESSED;
        }
        break;
    case CONVEYOR_SWITCH_STATE_PRESSED:
        if (gEwramData->gameState.conveyorSpeed < 0x14000)
            gEwramData->gameState.conveyorSpeed += 0x1000;
        break;
    }
    entity->ext.conveyorSwitch.scroll += gEwramData->gameState.conveyorSpeed;
    colors = sConveyorSwitchColors;
    index = ((entity->ext.conveyorSwitch.scroll / 8) >> 16) % 3;
    if (index < 0)
        index = -index;
    color = colors[index];
    if (entity->ext.conveyorSwitch.color != color)
    {
        entity->ext.conveyorSwitch.color = color;
        BgPalette_LoadRange(sConveyorSwitchBgPalette, color, 1, 8);
    }
    Anim_Update(entity);
}

/* Object 0x1A has no create or update behavior. */
void EmptyObject1ACreate(struct EwramData_EntityData *entity)
{
}

void EmptyObject1AUpdate(struct EwramData_EntityData *entity)
{
}
