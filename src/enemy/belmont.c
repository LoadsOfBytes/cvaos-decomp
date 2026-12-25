/*
 * Belmont (boss): scene, combat states, attacks, projectile waves, power particles, subweapons and fragments.
 */
#include "core.h"
#include "belmont_entity.h"
#include "in_game.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "player_core.h"
#include "structs/entity_template.h"
#include "sound.h"
#include "music.h"
#include "structs/entity_render_flags.h"
#include "map_flags.h"
#include "player_level.h"
#include "entity_util.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "shop_update.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "bg_and_collision.h"
#include "entity_motion.h"
#include "constants/game_flags.h"
#include "constants/hit_flags.h"
#include "constants/player_states.h"
#include "constants/room_entities.h"
#include "gba/keys.h"
#include "macros.h"

/* Move a pixel coordinate by a random -7..+8. */
static inline void JitterPosition(u16 *pos, u32 random)
{
    s32 jitter = (random & 15) - 8;
    *pos -= jitter;
}

void Belmont_OnHit(struct Entity *entity, s32 kind, u16 *hit);
void Belmont_UpdateBestiaryPreview(struct Entity *);
void Belmont_UpdateDefeat(struct Entity *);
void Belmont_UpdateDodge(struct Entity *);
void Belmont_UpdateHitReaction(struct Entity *);
void Belmont_EnterCombat(struct Entity *);
void Belmont_UpdateCombat(struct Entity *);
void Belmont_UpdateMeleeAttack(struct Entity *);
void Belmont_UpdateJumpAttack(struct Entity *);
void Belmont_UpdateWaveAttack(struct Entity *);
void Belmont_UpdateSubweaponAttack(struct Entity *);
void Belmont_UpdateJumpSlide(struct Entity *);
void Belmont_UpdatePoweredPhase(struct Entity *);
struct Entity *Belmont_CreateMovementEffect(struct Entity *);
struct Entity *Belmont_CreateSubweapon(struct Entity *, s32);
s32 Belmont_CreateAttachedWeapon(struct Entity *);
void BelmontMovementEffect_Update(struct Entity *);
void BelmontAttachedWeapon_Update(struct Entity *);
void BelmontSubweapon0_Update(struct Entity *);
void BelmontSubweapon1_Update(struct Entity *);
void BelmontSubweapon2_Update(struct Entity *);
void BelmontSubweapon3_Update(struct Entity *);
void FragmentSet_Update(struct Entity *);

/* States of Belmont (entity->state), named after the update function the dispatcher calls. */
enum {
    BELMONT_STATE_INTRO = 1,
    BELMONT_STATE_COMBAT = 2,
    BELMONT_STATE_ENTER_COMBAT = 3,
    BELMONT_STATE_JUMP_ATTACK = 4,
    BELMONT_STATE_WAVE_ATTACK = 5,
    BELMONT_STATE_SUBWEAPON_ATTACK = 6,
    BELMONT_STATE_MELEE_ATTACK = 7,
    BELMONT_STATE_POWERED_PHASE = 8,
    BELMONT_STATE_DODGE = 9,
    BELMONT_STATE_JUMP_SLIDE = 10,
    BELMONT_STATE_HIT_REACTION = 11,
    BELMONT_STATE_PREVIEW = 12,
    BELMONT_STATE_SCENE = 13,
    BELMONT_STATE_DEFEAT = 240,
};

/* entity->subState of Belmont_UpdateCombat */
enum {
    BELMONT_COMBAT_START = 0,
    BELMONT_COMBAT_WALK = 1,
    BELMONT_COMBAT_BACK_OFF = 2,
};

/* entity->subState of Belmont_UpdateJumpAttack */
enum {
    BELMONT_JUMP_LEAP = 0,
    BELMONT_JUMP_RISE = 1,
    BELMONT_JUMP_RECOVER = 2,
    BELMONT_JUMP_DIVE = 3,
    BELMONT_JUMP_AIR_THROW = 4,
    BELMONT_JUMP_BACK_LEAP = 5,
    BELMONT_JUMP_BACK_RISE = 6,
};

/* entity->subState of Belmont_UpdateHitReaction */
enum {
    BELMONT_HIT_REACTION_START = 0,
    BELMONT_HIT_REACTION_KNOCKBACK = 1,
    BELMONT_HIT_REACTION_SLIDE = 2,
    BELMONT_HIT_REACTION_RECOVER = 255,
};

/* States of BelmontSubweapon (entity->state). */
enum {
    BELMONT_SUBWEAPON_STATE_INIT = 0,
    BELMONT_SUBWEAPON_STATE_ACTIVE = 1,
    BELMONT_SUBWEAPON_STATE_DELETE = 2,
    BELMONT_SUBWEAPON_STATE_BURN = 3,
};

/* States of a Belmont scene object (entity->state). */
enum {
    BELMONT_SCENE_OBJECT_STATE_DONE = 127,
};

/* Belmont initialization distinguishes scene entry and combat entry. */
void EnemyBelmontCreate(struct Entity *entity)
{
    void *palette = sJuliusEntityPalette;
    void *sprite = sJuliusSpriteSheet;
    u8 *graphics = sBelmontGfx;
    s32 kind = entity->spawnParam0;
    if (kind == ENEMY_PARAM_BOSS)
    {
        if (!gEwramData->gameState.bestiaryPreview)
        {
            entity->ext.belmont.flags |= BELMONT_FLAG_SCENE_OBJECTS;
            if (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_JULIUS)
            {
                EntityDelete(entity);
                return;
            }
            Game_SetMenusEnabled(0);
            entity->state = kind;
            entity->stage = 0;
            entity->subState = 0;
            return;
        }
    }
    else if (!gEwramData->gameState.bestiaryPreview)
    {
        Game_SetMenusEnabled(1);
        Player_SetSelectedTarget(entity);
        gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
    }
    if (!Entity_LoadGraphics(entity, graphics, palette, 0, sprite))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
    Anim_Update(entity);
    entity->spriteLayer = 17;
    entity->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    entity->flipX = 0;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = BELMONT_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->state = BELMONT_STATE_ENTER_COMBAT;
    entity->stage = 0;
    entity->subState = 0;
    entity->ext.belmont.attack = entity->attack;
    entity->ext.belmont.attackOff = 0;
    entity->attack = 0;
    Entity_SnapToGround(entity);
    Entity_EnableBoxes(entity, Enemy_OnContact, Belmont_OnHit);
}

/**
 * @brief When BELMONT_FLAG_SCENE_OBJECTS is set, create the indexed table-configured
 * object 0x20, link it to Belmont and set its event bit. Retain room-
 * relative positioning for entry 0 and owner positioning for later entries.
 */
void Belmont_CreateSceneObject(struct Entity *entity, s32 index)
{
    const struct RoomEntityRecord *info = &sBelmontSceneObjects[index];
    if (entity->ext.belmont.flags & BELMONT_FLAG_SCENE_OBJECTS)
    {
        struct Entity *object = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
        if (object)
        {
            s32 facing;
            entity->ext.belmontScene.objectIndex = ENTITY_INDEX(object);
            ENTITY_PARENT_INDEX(object) = ENTITY_INDEX(entity);
            if (index == 0)
            {
                s32 x = info->x << 16;
                struct BgLayerState *bg = &gEwramData->bgInfo[1];
                object->posX.whole = x - bg->xPos.whole;
                object->posY.whole = (info->y << 16) - bg->yPos.whole;
            }
            else
            {
                object->posX.whole = entity->posX.whole;
                object->posY.whole = entity->posY.whole;
            }
            facing = 0;
            if (object->posX.whole < gEwramData->playerState.player->posX.whole)
                facing = 1;
            object->flipX = facing;
            object->scrollWithBg = 1;
            object->spawnParam0 = info->spawnParam0;
            object->spawnParam1 = info->spawnParam1;
            object->spawnIndex = info->spawnIndex;
            object->enemyId = info->entityId;
            object->drawFunc = Sprite_DrawEntity;
            object->updateFunc = EventSceneControllerUpdate;
            EventSceneControllerCreate(object);
            gEwramData->gameState.roomEntitySpawn.spawnedFlags[info->spawnIndex >> 5] |= 1 << (info->spawnIndex & 31);
        }
    }
}

/* Steps of Belmont_UpdateIntro. */
enum {
    BELMONT_INTRO_WAIT = 0,
    BELMONT_INTRO_PAUSE = 1,
    BELMONT_INTRO_CREATE_SCENE = 2,
    BELMONT_INTRO_SCENE_DELAY = 3,
    BELMONT_INTRO_WAIT_SCENE = 4,
};

/**
 * @brief Intro state (1): gate menus, supply player input, wait and create
 * scene entry 0, then reinitialize Belmont for combat when the scene object is
 * gone.
 */
void Belmont_UpdateIntro(struct Entity *entity)
{
    struct Entity *object = &gEwramData->entityData[entity->ext.belmontScene.objectIndex];
    Game_SetMenusEnabled(0);
    if (entity->stage <= BELMONT_INTRO_SCENE_DELAY)
        SetPlayerInput(INPUT_PRIORITY_HIGH, KEY_LEFT);
    switch (entity->stage)
    {
    case BELMONT_INTRO_WAIT:
        entity->timer = 56;
        entity->stage++;
        break;
    case BELMONT_INTRO_CREATE_SCENE:
        entity->hidden = 1;
        Belmont_CreateSceneObject(entity, 0);
        entity->stage++;
        entity->timer = 32;
        break;
    case BELMONT_INTRO_PAUSE:
    case BELMONT_INTRO_SCENE_DELAY:
        if (--entity->timer == 0xFF)
            entity->stage++;
        break;
    case BELMONT_INTRO_WAIT_SCENE:
        if (object == NULL)
        {
            entity->spawnParam0 = 0;
            EnemyBelmontCreate(entity);
        }
        else if (object->updateFunc == NULL || object->enemyId != OBJECT_ID_EVENT_SCENE_CONTROLLER)
        {
            entity->spawnParam0 = 0;
            EnemyBelmontCreate(entity);
        }
        break;
    }
}

/* Belmont scene setup and player position at the room boundary. */
#define PLAYER (gEwramData->playerState.player)
/* Steps of Belmont_UpdateSceneBoundary (entity->subState). */
enum {
    BELMONT_BOUNDARY_LOAD = 0,
    BELMONT_BOUNDARY_ACTIVE = 1,
};

/**
 * @brief Scene state (13): load the display animation, create scene entry
 * 2 at the player boundary and hold the player there while the object
 * remains active.
 */
void Belmont_UpdateSceneBoundary(struct Entity *entity)
{
    void *palette = sJuliusEntityPalette;
    void *sprite = sJuliusSpriteSheet;
    u8 *graphics = sBelmontGfx;
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    u16 boundary = 192 - bg->xPos.split.pixel;
    s32 state = entity->subState;

    if (state != BELMONT_BOUNDARY_ACTIVE)
    {
        if (state > BELMONT_BOUNDARY_ACTIVE)
            return;
        if (state != BELMONT_BOUNDARY_LOAD)
            return;
        if (!Entity_LoadGraphics(entity, graphics, palette, 0, sprite))
        {
            EntityDelete(entity);
            return;
        }
        if (entity->animScriptIndex != 4)
            Anim_StartIndexed(entity, 4, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        Anim_Update(entity);
        entity->spriteLayer = 17;
        entity->subState++;
    }
    if ((s16)PLAYER->posX.split.pixel < (s16)boundary)
    {
        struct Entity *object;
        if (entity->stage == 0)
        {
            Belmont_CreateSceneObject(entity, 2);
            entity->stage++;
        }
        object = &gEwramData->entityData[entity->ext.belmontScene.objectIndex];
        if (object->updateFunc != NULL)
        {
            PLAYER->posX.split.pixel = boundary;
            PLAYER->velX.whole = 0;
            PLAYER->accelX.whole = 0;
            PLAYER->flipX = 1;
        }
    }
}

/* Belmont dispatch, hit flashing, collision and active hitbox gating. */
void EnemyBelmontUpdate(struct Entity *entity)
{
    if (entity->state == BELMONT_STATE_INTRO)
    {
        Belmont_UpdateIntro(entity);
        return;
    }
    if (entity->state == BELMONT_STATE_SCENE)
    {
        Belmont_UpdateSceneBoundary(entity);
        return;
    }
    if (entity->state == BELMONT_STATE_PREVIEW)
    {
        Belmont_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state == BELMONT_STATE_DEFEAT)
    {
        Belmont_UpdateDefeat(entity);
        return;
    }
    if (entity->state == BELMONT_STATE_DODGE)
    {
        Belmont_UpdateDodge(entity);
        return;
    }
    if (entity->state == BELMONT_STATE_HIT_REACTION)
    {
        Belmont_UpdateHitReaction(entity);
        Entity_AnimateWithBoxes(entity);
        return;
    }
    if (!(entity->enemyFlags & ENEMY_FLAG_DEFEATED))
    {
        if (Entity_IsNearScreen(entity))
            Player_TrackEntity(entity);
        Enemy_UpdateHitFlash(entity);
    }
    if (entity->ext.belmont.flash != 0)
    {
        entity->hidden = entity->ext.belmont.flash & 1;
        entity->ext.belmont.flash--;
    }
    else
        entity->hidden = 0;
    switch (entity->state)
    {
    case BELMONT_STATE_ENTER_COMBAT:
        Belmont_EnterCombat(entity);
        break;
    case BELMONT_STATE_COMBAT:
        Belmont_UpdateCombat(entity);
        break;
    case BELMONT_STATE_MELEE_ATTACK:
        Belmont_UpdateMeleeAttack(entity);
        break;
    case BELMONT_STATE_JUMP_ATTACK:
        Belmont_UpdateJumpAttack(entity);
        break;
    case BELMONT_STATE_WAVE_ATTACK:
        Belmont_UpdateWaveAttack(entity);
        break;
    case BELMONT_STATE_SUBWEAPON_ATTACK:
        Belmont_UpdateSubweaponAttack(entity);
        break;
    case BELMONT_STATE_JUMP_SLIDE:
        Belmont_UpdateJumpSlide(entity);
        break;
    case BELMONT_STATE_POWERED_PHASE:
        Belmont_UpdatePoweredPhase(entity);
        break;
    }
    Entity_AnimateWithBoxes(entity);
    if (entity->attack == 0)
        entity->hit.flags |= HIT_NO_ATTACK;
    else
        entity->hit.flags &= (u8)~HIT_NO_ATTACK;
    if (entity->state != BELMONT_STATE_HIT_REACTION && entity->ext.belmont.flash == 0)
        Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Combat state (2): update movement/cooldown and choose attacks, dodges
 * or the low-HP powered phase from proximity, player state, room bounds and
 * randomness.
 */
void Belmont_UpdateCombat(struct Entity *entity)
{
    s32 facing = entity->flipX;
    u32 work;
    s32 nearby;
    switch (entity->subState)
    {
    case BELMONT_COMBAT_START:
    case BELMONT_COMBAT_WALK:
        if (entity->ext.belmont.cooldown != 0)
            entity->ext.belmont.cooldown--;
        if (entity->animScriptIndex != 1)
            Anim_StartIndexed(entity, 1, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
        if (!(Entity_TryWalk(entity, 0x20000, 0x200000, 0x40000, 0) & 4))
            entity->posY.whole += entity->velY.whole;
        if ((s16)entity->hp < (u16)((u32)sEnemyData[entity->enemyId].hp / 3))
        {
            u8 mask;

            if (Entity_IsOffsetOutsideRoom(entity, 128, 0) || Entity_IsOffsetOutsideRoom(entity, -128, 0))
            {
                if (Entity_IsOffsetOutsideRoom(entity, 128, 0))
                    entity->flipX = 0;
                else
                    entity->flipX = 1;
                entity->state = BELMONT_STATE_DODGE;
                entity->stage = 0;
                entity->subState = 0;
                return;
            }

            mask = entity->ext.belmont.flags & BELMONT_FLAG_POWERED;
            if (mask == 0)
            {
                entity->state = BELMONT_STATE_POWERED_PHASE;
                entity->stage = mask;
                entity->subState = mask;
                entity->ext.belmont.flags |= BELMONT_FLAG_POWERED;
                gEwramData->gameState.stateFlags |= STATE_JULIUS_ARENA;
                break;
            }
        }
        if (Entity_IsTargetInCenteredBox(entity, 32, 48))
        {
            work = RandomNumberGenerator() % 12;
            if (work == 0)
            {
                entity->state = BELMONT_STATE_DODGE;
                entity->stage = work;
                entity->subState = work;
                return;
            }
            work = RandomNumberGenerator() % 8;
            if (work == 0)
            {
                entity->state = BELMONT_STATE_JUMP_ATTACK;
                entity->stage = work;
                entity->subState = work;
                return;
            }
            work = RandomNumberGenerator() % 4;
            if (work == 0)
            {
                entity->state = BELMONT_STATE_JUMP_SLIDE;
                entity->stage = work;
                entity->subState = work;
                return;
            }
        }
        if (entity->subState == BELMONT_COMBAT_WALK)
        {
            if (entity->flipX != facing)
            {
                entity->subState++;
                entity->stage = 0;
                break;
            }
        }
        else
            entity->subState = BELMONT_COMBAT_WALK;

        nearby = Entity_IsTargetInCenteredBox(entity, 128, 64);
        if (nearby)
        {
            struct Entity *player = gEwramData->playerState.player;
            if (player->state == PLAYER_STATE_WEAPON_ATTACK && player->flipX == entity->flipX && player->animStep == 0)
            {
                work = RandomNumberGenerator() % 8;
                if (work == 0)
                {
                    entity->state = BELMONT_STATE_DODGE;
                    entity->stage = work;
                    entity->subState = work;
                    return;
                }
                work = RandomNumberGenerator() % 6;
                if (work == 0)
                {
                    entity->state = BELMONT_STATE_JUMP_ATTACK;
                    entity->stage = work;
                    entity->subState = work;
                    return;
                }
            }
            work = RandomNumberGenerator() % 10;
            if (work == 0)
            {
                entity->state = BELMONT_STATE_MELEE_ATTACK;
                entity->stage = work;
                entity->subState = work;
                return;
            }
            if (!(RandomNumberGenerator() % 50))
            {
                entity->state = BELMONT_STATE_JUMP_SLIDE;
                entity->stage = 0;
                entity->subState = 0;
                return;
            }
        }
        else if ((Player_GetFocusedActionFlags() & PLAYER_ACTION_AIRBORNE) && RandomNumberGenerator() % 60 == 20)
        {
            entity->state = BELMONT_STATE_JUMP_ATTACK;
            entity->stage = nearby;
            entity->subState = BELMONT_JUMP_BACK_LEAP;
            break;
        }

        if ((entity->ext.belmont.flags & BELMONT_FLAG_POWERED) && Entity_IsTargetInCenteredBox(entity, 256, 128) && RandomNumberGenerator() % 30 == 0 && entity->ext.belmont.cooldown == 0)
        {
            entity->ext.belmont.cooldown = RandomNumberGenerator() % 4;
            entity->state = BELMONT_STATE_SUBWEAPON_ATTACK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case BELMONT_COMBAT_BACK_OFF:
    {
        s32 roll;
        if (entity->stage == 0)
        {
            entity->timer = 10;
            entity->stage++;
        }
        Entity_TryWalk(entity, 0x4000, 0x10000, 0x10000, 0);
        roll = RandomNumberGenerator() & 3;
        if (roll == 0 && Entity_IsTargetInCenteredBox(entity, 32, 256) && (Player_GetFocusedActionFlags() & PLAYER_ACTION_AIR_JUMP_USED))
        {
            entity->state = BELMONT_STATE_JUMP_ATTACK;
            entity->stage = roll;
            entity->subState = roll;
            break;
        }
        if (--entity->timer == 0xFF)
        {
            entity->subState--;
            entity->stage = 0;
        }
        break;
    }
    }
}

/**
 * @brief Melee state (7): select the strike animation, play event sounds
 * and gate contact damage by animation step, then return to combat.
 */
void Belmont_UpdateMeleeAttack(struct Entity *entity)
{
    switch (entity->subState)
    {
    case STEP_START:
        if (Player_GetFocusedActionFlags() & PLAYER_ACTION_CROUCHING)
        {
            if (entity->animScriptIndex != 6)
                Anim_StartIndexed(entity, 6, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        }
        else
        {
            if (entity->animScriptIndex != 5)
                Anim_StartIndexed(entity, 5, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        }
        entity->subState++;
        entity->stage = 0;
    case STEP_RUN:
        if (entity->animStep == 4)
        {
            const u16 *songs = sBelmontMeleeSounds;
            PlaySong(songs[RandomNumberGenerator() % 2]);
        }
        if (entity->animStep == 8)
            PlaySong(0xFC);
        if (entity->animStep > 7)
            entity->attack = entity->ext.belmont.attack;
        else
            entity->attack = 0;
        if (entity->animDone)
        {
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
            entity->attack = entity->ext.belmont.attackOff;
        }
        break;
    }
}

/* Belmont leap and airborne attack selection, with landing recovery. */
/* Retain the facing test present in the original collision response. */
#define STOP_HORIZONTAL(e) \
    { \
        if ((e)->flipX) \
            (e)->accelX.whole = (e)->velX.whole = 0; \
        else \
            (e)->accelX.whole = (e)->velX.whole = 0; \
    }
/* Steps of Belmont_UpdateJumpAttack. */
enum {
    BELMONT_JUMP_ATTACK_RISE_SOUND = 0,
    BELMONT_JUMP_ATTACK_RISE_START = 1,
    BELMONT_JUMP_ATTACK_RISE_RUN = 2,
};

/**
 * @brief Jump state (4): leap, choose airborne attacks and afterimages, resolve
 * terrain and recover on landing.
 */
void Belmont_UpdateJumpAttack(struct Entity *entity)
{
    s32 collision;
    switch (entity->subState)
    {
    case BELMONT_JUMP_LEAP:
    {
        PlaySong(0x125);
        entity->accelX.whole = 0;
        entity->accelY.whole = 0;
        entity->velY.whole = 0;
        entity->velX.whole = Q16(1);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->accelY.whole = 0x1800;
        entity->velY.whole = entity->accelY.whole * -35;
        entity->subState++;
        entity->stage = 0;
        if (entity->animScriptIndex != 3)
            Anim_StartIndexed(entity, 3, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        break;
    }
    case BELMONT_JUMP_RISE:
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (collision & 3)
            STOP_HORIZONTAL(entity);
        if (Entity_ClampXToRoom(entity, 1))
            STOP_HORIZONTAL(entity);
        if (entity->velY.whole >= -(entity->accelY.whole << 1))
        {
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case BELMONT_JUMP_RECOVER:
        if (entity->stage == 0)
        {
            if (entity->animScriptIndex != 16)
                Anim_StartIndexed(entity, 16, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            Anim_Update(entity);
            entity->timer = 4;
            entity->stage++;
        }
        else
        {
            Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
            if (--entity->timer == 255)
            {
                u32 roll = RandomNumberGenerator() & 1;
                if (roll == 0)
                {
                    entity->velX.whole = -Q16(3);
                    entity->velY.whole = Q16(2);
                    entity->accelX.whole = -0x400;
                    entity->accelY.whole = 0x400;
                    if (entity->flipX)
                    {
                        entity->velX.whole = -entity->velX.whole;
                        entity->accelX.whole = 0x400;
                    }
                    entity->attack = 80;
                    if (entity->animScriptIndex != 9)
                        Anim_StartIndexed(entity, 9, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                    PlaySong(0x1EC);
                    Anim_Update(entity);
                    Afterimage_Create(entity, 28, 5, 2);
                    Afterimage_Create(entity, 28, 3, 2);
                }
                else
                {
                    if (entity->animScriptIndex != 17)
                        Anim_StartIndexed(entity, 17, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                    Anim_Update(entity);
                }
                entity->subState++;
                entity->stage = 0;
            }
        }
        break;
    case BELMONT_JUMP_DIVE:
        if (entity->stage == 0)
            entity->stage++;
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (collision & 3)
            STOP_HORIZONTAL(entity);
        if (Entity_ClampXToRoom(entity, 1))
            STOP_HORIZONTAL(entity);
        if (collision & 8)
        {
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            entity->velY.whole = 0;
            entity->subState++;
            entity->stage = 0;
            entity->attack = entity->ext.belmont.attackOff;
        }
        break;
    case BELMONT_JUMP_AIR_THROW:
        switch (entity->stage)
        {
        case BELMONT_JUMP_ATTACK_RISE_SOUND:
            PlaySong(0x126);
            entity->stage++;
        case BELMONT_JUMP_ATTACK_RISE_START:
            if (entity->animScriptIndex != 4)
                Anim_StartIndexed(entity, 4, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->stage++;
            entity->timer = 16;
        case BELMONT_JUMP_ATTACK_RISE_RUN:
            if ((u8)(entity->timer % 5) == 0)
            {
                struct Entity *effect = Belmont_CreateMovementEffect(entity);
                JitterPosition(&effect->posX.split.pixel, RandomNumberGenerator());
                effect->posY.split.pixel += 2;
            }
            if (--entity->timer == 255)
            {
                entity->state = BELMONT_STATE_COMBAT;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        }
        break;
    case BELMONT_JUMP_BACK_LEAP:
    {
        s32 zero = entity->stage;
        if (zero == 0)
        {
            PlaySong(0x125);
            entity->accelX.whole = zero;
            entity->accelY.whole = zero;
            entity->velY.whole = zero;
            entity->velX.whole = -Q16(1);
            if (entity->flipX)
                entity->velX.whole = -entity->velX.whole;
            entity->accelY.whole = 0x1800;
            entity->velY.whole = entity->accelY.whole * -35;
            if (entity->animScriptIndex != 3)
                Anim_StartIndexed(entity, 3, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->stage++;
        }
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (collision & 3)
            STOP_HORIZONTAL(entity);
        if (Entity_ClampXToRoom(entity, 1))
            STOP_HORIZONTAL(entity);
        if (entity->velY.whole >= -(entity->accelY.whole << 1))
        {
            entity->subState = BELMONT_JUMP_RECOVER;
            entity->stage = 0;
        }
        if (Entity_IsTargetInCenteredBox(entity, 128, 64))
        {
            entity->subState = BELMONT_JUMP_BACK_RISE;
            entity->stage = 0;
            entity->attack = entity->ext.belmont.attack;
        }
        break;
    }
    case BELMONT_JUMP_BACK_RISE:
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (collision & 3)
            STOP_HORIZONTAL(entity);
        if (Entity_ClampXToRoom(entity, 1))
            STOP_HORIZONTAL(entity);
        if (collision & 8)
        {
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            entity->velY.whole = 0;
            entity->subState = BELMONT_JUMP_AIR_THROW;
            entity->stage = 0;
            entity->attack = entity->ext.belmont.attackOff;
        }
        else
        {
            switch (entity->stage)
            {
            case STEP_START:
                if (entity->animScriptIndex != 5)
                    Anim_StartIndexed(entity, 5, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                entity->stage++;
                break;
            case STEP_RUN:
                if (entity->animStep == 8)
                {
                    PlaySong(0xFC);
                    if (RandomNumberGenerator() % 3 == 0)
                        PlaySong(0x1DF);
                }
                if (entity->animDone)
                {
                    if (entity->velY.whole >= (s32)((u32)(-entity->accelY.whole) << 1) && entity->velY.whole <= entity->accelY.whole * 2)
                    {
                        entity->subState = BELMONT_JUMP_RECOVER;
                        entity->stage = 0;
                    }
                    else
                    {
                        if (entity->animScriptIndex != 17)
                            Anim_StartIndexed(entity, 17, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                        entity->subState = BELMONT_JUMP_DIVE;
                        entity->stage = 0;
                    }
                    entity->attack = entity->ext.belmont.attackOff;
                }
                break;
            }
        }
        break;
    }
}

/* Steps of BelmontWaveProjectile_Update. */
enum {
    BELMONT_WAVE_STATE_DELAY = 0,
    BELMONT_WAVE_STATE_LAUNCH = 1,
    BELMONT_WAVE_STATE_FLY = 2,
};

/**
 * @brief Wait for the initial delay, rise with gravity and alternate frames
 * 7/8, then remove at the existing downward-velocity threshold.
 */
void BelmontWaveProjectile_Update(struct Entity *entity)
{
    s32 state = entity->state;
    switch (state)
    {
    case BELMONT_WAVE_STATE_DELAY:
        if (--entity->timer == 0xFF)
        {
            entity->state++;
            entity->stage = state;
            entity->subState = state;
        }
        break;
    case BELMONT_WAVE_STATE_LAUNCH:
        entity->hidden = 0;
        entity->state++;
        entity->stage = 0;
        entity->subState = 0;
        entity->velY.whole = -0x1F000;
        entity->accelY.whole = 0x1000;
        entity->animFrame = 7;
        break;
    case BELMONT_WAVE_STATE_FLY:
        if ((entity->timer++ & 1) != 0)
        {
            if (entity->animFrame == 7)
                entity->animFrame = 8;
            else
                entity->animFrame = 7;
        }
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (entity->velY.whole == Q16(2))
        {
            EntityDelete(entity);
            return;
        }
        break;
    }
    entity->hit.flags |= HIT_NO_DAMAGE;
    Enemy_CheckHitPlayer(entity);
}

/* Belmont projectile wave: nineteen delayed entities around the owner. */
/**
 * @brief Create up to nineteen delayed wave projectiles at spaced offsets
 * from the owner, copying its attack damage. Stop on allocation or
 * graphics failure and preserve the asymmetric loop range -10 through 9.
 */
void Belmont_SpawnProjectileWave(struct Entity *entity)
{
    void *palette = sJuliusPalette;
    void *sprite = sBelmontSpriteSheet;
    u8 *graphics = sBelmontWeaponGfx;
    s32 i = -10;
    s32 offset = -0x8C0000;
    do
    {
        struct Entity *projectile;
        if (i != 0)
        {
            projectile = Entity_CreateObject(BelmontWaveProjectile_Update);
            if (!projectile)
                return;
            if (!Entity_LoadGraphics(projectile, graphics, palette, 1, sprite))
            {
                EntityDelete(projectile);
                return;
            }
            projectile->posX.whole = entity->posX.whole + offset;
            projectile->posY.whole = entity->posY.whole + 0x200000;
            projectile->timer = ABS(i);
            ENTITY_PARENT_INDEX(projectile) = ENTITY_INDEX(entity);
            projectile->spriteLayer = 25;
            projectile->flipX = entity->flipX;
            projectile->scrollWithBg = 1;
            projectile->animFrame = projectile->basePalette;
            projectile->hidden = 1;
            Entity_EnableBoxes(projectile, Enemy_OnContact, 0);
            projectile->hit.flags |= HIT_NO_DAMAGE;
            projectile->ext.belmont.attack = entity->ext.belmont.attack;
            projectile->attack = entity->ext.belmont.attack;
        }
        offset += 0xE0000;
        i++;
    } while (i <= 9);
}

/* Steps of Belmont_UpdateWaveAttack. */
enum {
    BELMONT_WAVE_CAST = 0,
    BELMONT_WAVE_HOLD = 1,
    BELMONT_WAVE_THROW = 2,
    BELMONT_WAVE_RECOVER = 3,
};

/**
 * @brief Wave state (5): sequence charge/release animations and countdowns,
 * spawn the projectile wave, then recover to combat.
 */
void Belmont_UpdateWaveAttack(struct Entity *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case BELMONT_WAVE_CAST:
        if (entity->stage == 0)
        {
            Anim_StartIndexed(entity, 7, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->stage++;
        }
        if (entity->animFrame == 30)
        {
            entity->subState++;
            entity->stage = state;
            entity->animFlags |= ANIM_FLAG_PAUSED;
        }
        break;
    case BELMONT_WAVE_HOLD:
        if (entity->stage == 0)
        {
            entity->timer = 24;
            entity->stage++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case BELMONT_WAVE_THROW:
        if (entity->stage == 0)
        {
            Anim_StartIndexed(entity, 4, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->stage++;
        }
        if (entity->animDone)
        {
            entity->subState++;
            entity->stage = 0;
            Belmont_SpawnProjectileWave(entity);
        }
        break;
    case BELMONT_WAVE_RECOVER:
        if (entity->stage == 0)
        {
            entity->timer = 128;
            entity->stage++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Steps of Belmont_UpdateSubweaponAttack. */
enum {
    BELMONT_SUBWEAPON_CHOOSE = 0,
    BELMONT_SUBWEAPON_AIM = 1,
    BELMONT_SUBWEAPON_THROW = 2,
    BELMONT_SUBWEAPON_RECOVER = 3,
};

/* Steps of Belmont_UpdateSubweaponAttack. */
enum {
    BELMONT_SUBWEAPON_KIND_THROW_0 = 0,
    BELMONT_SUBWEAPON_KIND_THROW_1 = 1,
    BELMONT_SUBWEAPON_KIND_THROW_2 = 2,
};

/**
 * @brief Subweapon state (6): select a variant from target position,
 * telegraph with timed effects and spawn at frame 32 before recovery.
 */
void Belmont_UpdateSubweaponAttack(struct Entity *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case BELMONT_SUBWEAPON_CHOOSE:
        Anim_StartIndexed(entity, 7, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        if (Entity_GetTargetDistanceY(entity) > 16)
            entity->stage = state;
        else if (Entity_IsTargetInCenteredBox(entity, 160, 32))
            entity->stage = BELMONT_SUBWEAPON_KIND_THROW_2;
        else
            entity->stage = BELMONT_SUBWEAPON_KIND_THROW_1;
        entity->subState++;
        entity->timer = 20;
        break;
    case BELMONT_SUBWEAPON_AIM:
        if (entity->animStep == 4)
            entity->animFlags |= ANIM_FLAG_PAUSED;
        if (--entity->timer == 255)
        {
            entity->animFlags &= ~ANIM_FLAG_PAUSED;
            entity->subState++;
        }
        if ((entity->timer & 3) == 0)
        {
            s32 offset = 0x80000;
            s32 variant = entity->stage;
            s32 kind = 7;
            s32 position;
            u32 random;
            if (variant != 0)
            {
                kind = 9;
                if (variant == 1)
                    kind = 6;
            }
            if (entity->flipX)
                offset = -offset;
            random = RandomNumberGenerator();
            position = entity->posX.whole + offset + random % 0x60000;
            position -= 0x30000;
            Effect_CreateFromTable(position, entity->posY.whole - 0x200000, 0, -0x2000, 4, kind);
        }
        break;
    case BELMONT_SUBWEAPON_THROW:
        if (entity->animFrame == 32)
        {
            switch (entity->stage)
            {
            case BELMONT_SUBWEAPON_KIND_THROW_0:
                Belmont_CreateSubweapon(entity, 0);
                break;
            case BELMONT_SUBWEAPON_KIND_THROW_1:
                Belmont_CreateSubweapon(entity, 1);
                break;
            case BELMONT_SUBWEAPON_KIND_THROW_2:
                Belmont_CreateSubweapon(entity, 2);
                break;
            }
            entity->subState++;
            entity->stage = BELMONT_SUBWEAPON_KIND_THROW_0;
        }
        break;
    case BELMONT_SUBWEAPON_RECOVER:
        if (entity->animDone)
        {
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Step toward the owner using the configured signed pixel step. Remove
 * on the existing X or particle-relative Y test, or timer underflow.
 */
void BelmontPowerParticle_Update(struct Entity *entity)
{
    struct Entity *owner =
        &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s8 step = entity->ext.belmontParticle.step;
    u16 initialYMinus32 = entity->posY.split.pixel - 32;

    if ((s16)owner->posX.split.pixel > (s16)entity->posX.split.pixel)
        entity->posX.split.pixel += step;
    else
        entity->posX.split.pixel -= step;
    if ((s16)owner->posY.split.pixel - 32 > (s16)entity->posY.split.pixel)
        entity->posY.split.pixel += step;
    else
        entity->posY.split.pixel -= step;
    /* The Y window uses this particle's position before movement, minus 32,
     * rather than the owner's Y coordinate. */
    if ((s16)entity->posX.split.pixel < (s16)owner->posX.split.pixel + 4 && (s16)entity->posX.split.pixel > (s16)owner->posX.split.pixel - 4)
        EntityDelete(entity);
    else if ((s16)entity->posY.split.pixel < (s16)initialYMinus32 + 4 && (s16)entity->posY.split.pixel > (s16)initialYMinus32 - 4)
        EntityDelete(entity);
    else if (--entity->timer == 255)
        EntityDelete(entity);
}

/**
 * @brief Create a randomized frame-64 particle linked to the owner,
 * with configured movement step 1 and initial countdown 32.
 */
struct Entity *Belmont_CreatePowerParticle(struct Entity *entity)
{
    struct Entity *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BelmontPowerParticle_Update);
    if (effect)
    {
        s32 graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(effect, sCommonObjectSpriteSheet, graphics, 6);
        effect->animFrame = 64;
        ENTITY_PARENT_INDEX(effect) = ENTITY_INDEX(entity);
        effect->ext.belmontParticle.step = 1;
        {
            u32 jitter = RandomNumberGenerator();
            s32 position = entity->posX.whole + 0x800000;
            effect->posX.whole = position - ((jitter & 0x3FFFFF) << 2);
        }
        {
            u32 jitter = RandomNumberGenerator();
            s32 position = entity->posY.whole + 0x800000;
            effect->posY.whole = position - ((jitter & 0x3FFFFF) << 2);
        }
        effect->spriteLayer = entity->spriteLayer - 1;
        effect->scrollWithBg = 1;
        effect->timer = 32;
        effect->drawFunc = Sprite_DrawEntity;
    }
    return effect;
}

/* Steps of Belmont_UpdatePoweredPhase. */
enum {
    BELMONT_POWERED_CREATE_WEAPON = 0,
    BELMONT_POWERED_RISE = 1,
    BELMONT_POWERED_WEAPON_SPIN = 2,
    BELMONT_POWERED_DESCEND = 3,
};

/**
 * @brief Powered state (8): create the attached weapon, sequence tracked sounds
 * and rising particles, then descend and clean up the weapon on ground contact.
 */
void Belmont_UpdatePoweredPhase(struct Entity *entity)
{
    struct Entity *weapon = &gEwramData->entityData[entity->ext.belmontWeapon.index];
    s32 state = entity->subState;
    switch (state)
    {
    case BELMONT_POWERED_CREATE_WEAPON:
        entity->ext.belmont.powerStep++;
        if (!Belmont_CreateAttachedWeapon(entity))
        {
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = state;
            entity->subState = state;
            return;
        }
        entity->accelX.whole = state;
        entity->velX.whole = state;
        entity->accelY.whole = state;
        entity->velY.whole = -Q16(0.125);
        entity->subState++;
        entity->stage = state;
        weapon = &gEwramData->entityData[entity->ext.belmontWeapon.index];
        if (weapon->enemyId == entity->enemyId && weapon)
            Player_RegisterSolidObject(weapon, &sBelmontWeaponSolidCallbacks);
        break;
    case BELMONT_POWERED_RISE:
        if (entity->stage == 0)
        {
            Sound_PlayTracked(250);
            if (entity->animScriptIndex != 10)
                Anim_StartIndexed(entity, 10, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
            entity->stage++;
            entity->timer = 255;
        }
        else
        {
            state &= entity->timer;
            if (state)
                Belmont_CreatePowerParticle(entity);
            if (--entity->timer == 255)
            {
                entity->velY.whole = 0;
                entity->subState++;
                entity->stage = 0;
            }
        }
        break;
    case BELMONT_POWERED_WEAPON_SPIN:
    {
        s32 inner = entity->stage;
        if (inner == 0)
        {
            if (weapon->animScriptIndex != 0)
                Anim_StartIndexed(weapon, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
            weapon->state++;
            weapon->stage = inner;
            weapon->subState = inner;
            Sound_StopTracked(250);
            Sound_PlayTracked(251);
            if (entity->animScriptIndex != 11)
                Anim_StartIndexed(entity, 11, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
            entity->timer = 255;
            entity->stage++;
        }
        else
        {
            if (entity->timer & 1)
            {
                struct Entity *effect = Belmont_CreatePowerParticle(entity);
                if (effect)
                    effect->ext.belmontParticle.step = state;
            }
            if (weapon->animDone && weapon->animScriptIndex != 1)
                Anim_StartIndexed(weapon, 1, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
            if (--entity->timer == 255)
            {
                entity->subState++;
                entity->stage = 0;
            }
        }
        break;
    }
    case BELMONT_POWERED_DESCEND:
    {
        if (entity->stage == 0)
        {
            entity->velY.whole = Q16(0.5);
            entity->stage++;
            weapon->drawSkip = 1;
        }
        else
        {
            s32 x = (s16)entity->posX.split.pixel;
            struct BgLayerState *camera = &gEwramData->bgInfo[1];
            x += (s16)camera->xPos.split.pixel;
            if (Collision_GetPushUpWide(x, (s16)entity->posY.split.pixel + (s16)camera->yPos.split.pixel))
            {
                Sound_StopTracked(251);
                if (entity->animScriptIndex != 0)
                    Anim_StartIndexed(entity, 0, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
                entity->state = BELMONT_STATE_COMBAT;
                entity->stage = 0;
                entity->subState = 0;
                entity->ext.belmontWeapon.index = 0;
                weapon->deleteRequested = 1;
                Player_ClearSolidObject();
            }
        }
        break;
    }
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/* Steps of Belmont_UpdateDodge. */
enum {
    BELMONT_DODGE_START = 0,
    BELMONT_DODGE_BACKFLIP = 1,
    BELMONT_DODGE_GLIDE = 2,
};

/**
 * @brief Dodge state (9, Omnia Vanitas): create afterimages, dash forward
 * relative to facing with timed flashing and terrain bounds handling, then
 * return to combat. Updates animation internally.
 */
void Belmont_UpdateDodge(struct Entity *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case BELMONT_DODGE_START:
        entity->palette = entity->basePalette;
        entity->hitFlashTimer = state;
        entity->ext.belmont.flash = state;
        entity->ext.belmont.hits = state;
        if (entity->animScriptIndex != 3)
            Anim_StartIndexed(entity, 3, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
        Anim_Update(entity);
        entity->subState++;
        entity->stage = state;
        Afterimage_Create(entity, 48, 5, 2);
        Afterimage_Create(entity, 48, 3, 2);
        break;
    case BELMONT_DODGE_BACKFLIP:
        if (entity->animDone)
        {
            PlaySong(0x128);
            if (entity->flipX)
            {
                entity->velX.whole = 0x37000;
                entity->accelX.whole = -0xB00;
            }
            else
            {
                entity->velX.whole = -0x37000;
                entity->accelX.whole = 0xB00;
            }
            entity->subState++;
            entity->stage = 0;
            entity->velY.whole = Q16(1);
            entity->timer = 80;
        }
        break;
    case BELMONT_DODGE_GLIDE:
    {
        s32 collision;
        Entity_FaceTarget(entity);
        entity->hidden = entity->timer & 1;
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (!(collision & 8))
            entity->posY.whole += 0x10000;
        if (collision & 3)
        {
            if (entity->flipX)
                entity->accelX.whole = entity->velX.whole = 0;
            else
                entity->accelX.whole = entity->velX.whole = 0;
        }
        if (Entity_ClampXToRoom(entity, 1))
        {
            if (entity->flipX)
                entity->accelX.whole = entity->velX.whole = 0;
            else
                entity->accelX.whole = entity->velX.whole = 0;
        }
        if (--entity->timer == 255)
        {
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
            entity->objMode = 0;
            entity->timer = 0;
            entity->hidden = 0;
        }
        break;
    }
    }
    Anim_Update(entity);
}

/* Steps of Belmont_UpdateJumpSlide. */
enum {
    BELMONT_JUMP_SLIDE_JUMP = 0,
    BELMONT_JUMP_SLIDE_LAND = 1,
    BELMONT_JUMP_SLIDE_SLIDE_START = 2,
    BELMONT_JUMP_SLIDE_SLIDE = 3,
};

/* Steps of Belmont_UpdateJumpSlide. */
enum {
    BELMONT_SLIDE_JUMP_START = 0,
    BELMONT_SLIDE_JUMP_RISE = 1,
    BELMONT_SLIDE_JUMP_FALL = 2,
};

/**
 * @brief Jump/slide state (10): jump and land, sequence the recovery
 * animations, then move with active damage until the countdown completes.
 */
void Belmont_UpdateJumpSlide(struct Entity *entity)
{
    s32 state = entity->subState;
    s32 collision;
    switch (state)
    {
    case BELMONT_JUMP_SLIDE_JUMP:
        switch (entity->stage)
        {
        case BELMONT_SLIDE_JUMP_START:
            if (entity->flipX)
                entity->velX.whole = -Q16(0.5);
            else
                entity->velX.whole = Q16(0.5);
            entity->accelX.whole = state;
            entity->velY.whole = -Q16(1);
            entity->accelY.whole = 0x800;
            entity->stage++;
            PlaySong(0x125);
            if (entity->animScriptIndex != 3)
                Anim_StartIndexed(entity, 3, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            break;
        case BELMONT_SLIDE_JUMP_RISE:
            collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
            if (collision & 3)
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = state;
                else
                    entity->accelX.whole = entity->velX.whole = state;
            }
            if (Entity_ClampXToRoom(entity, 1))
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = 0;
                else
                    entity->accelX.whole = entity->velX.whole = 0;
            }
            if (entity->velY.whole >= -(entity->accelY.whole << 1))
                entity->stage++;
            break;
        case BELMONT_SLIDE_JUMP_FALL:
            collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
            if (collision & 3)
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = state;
                else
                    entity->accelX.whole = entity->velX.whole = 0;
            }
            if (Entity_ClampXToRoom(entity, 1))
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = 0;
                else
                    entity->accelX.whole = entity->velX.whole = 0;
            }
            if (collision & 8)
            {
                entity->accelX.whole = 0;
                entity->velX.whole = 0;
                entity->accelY.whole = 0;
                entity->velY.whole = 0;
                entity->subState++;
                entity->stage = BELMONT_SLIDE_JUMP_START;
            }
            break;
        }
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        break;
    case BELMONT_JUMP_SLIDE_LAND:
    {
        entity->attack = 0;
        PlaySong(0x127);
        PlaySong(0x1E0);
        if (entity->animScriptIndex != 4)
            Anim_StartIndexed(entity, 4, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        entity->subState++;
        entity->stage = BELMONT_SLIDE_JUMP_START;
    }
    /* The original intentionally continues through the following phases. */
    case BELMONT_JUMP_SLIDE_SLIDE_START:
        if (entity->animDone)
        {
            if (entity->animScriptIndex != 8)
                Anim_StartIndexed(entity, 8, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->timer = 48;
            entity->subState++;
            entity->stage = BELMONT_SLIDE_JUMP_START;
            entity->velY.whole = Q16(0.5);
            if (entity->flipX)
            {
                entity->velX.whole = Q16(2.5);
                entity->accelX.whole = -0x900;
            }
            else
            {
                entity->velX.whole = -Q16(2.5);
                entity->accelX.whole = 0x900;
            }
        }
    case BELMONT_JUMP_SLIDE_SLIDE:
    {
        entity->attack = 75;
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (!(collision & 8))
            entity->posY.whole += 0x20000;
        if (collision & 3)
        {
            if (entity->flipX)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
            else
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
        }
        if (Entity_ClampXToRoom(entity, 1))
        {
            if (entity->flipX)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
            else
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
        }
        if (--entity->timer == 255)
        {
            entity->attack = entity->ext.belmont.attackOff;
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
    }
}

/**
 * @brief Create an animation-4 visual effect slightly above the owner
 * using shared effect graphics. Return it or NULL on entity allocation failure.
 */
struct Entity *Belmont_CreateMovementEffect(struct Entity *entity)
{
    struct Entity *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BelmontMovementEffect_Update);
    if (effect)
    {
        s32 graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(effect, sCommonObjectSpriteSheet, graphics, 6);
        Anim_StartIndexed(effect, 4, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        effect->posX.whole = entity->posX.whole;
        effect->posY.whole = entity->posY.whole - 0x30000;
        effect->spriteLayer = entity->spriteLayer - 1;
        effect->objMode = 1;
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
    return effect;
}

/**
 * @brief Hit-reaction state (11): handle airborne knockback, landing,
 * sliding and recovery. Select defeat BELMONT_STATE_DEFEAT when HP is exhausted
 * or return to combat/dodge according to the existing room tests.
 */
void Belmont_UpdateHitReaction(struct Entity *entity)
{
    s32 state = entity->subState;
    s32 collision;
    s32 inner;
    switch (state)
    {
    case BELMONT_HIT_REACTION_START:
    {
        entity->accelX.whole = state;
        entity->velX.whole = state;
        entity->accelY.whole = state;
        entity->velY.whole = state;
        if (Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0) & 8)
        {
            entity->timer = 24;
            entity->subState = BELMONT_HIT_REACTION_RECOVER;
            entity->stage = state;
        }
        else
        {
            entity->velX.whole = -Q16(1.5);
            entity->accelX.whole = -0x800;
            if (gEwramData->playerState.player->posX.whole < entity->posX.whole)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
            entity->velY.whole = -Q16(1);
            entity->accelY.whole = Q16(0.125);
            entity->subState++;
            entity->stage = 0;
        }
        if (entity->animScriptIndex != 12)
            Anim_StartIndexed(entity, 12, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
        break;
    }
    case BELMONT_HIT_REACTION_KNOCKBACK:
        collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
        if (collision & 3)
        {
            if (entity->flipX)
                entity->accelX.whole = entity->velX.whole = 0;
            else
                entity->accelX.whole = entity->velX.whole = 0;
        }
        if (Entity_ClampXToRoom(entity, 1))
        {
            if (entity->flipX)
                entity->accelX.whole = entity->velX.whole = 0;
            else
                entity->accelX.whole = entity->velX.whole = 0;
        }
        if (collision & 8)
        {
            if (entity->animScriptIndex != 18)
                Anim_StartIndexed(entity, 18, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->velX.whole = -Q16(1.5);
            entity->accelX.whole = 0x800;
            if (gEwramData->playerState.player->posX.whole < entity->posX.whole)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case BELMONT_HIT_REACTION_SLIDE:
        if (entity->velX.whole != 0)
        {
            collision = Entity_MoveWithCollisionProfile(entity, sBelmontMoveProfile, 4, 0);
            if (collision & 3)
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = 0;
                else
                    entity->accelX.whole = entity->velX.whole = 0;
            }
            if (Entity_ClampXToRoom(entity, 1))
            {
                if (entity->flipX)
                    entity->accelX.whole = entity->velX.whole = 0;
                else
                    entity->accelX.whole = entity->velX.whole = 0;
            }
            if ((u8)(entity->timer++ % 7) == 0)
                Belmont_CreateMovementEffect(entity);
        }

        inner = entity->stage;
        switch (inner)
        {
        case 0:
            if (entity->animDone)
            {
                if ((s16)entity->hp <= 0)
                {
                    entity->state = BELMONT_STATE_DEFEAT;
                    entity->stage = inner;
                    entity->subState = inner;
                }
                else
                {
                    if (entity->animScriptIndex != 14)
                        Anim_StartIndexed(entity, 14, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                    entity->stage++;
                }
            }
            break;
        case 1:
            /* Tests entity->animDone (bit 0 of offset 0x59) via inner == 1 for agbcc match. */
            inner &= *ENTITY_RENDER_FLAGS_HIGH_ADDRESS(entity);
            if (inner)
            {
                if (entity->animScriptIndex != 4)
                    Anim_StartIndexed(entity, 4, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
                entity->timer = 8;
                entity->accelX.whole = 0;
                entity->velX.whole = 0;
                entity->accelY.whole = 0;
                entity->velY.whole = 0;
                entity->subState = BELMONT_HIT_REACTION_RECOVER;
                entity->stage = 0;
            }
            break;
        }
        break;
    case BELMONT_HIT_REACTION_RECOVER:
    {
        if (--entity->timer == 255)
        {
            if ((s16)entity->hp <= 0)
            {
                entity->state = BELMONT_STATE_DEFEAT;
                entity->stage = 0;
                entity->subState = 0;
                return;
            }
            if ((Entity_IsOffsetOutsideRoom(entity, 128, 0) && !entity->flipX)
                || (Entity_IsOffsetOutsideRoom(entity, -128, 0) && entity->flipX))
            {
                entity->state = BELMONT_STATE_DODGE;
                entity->stage = 0;
                entity->subState = 0;
                return;
            }
            entity->state = BELMONT_STATE_COMBAT;
            entity->stage = 0;
            entity->subState = 0;
            return;
        }
        break;
    }
    }
}

/* Steps of Belmont_UpdateDefeat. */
enum {
    BELMONT_DEFEAT_KNEEL = 0,
    BELMONT_DEFEAT_BLEED = 1,
    BELMONT_DEFEAT_WAIT = 2,
    BELMONT_DEFEAT_CREATE_SCENE = 3,
    BELMONT_DEFEAT_DONE = 4,
};

/**
 * @brief Defeat state (0xF0): play defeat animation, create scene entry 1 and
 * update completion flags/target tracking when the scene object finishes.
 */
void Belmont_UpdateDefeat(struct Entity *entity)
{
    switch (entity->subState)
    {
    case BELMONT_DEFEAT_KNEEL:
        if (entity->stage == 0)
        {
            if (entity->animScriptIndex != 13)
                Anim_StartIndexed(entity, 13, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->palette = entity->basePalette;
            entity->stage++;
        }
        if (entity->animDone)
        {
            entity->timer = 24;
            entity->subState += 2;
            entity->stage = 0;
        }
        Anim_Update(entity);
        break;
    case BELMONT_DEFEAT_BLEED:
        if (entity->timer & 1)
        {
            s32 offset = -0x40000;
            if (entity->flipX)
                offset = -offset;
            Effect_SpawnSpatterParticle(entity->posX.whole + offset, entity->posY.whole - 0x160000,
                0x8000, 0x8000, entity->spriteLayer - 1, 2);
        }
        if (--entity->timer == 255)
        {
            if (entity->animScriptIndex != 12)
                Anim_StartIndexed(entity, 12, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_NONE);
            entity->timer = 24;
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case BELMONT_DEFEAT_WAIT:
        if (--entity->timer == 255)
        {
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case BELMONT_DEFEAT_CREATE_SCENE:
        if (entity->stage == 0)
        {
            Belmont_CreateSceneObject(entity, 1);
            entity->stage++;
        }
        else
        {
            struct Entity *object = &gEwramData->entityData[entity->ext.belmontScene.objectIndex];
            if (object->updateFunc == 0)
            {
                GameFlag_Set(FLAG_JULIUS_BATTLE_STARTED);
                gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_JULIUS;
                entity->subState++;
                entity->stage = 0;
                gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
                Player_SetSelectedTarget(0);
                gEwramData->gameState.stateFlags |= STATE_JULIUS_ARENA;
                gEwramData->gameState.gameFlagsTail[GAME_FLAG_WORD(FLAG_JULIUS_ROOM_CLEARED) - 2] |= GAME_FLAG_BIT(FLAG_JULIUS_ROOM_CLEARED);
            }
            else if (object->state == BELMONT_SCENE_OBJECT_STATE_DONE)
            {
                gEwramData->gameState.stateFlags |= STATE_BOSS_DOOR_KEEPS_MUSIC;
                gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_JULIUS;
            }
        }
        break;
    case BELMONT_DEFEAT_DONE:
        if (entity->stage == 0)
            entity->stage++;
        break;
    }
}

/**
 * @brief Apply enemy damage, trigger the defeat reaction and reward drop
 * when reported, or count repeated hits toward a flashing stun reaction
 * while the powered flag is clear.
 */
void Belmont_OnHit(struct Entity *entity, s32 kind, u16 *hit)
{
    if (Enemy_TakeDamage(entity, kind, hit))
    {
        PlaySong(0x1E1);
        Music_SetCurrent(0x25);
        entity->state = BELMONT_STATE_HIT_REACTION;
        entity->stage = 0;
        entity->subState = 0;
        if ((s16)entity->hp <= 0)
            Enemy_DropRewards(entity);
    }
    else
    {
        u8 mask = entity->ext.belmont.flags & BELMONT_FLAG_POWERED;
        if (mask == 0 && hit[0] == 2)
        {
            if (entity->ext.belmont.hits > 2)
            {
                entity->ext.belmont.flash = 32;
                entity->ext.belmont.hits = mask;
                entity->state = BELMONT_STATE_HIT_REACTION;
                entity->stage = mask;
                entity->subState = mask;
                entity->attack = entity->ext.belmont.attackOff;
                if (RandomNumberGenerator() % 2 == 0)
                    PlaySong(0x1E3);
                else
                    PlaySong(0x1E2);
            }
            else
                entity->ext.belmont.hits++;
        }
    }
}

/**
 * @brief Create the powered-phase attached weapon with its own graphics
 * setup, owner slot links and stored damage 75. Start hidden/inert;
 * return 1 on success or 0 after entity/graphics failure cleanup.
 */
s32 Belmont_CreateAttachedWeapon(struct Entity *entity)
{
    void *palette = sJuliusPalette;
    void *sprite = sBelmontSpriteSheet;
    u8 *graphics = sBelmontWeaponGfx;
    struct Entity *weapon = Entity_CreateObject(BelmontAttachedWeapon_Update);
    if (!weapon)
        return 0;
    if (!Entity_LoadGraphics(weapon, graphics, palette, 1, sprite))
    {
        EntityDelete(weapon);
        return 0;
    }

    Anim_StartIndexed(weapon, 0, ANIM_MODE_SCRIPT, ANIM_FLAG_LOOP);
    Anim_Update(weapon);
    ENTITY_PARENT_INDEX(weapon) = ENTITY_INDEX(entity);
    entity->ext.belmontWeapon.index = ENTITY_INDEX(weapon);
    weapon->spriteLayer = entity->spriteLayer + 1;
    weapon->flipX = entity->flipX;
    weapon->posX.whole = entity->posX.whole;
    weapon->posY.whole = entity->posY.whole;
    weapon->scrollWithBg = 1;
    weapon->hidden = 1;
    weapon->attack = 75;
    weapon->enemyId = entity->enemyId;
    Entity_EnableBoxes(weapon, Enemy_OnContact, 0);
    return 1;
}

/**
 * @brief Create subweapon variant 0 through 3 with its selected update
 * callback, graphics palette, owner link and spawn offset. Return the entity or
 * NULL.
 */
struct Entity *Belmont_CreateSubweapon(struct Entity *entity, s32 kind)
{
    void *palette = sJuliusPalette;
    void *sprite = sBelmontSpriteSheet;
    u8 *graphics = sBelmontWeaponGfx;
    s32 slot = 1;
    EntityFunc update;
    struct Entity *weapon;
    switch (kind)
    {
    case 0:
        update = BelmontSubweapon0_Update;
        slot = 0;
        break;
    case 1:
        update = BelmontSubweapon1_Update;
        break;
    case 2:
        update = BelmontSubweapon2_Update;
        break;
    case 3:
        update = BelmontSubweapon3_Update;
        break;
    }
    weapon = Entity_CreateObject(update);
    if (!weapon)
        return NULL;
    if (!Entity_LoadGraphics(weapon, graphics, palette, slot, sprite))
    {
        EntityDelete(weapon);
        return NULL;
    }
    weapon->basePalette = kind;
    ENTITY_PARENT_INDEX(weapon) = ENTITY_INDEX(entity);
    weapon->spriteLayer = entity->spriteLayer - 1;
    weapon->flipX = entity->flipX;
    weapon->posX.whole = entity->posX.whole;
    weapon->posY.whole = entity->posY.whole;
    weapon->scrollWithBg = 1;
    weapon->animFrame = weapon->basePalette;
    weapon->hidden = 1;
    if (kind == 0 || kind == 2)
    {
        s32 offset = -16;
        if (weapon->flipX)
            offset = 16;
        weapon->posX.split.pixel += offset;
        weapon->posY.split.pixel -= 26;
    }
    else if (kind == 1)
    {
        s32 offset = -19;
        if (weapon->flipX)
            offset = 19;
        weapon->posX.split.pixel += offset;
        weapon->posY.split.pixel -= 6;
    }
    Entity_EnableBoxes(weapon, Enemy_OnContact, 0);
    weapon->hit.flags |= HIT_NO_DAMAGE;
    weapon->attack = 85;
    return weapon;
}

/* Belmont subweapon variant 0: rotating ballistic projectile. */
#define ANGLE(e) ((e)->hp)
#define STEP(e) (ENTITY_HALF_51A((e)))
/**
 * @brief Variant 0: allocate an affine slot, launch a rotating ballistic
 * projectile with afterimages and release the slot after leaving the screen.
 */
void BelmontSubweapon0_Update(struct Entity *entity)
{
    switch (entity->state)
    {
    case BELMONT_SUBWEAPON_STATE_INIT:
    {
        u16 affine = ObjAffine_Alloc(1);
        if ((s16)affine < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = affine;
        entity->affine = 1;
        STEP(entity) = 0xB00;
        if (!entity->flipX)
            STEP(entity) = -STEP(entity);
        BELMONT_SUBWEAPON_SPEED(entity) = (void *)0x16000;
        entity->velX.whole = Q16(1.375);
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(3.5);
        entity->accelY.whole = Q16(0.125);
        entity->hidden = 0;
        entity->state++;
        Afterimage_Create(entity, 48, 5, 2);
        Afterimage_Create(entity, 48, 3, 2);
        PlaySong(0x1EC);
        PlaySong(0xC5);
        break;
    }
    case BELMONT_SUBWEAPON_STATE_ACTIVE:
        EntityAccelerateAndMoveX(entity, 0x80000);
        EntityAccelerateAndMoveY(entity, 0x80000);
        break;
    case BELMONT_SUBWEAPON_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    ANGLE(entity) += STEP(entity);
    ObjAffine_Set((s16)ANGLE(entity), 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    if (EntityIsOutsideScreen(entity, 4))
    {
        entity->state = BELMONT_SUBWEAPON_STATE_DELETE;
        entity->hidden = 1;
    }
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Variant 1: rotate and accelerate horizontally with a trail, then
 * release the affine slot and remove after leaving the screen.
 */
void BelmontSubweapon1_Update(struct Entity *entity)
{
    switch (entity->state)
    {
    case BELMONT_SUBWEAPON_STATE_INIT:
    {
        s32 affine = ObjAffine_Alloc(1);
        if (affine < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = affine;
        entity->affine = 1;
        entity->posY.split.pixel -= 16;
        entity->velX.whole = Q16(3.25);
        entity->accelX.whole = -0x1000;
        if (!entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            entity->accelX.whole = -entity->accelX.whole;
        }
        entity->hidden = 0;
        entity->state++;
        PlaySong(0x1E5);
    }
    case BELMONT_SUBWEAPON_STATE_ACTIVE:
    {
        s32 speed;
        s32 acceleration;
        entity->posX.whole += entity->velX.whole;
        speed = entity->velX.whole;
        acceleration = entity->accelX.whole;
        if ((acceleration < 0 && speed > -0x80000) || (acceleration > 0 && speed < 0x80000))
            entity->velX.whole = speed + acceleration;
        if ((entity->timer++ & 1) != 0)
        {
            s32 x = 0x80000;
            s32 jitter;
            s32 y;
            struct Entity *trail;
            if (entity->velX.whole > 0)
                x = -x;
            jitter = ((RandomNumberGenerator() % 0x200000) >> 1) - 0x80000;
            y = entity->posY.whole - jitter;
            trail = Effect_CreateFromTable(entity->posX.whole + x, y, 0, 0, 4, 6);
            if (trail)
                trail->spriteLayer = entity->spriteLayer + 1;
        }
        STEP(entity) = 0x580;
        if (!entity->flipX)
            STEP(entity) = -STEP(entity);
        ANGLE(entity) += STEP(entity);
        ObjAffine_Set((s16)ANGLE(entity), 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        entity->ext.subweaponUnused.sum += entity->ext.subweaponUnused.step;
        if (EntityIsOutsideScreen(entity, 4))
            entity->state = BELMONT_SUBWEAPON_STATE_DELETE;
        break;
    }
    case BELMONT_SUBWEAPON_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Variant 2: throw along terrain, stop horizontal motion at walls and on
 * ground impact repeatedly create variant 3 until the countdown ends.
 */
void BelmontSubweapon2_Update(struct Entity *entity)
{
    switch (entity->state)
    {
    case BELMONT_SUBWEAPON_STATE_INIT:
    {
        BELMONT_SUBWEAPON_SPEED(entity) = (void *)0x24000;
        entity->velX.whole = Q16(2.25);
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(0.375);
        entity->accelY.whole = Q16(0.25);
        entity->hidden = 0;
        entity->state++;
        break;
    }
    case BELMONT_SUBWEAPON_STATE_ACTIVE:
    {
        s32 collision = Entity_Walk(entity, (s32)BELMONT_SUBWEAPON_SPEED(entity), sBelmontMoveProfile, 0);
        if (collision & 3)
            BELMONT_SUBWEAPON_SPEED(entity) = NULL;
        if (collision & 8)
            entity->state = BELMONT_SUBWEAPON_STATE_BURN;
        break;
    }
    case BELMONT_SUBWEAPON_STATE_DELETE:
        EntityDelete(entity);
        return;
    case BELMONT_SUBWEAPON_STATE_BURN:
        if (entity->subState == 0)
        {
            PlaySong(0x129);
            entity->hidden = 1;
            entity->timer = 60;
            entity->subState++;
        }
        if ((u8)((u32)entity->timer % 10) == 0)
            Belmont_CreateSubweapon(entity, 3);
        if (--entity->timer == 0xFF)
            entity->state = BELMONT_SUBWEAPON_STATE_DELETE;
        break;
    }
    if (EntityIsOutsideScreen(entity, 4))
    {
        entity->state = BELMONT_SUBWEAPON_STATE_DELETE;
        entity->hidden = 1;
    }
    Enemy_CheckHitPlayer(entity);
}
/**
 * @brief Variant 3: animate and move along terrain, stopping at walls;
 * remove when animation completes or outside the screen, otherwise
 * update hit boxes and check player contact.
 */
void BelmontSubweapon3_Update(struct Entity *entity)
{
    if (entity->state == BELMONT_SUBWEAPON_STATE_INIT)
    {
        Anim_StartIndexed(entity, 2, ANIM_MODE_SCRIPT, ANIM_FLAG_NONE);
        BELMONT_SUBWEAPON_SPEED(entity) = (void *)0x12000;
        entity->hidden = 0;
        entity->state++;
        PlaySong(0x91);
    }
    if (Entity_Walk(entity, (s32)BELMONT_SUBWEAPON_SPEED(entity), sBelmontMoveProfile, 0) & 3)
        BELMONT_SUBWEAPON_SPEED(entity) = NULL;
    if (entity->animDone || EntityIsOutsideScreen(entity, 4))
        EntityDelete(entity);
    else
    {
        Entity_AnimateWithBoxes(entity);
        entity->hit.flags |= HIT_NO_DAMAGE;
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Unreferenced: spawn the five fragments of sFragmentSpecs
 * (FragmentSet_Update) from the entity, counting them in its count.
 */
void Entity_SpawnFragmentSet(struct Entity *entity)
{
    s32 i;
    for (i = 0; i < 5; i++)
    {
        struct Entity *fragment = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, FragmentSet_Update);
        struct FragmentSpec *spec;
        s32 graphics;
        s32 slot;
        s32 x;
        if (!fragment)
            break;
        spec = &sFragmentSpecs[i];
        entity->ext.fragmentSet.count++;
        ENTITY_PARENT_INDEX(fragment) = ENTITY_INDEX(entity);
        fragment->spriteLayer = entity->spriteLayer;
        fragment->basePalette = entity->basePalette;
        fragment->flipX = entity->flipX;
        graphics = ObjGfx_LoadResource(sMandragoraGfx, 0);
        slot = ObjPalette_FindOrLoadVariant(sMandragoraPalette, 0);
        Sprite_Attach(fragment, sMandragoraSpriteSheet, graphics, slot);
        fragment->scrollWithBg = 1;
        fragment->drawFunc = Sprite_DrawEntity;
        fragment->posX.whole = entity->posX.whole;
        fragment->posY.whole = entity->posY.whole;
        x = spec->x;
        fragment->posY.split.pixel += spec->y;
        fragment->animFrame = spec->frame;
        fragment->velX.whole = spec->vx << 12;
        fragment->velY.whole = -(spec->vy << 12);
        fragment->timer = spec->timer;
        if (fragment->flipX)
        {
            fragment->velX.whole = -fragment->velX.whole;
            x = -x;
        }
        fragment->posX.split.pixel += x;
    }
}
/**
 * @brief Fall with gravity 0x3000; delete the fragment (and decrement the owner
 * count) off screen, below y 170 or when its timer ends.
 */
void FragmentSet_Update(struct Entity *entity)
{
    struct Entity *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    if (!Entity_IsInActiveArea(entity) || --entity->timer == 0xFF || (s16)entity->posY.split.pixel > 170)
    {
        owner->ext.fragmentSet.count--;
        entity->deleteRequested = 1;
    }
    else
    {
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += 0x3000;
    }
}
/**
 * @brief Entry state (3): select combat state BELMONT_STATE_COMBAT and reset its counters.
 */
void Belmont_EnterCombat(struct Entity *entity)
{
    entity->state = BELMONT_STATE_COMBAT;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Bestiary state (12): select animation 5 once, then update it.
 */
void Belmont_UpdateBestiaryPreview(struct Entity *entity)
{
    if (entity->subState == 0)
    {
        if (entity->animScriptIndex != 5)
            Anim_StartIndexed(entity, 5, ANIM_MODE_GFX_FRAME_0, ANIM_FLAG_LOOP);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Remain inert in state 0. Once the owner activates this entity,
 * show the weapon, animate with hit boxes and check player contact.
 */
void BelmontAttachedWeapon_Update(struct Entity *entity)
{
    if (entity->state != 0)
    {
        entity->hidden = 0;
        Entity_AnimateWithBoxes(entity);
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Update the effect animation or delete when it is done. Same as
 * ManticoreEffect_Update.
 */
void BelmontMovementEffect_Update(struct Entity *entity)
{
    if (entity->animDone)
        EntityDelete(entity);
    else
        Anim_Update(entity);
}

/**
 * @brief Carry slot of the solid table sBelmontWeaponSolidCallbacks that
 * Belmont_UpdatePoweredPhase registers for its weapon: signed horizontal speed
 * away from the player (at least 0x19000, from the player speed), 0x10000 in
 * animation 0.
 */
s32 BelmontWeaponSolid_GetCarryVelocity(struct Entity *entity)
{
    s32 speed;
    if (entity->animScriptIndex == 0)
        speed = 0x10000;
    else
    {
        s32 playerSpeed = gEwramData->playerState.player->velX.whole;
        if (playerSpeed < 0)
            playerSpeed = -playerSpeed;
        speed = playerSpeed + 0x1800;
        if (speed < 0x19000)
            speed = 0x19000;
    }
    if ((s16)gEwramData->playerState.player->posX.split.pixel > (s16)entity->posX.split.pixel)
        speed = -speed;
    return speed;
}
