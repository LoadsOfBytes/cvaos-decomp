/*
 * Kyoma Demon: update, create, lurk, attack, hits, drawing, graphics and death.
 */
#include "core.h"
#include "sound.h"
#include "graphics.h"
#include "entity_util.h"
#include "player_core.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "structs/entity_render_flags.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_inline.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/enemy_data.h"
#include "data/graphics.h"
#include "damage_numbers.h"
#include "hitbox.h"
#include "entity_hit.h"
#include "entity_motion.h"
#include "constants/songs.h"
#include "math_inline.h"

void KyomaDemon_UpdateLurk(struct EwramData_EntityData *);
void KyomaDemon_UpdateAttack(struct EwramData_EntityData *entity);
void KyomaDemon_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
u8 KyomaDemon_LoadGraphics(struct EwramData_EntityData *entity);
void KyomaDemon_UpdateDeath(struct EwramData_EntityData *entity);
void KyomaDemon_DamagePlayerOnContact(struct EwramData_EntityData *entity);

/* States of KyomaDemon (entity->state), named after the update function the dispatcher calls. */
enum {
    KYOMA_DEMON_STATE_LURK = 0,
    KYOMA_DEMON_STATE_ATTACK = 1,
    KYOMA_DEMON_STATE_DEATH = 2,
    KYOMA_DEMON_STATE_ANIM_ONLY = 3,
};

/* entity->subState of KyomaDemon_UpdateDeath */
enum {
    KYOMA_DEMON_DEATH_BLINK = 0,
    KYOMA_DEMON_DEATH_DONE = 1,
};

void EnemyKyomaDemonUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    u8 frame;
    if (entity->state != KYOMA_DEMON_STATE_DEATH)
    {
        if (Entity_IsNearScreen(entity))
            Player_TrackEntity(entity);
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != KYOMA_DEMON_STATE_DEATH && entity->ext.kyomaDemon.hidden == 0)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case KYOMA_DEMON_STATE_LURK:
        KyomaDemon_UpdateLurk(entity);
        break;
    case KYOMA_DEMON_STATE_ATTACK:
        KyomaDemon_UpdateAttack(entity);
        break;
    case KYOMA_DEMON_STATE_DEATH:
        KyomaDemon_UpdateDeath(entity);
        break;
    case KYOMA_DEMON_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    frame = entity->animFrame;
    Anim_Update(entity);
    if (frame != entity->animFrame)
        Entity_UpdateBoxes(entity);
    if (entity->state != KYOMA_DEMON_STATE_DEATH && entity->ext.kyomaDemon.hidden == 0)
        Hit_CheckWithPlayer(&result, entity);
    entity->ext.kyomaDemon.roomX = entity->posX.whole + background->xPos.whole;
    entity->ext.kyomaDemon.roomY = entity->posY.whole + background->yPos.whole;
}

void EnemyKyomaDemonCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    s32 random;
    if (!KyomaDemon_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 1, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = KYOMA_DEMON_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, KyomaDemon_DamagePlayerOnContact, KyomaDemon_OnHit);
    else
        Hit_Enable(entity, 8, KyomaDemon_DamagePlayerOnContact, KyomaDemon_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->spriteLayer = 29;
    entity->state = KYOMA_DEMON_STATE_LURK;
    entity->ext.kyomaDemon.hidden = 1;
    entity->scrollWithBg = 0;
    random = RandomNumberGenerator() % 32 + 32;
    entity->ext.kyomaDemon.lurkTimer = random;
    entity->ext.kyomaDemon.homeX = entity->posX.part16.integer + camera->xPos.part16.integer;
    entity->ext.kyomaDemon.homeY = entity->posY.part16.integer + camera->yPos.part16.integer;
    if (entity->spawnParam0 != 0)
    {
        entity->state = KYOMA_DEMON_STATE_DEATH;
        entity->subState = KYOMA_DEMON_DEATH_DONE;
        entity->hidden = 1;
    }
}

/* Entity that follows the player at a fixed offset (KyomaDemon_UpdateLurk). */

/* Byte 0x58 of an entity (offset 0x53C) viewed as plain u8 bitfields. */
struct EntityFlags58 {
    u8 low:6;
    u8 flipX:1;
    u8 flipY:1;
};

/* Steps of KyomaDemon_UpdateLurk. */
enum {
    KYOMA_DEMON_LURK_HIDDEN = 0,
    KYOMA_DEMON_LURK_BEHIND_PLAYER = 1,
};

/**
 * @brief Lurk state (KYOMA_DEMON_STATE_LURK): hide behind the scenery and wait (random timer
 * in lurkTimer), then appear near the target and start the attack (KYOMA_DEMON_STATE_ATTACK).
 */
void KyomaDemon_UpdateLurk(struct EwramData_EntityData *entity)
{
    struct EwramData *ew = gEwramData;
    struct BgLayerState *bg = &ew->bgInfo[1];
    s32 px;
    s32 x;
    s32 one;
    s16 *ppx;

    switch (entity->subState)
    {
    case KYOMA_DEMON_LURK_HIDDEN:
    {
        s32 playerFlags = ((u8 *)ew->playerState.player)[0x58] >> 6;
        struct EntityFlags58 *flags;

        one = 1;
        flags = (struct EntityFlags58 *)(ENTITY_RENDER_FLAGS_ADDRESS(entity));
        flags->flipX = ~playerFlags & one;
    }
        entity->posX.whole = ew->playerState.player->posX.whole + 0x100000;
        entity->posY.whole = ew->playerState.player->posY.whole;
        ppx = &entity->posX.part16.integer;
        px = *ppx + (s16)bg->xPos.part16.integer;
        x = entity->ext.kyomaDemon.homeX;
        if (px < x - 0x20 || px > x + 0x20)
        {
            /* FAKEMATCH: NOTE_INSN_LOOP_END after the barrier stops cse-follow-jumps
             * from carrying ew + 0x13110 across the range check into the block below. */
            do
            {
                entity->hidden = 1;
                return;
            } while (0);
        }
        entity->hidden = 0;
        if (ew->playerState.player->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE)
        {
            Anim_Start(entity, (struct AnimScript *)sKyomaDemonEmergeAnimScript, 0, 0);
            entity->subState = one;
            break;
        }
        if (entity->ext.kyomaDemon.lurkTimer <= 0)
        {
            entity->ext.kyomaDemon.lurkTimer = RandomNumberGenerator() % 64 + 64;
            px = *ppx + (s16)bg->xPos.part16.integer;
            x = entity->ext.kyomaDemon.homeX;
            if (px > x - 10 && px < x + 10)
            {
                entity->state = one;
                entity->subState = 0;
                break;
            }
        }
        else
        {
            entity->ext.kyomaDemon.lurkTimer--;
        }
        if (entity->posX.whole + bg->xPos.whole == entity->ext.kyomaDemon.roomX
            && entity->posY.whole + bg->yPos.whole == entity->ext.kyomaDemon.roomY)
        {
            if (entity->animScriptIndex)
                Anim_StartIndexed(entity, 0, 0, 1);
        }
        else if (entity->animScriptIndex != 1)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            Anim_Update(entity);
            entity->animTimer = 0x7F;
            Anim_Update(entity);
        }
        break;
    case KYOMA_DEMON_LURK_BEHIND_PLAYER:
        entity->flipX = IsNotFlippedX(ew->playerState.player);
        entity->posX.whole = ew->playerState.player->posX.whole + 0x100000;
        entity->posY.whole = ew->playerState.player->posY.whole;
        px = (s16)entity->posX.part16.integer + (s16)bg->xPos.part16.integer;
        x = entity->ext.kyomaDemon.homeX;
        if (px < x - 0x20 || px > x + 0x20)
            entity->hidden = 1;
        else
            entity->hidden = 0;
        if (!(gEwramData->playerState.player->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState = KYOMA_DEMON_LURK_HIDDEN;
        }
        break;
    }
}

/* Steps of KyomaDemon_UpdateAttack. */
enum {
    KYOMA_DEMON_ATTACK_START = 0,
    KYOMA_DEMON_ATTACK_SWING = 1,
    KYOMA_DEMON_ATTACK_FADE_OUT = 2,
};

/**
 * @brief A04B0 | Enemy sub-state (file 0x080A02AC): animation 2 facing the
 * player, layer 0x11, 16 px higher; song 0x85 on frame 4, then animation 3 and
 * 40 frames of blinking (Entity_GetVisibilityPattern); then back to KYOMA_DEMON_STATE_LURK
 * hidden behind (layer 0x1D) with a random 64..127 timer in lurkTimer and hidden
 * = 1.
 */
void KyomaDemon_UpdateAttack(struct EwramData_EntityData *entity)
{
    u32 r;

    switch (entity->subState)
    {
    case KYOMA_DEMON_ATTACK_START:
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->flipX = Entity_IsTargetRight(entity);
        entity->ext.kyomaDemon.hidden = 0;
        entity->scrollWithBg = 1;
        entity->subState++;
        entity->spriteLayer = 0x11;
        entity->posY.whole -= 0x100000;
        break;
    case KYOMA_DEMON_ATTACK_SWING:
        if (entity->animStep == 4 && entity->animTimer == 0)
            PlaySong(SE_SWING);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->subState++;
            entity->timer = 0x28;
        }
        break;
    case KYOMA_DEMON_ATTACK_FADE_OUT:
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
        {
            entity->state = KYOMA_DEMON_STATE_LURK;
            entity->subState = 0;
            entity->scrollWithBg = 0;
            entity->hidden = 0;
            r = (RandomNumberGenerator() & 0x3F) + 0x40;
            entity->ext.kyomaDemon.lurkTimer = r;
            entity->ext.kyomaDemon.hidden = 1;
            entity->spriteLayer = 0x1D;
        }
        break;
    }
}

void KyomaDemon_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity, attacker, hit, damage);
    entity->hitFlashTimer = 8;
    entity->hp = Hp_Subtract(entity->hp, damage);
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x72);
        Anim_Start(entity, (struct AnimScript *)sKyomaDemonHitAnimScript, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x3C;
        entity->state = KYOMA_DEMON_STATE_DEATH;
        entity->subState = 0;
    }
}

/* Draw the player inside this effect's horizontal window, with a temporary
 * position, priority and facing, then restore the saved player state. */
void KyomaDemon_Draw(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram = gEwramData;
    struct BgLayerState *bg = &ewram->bgInfo[1];
    struct EwramData_EntityData *player = ewram->playerState.player;
    if (entity->state == KYOMA_DEMON_STATE_DEATH)
    {
        s32 center = entity->ext.kyomaDemon.homeX;
        s32 x, b_, screenX;
        ewram = gEwramData;
        x = ewram->playerState.player->posX.whole;
        b_ = bg->xPos.whole + 0x80000;
        screenX = (x + b_) >> 16;
        if (screenX > (s16)center - 32 && screenX < (s16)center + 32)
        {
            s32 oldX = player->posX.whole;
            s32 oldY = player->posY.whole;
            s32 oldPriority = player->spriteLayer;
            s32 oldFlip = player->flipX;
            u8 old2 = player->drawSkipCounter;
            u8 old3 = player->drawSkip;
            player->posX.whole = x + 0x80000;
            player->posY.whole = ewram->playerState.player->posY.whole;
            player->spriteLayer = 29;
            if (gEwramData->playerStatus.currentCharacter == 1)
                player->flipX ^= 1;
            Player_DrawWithOffset(player);
            player->posX.whole = oldX;
            player->posY.whole = oldY;
            player->spriteLayer = oldPriority;
            player->flipX = oldFlip;
            player->drawSkipCounter = old2;
            player->drawSkip = old3;
        }
        Sprite_DrawEntity(entity);
    }
    else
        Sprite_DrawEntity(entity);
}

/**
 * @brief A0744 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 KyomaDemon_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sKyomaDemonGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sKyomaDemonPalette, 0);
    Sprite_Attach(entity, sKyomaDemonSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = KyomaDemon_Draw;
    return 1;
}

/**
 * @brief A0790 | Substate 0: blink while the timer runs, then
 * advance the substate.
 */
void KyomaDemon_UpdateDeath(struct EwramData_EntityData *entity)
{
    if (entity->subState == KYOMA_DEMON_DEATH_BLINK)
    {
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            entity->subState++;
    }
}

/**
 * @brief A07D0 | Same as Enemy_DamagePlayerOnContact.
 */
void KyomaDemon_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
