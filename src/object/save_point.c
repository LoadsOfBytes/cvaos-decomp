/*
 * Save point (room object 0x1C): prompt (HBlank fade, markers), create, update, animation parts,
 * orbit lights and sparkles; room objects 0x1D-0x1E.
 */
#include "save_point.h"
#include "core.h"
#include "save_point_entity.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "structs/entity_render_flags.h"
#include "bg_and_collision.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "data/graphics.h"
#include "entity_common.h"
#include "sound.h"
#include "player_core.h"
#include "gameplay.h"
#include "bg_effects.h"
#include "map_flags.h"
#include "save_data.h"
#include "enemy_common.h"
#include "hitbox.h"
#include "text12.h"
#include "entity_motion.h"
#include "constants/songs.h"
#include "math_inline.h"

void SavePoint_UpdateAnimPart(struct EwramData_EntityData *);

struct PartInit {
    s32 anim;
    s32 palette;
    EntityFunc update;
    s32 layer;
};

void SavePoint_UpdateOrbitLight(struct EwramData_EntityData *);
void SaveSparkle_SpawnAround(struct EwramData_EntityData *entity, u16 width, u16 height);
void SaveSparkle_Draw(struct EwramData_EntityData *entity);
void SaveSparkle_Update(struct EwramData_EntityData *entity);
void SaveSparkle_Create(s32 x, s32 y, s32 accelX, s32 accelY, s32 phase, u8 palette, struct EwramData_EntityData *entity);

/* States of SaveSparkle (entity->state). */
enum {
    SAVE_SPARKLE_STATE_INIT = 0,
    SAVE_SPARKLE_STATE_FLY = 1,
    SAVE_SPARKLE_STATE_RISE = 2,
};

/* States of SaveAnimPart (entity->state). */
enum {
    SAVE_ANIM_PART_STATE_WAIT = 0,
    SAVE_ANIM_PART_STATE_START = 1,
    SAVE_ANIM_PART_STATE_RUN = 2,
};

/* States of SavePoint (entity->state). */
enum {
    SAVE_POINT_STATE_WAIT_FOR_PLAYER = 0,
    SAVE_POINT_STATE_SHOW_PROMPT = 1,
    SAVE_POINT_STATE_PROMPT = 2,
    SAVE_POINT_STATE_CLOSE_PROMPT = 3,
    SAVE_POINT_STATE_START_LOAD_EFFECT = 10,
    SAVE_POINT_STATE_LOAD_LIGHTS = 11,
    SAVE_POINT_STATE_LOAD_FADE_OUT = 12,
    SAVE_POINT_STATE_LOAD_FADE_IN = 13,
    SAVE_POINT_STATE_START_SAVE_EFFECT = 20,
    SAVE_POINT_STATE_SAVE_LIGHTS = 21,
    SAVE_POINT_STATE_DELETE = 99,
};

/**
 * @brief Unreferenced variant of SavePoint_ShowSavePrompt drawing at row 0x15
 * with a highlighted second text.
 */
void SavePoint_ShowSavePromptLow(void)
{
    s32 y = 0x15;
    s32 i;
    s16 *buf;
    s16 *first;
    s32 j;

    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
    Text_SetBackgroundColor(3);
    Text12_SetRegion(0, 0, 0x29, 2);
    Text12_ClearRegion();
    Text12_SetCursor(0, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34A), 0);
    Text_SetBackgroundColor(0xD);
    Text12_SetCursor(0x10, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34B), 0);
    Text_SetBackgroundColor(3);
    Text12_SetCursor(0x18, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34D), 0);
    Text_SetBackgroundColor(3);

    first = (s16 *)gEwramData->sharedScratchBuffer;
    for (j = 0; j <= 4; j++)
        *first++ = (j + 0xAC) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0xE + ((y + 2) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xCC) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0xE + ((y + 3) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xB2) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 2) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xD2) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 3) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 23; i++)
        *buf++ = (i + 0xA0) | (s16)0xE200;
    DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + (y << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 23; i++)
        *buf++ = (i + 0xC0) | (s16)0xE200;
    DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + ((y + 1) << 6)));
}

static inline u32 *BgMapTilePtr(u32 rowBytes, u32 colAddr)
{
    return (u32 *)(rowBytes + colAddr);
}

/**
 * @brief Print the save prompt texts 0x34A/0x34B/0x34D on BG0 and draw the
 * prompt frame tiles (row 5).
 */
void SavePoint_ShowSavePrompt(void)
{
    s32 y = 5;
    s32 colOffset = 0x14;
    s32 i;
    s16 *buf;

    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
    Text_SetBackgroundColor(0);
    Text12_SetRegion(0, 0, 0x29, 2);
    Text12_ClearRegion();
    Text12_SetCursor(0, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34A), 0);
    Text12_SetCursor(0x10, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34B), 0);
    Text12_SetCursor(0x18, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34D), 0);

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xAC) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x10 + ((y + 3) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xCC) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x10 + ((y + 4) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xB2) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 3) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 4; i++)
        *buf++ = (i + 0xD2) | (s16)0xE200;
    DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 4) << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 23; i++)
        *buf++ = (i + 0xA0) | (s16)0xE200;
    DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
        (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + (y << 6)));

    buf = (s16 *)gEwramData->sharedScratchBuffer;
    for (i = 0; i <= 23; i++)
        *buf++ = (i + 0xC0) | (s16)0xE200;
    DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
        BgMapTilePtr((y + 1) << 6, BG_SCREEN_ADDR_INT(28) + colOffset));
}

/**
 * @brief Unreferenced: fill the back H-blank buffer: lines 0..0x23 with 6,
 * 0x24..0x2F with 0x7C + offset, 0x30..0x4F - offset with 0, the rest up to
 * 0x4F with 0x6C + offset, then a 0 terminator, and request the start.
 */
void SavePoint_FillPromptHBlankBuffer(s32 offset)
{
    s32 base = 0xAC;
    s16 *dst = gEwramData->hBlankEffect.hBlankBuffer[1 - gEwramData->hBlankEffect.currentBuffer];
    s32 i;
    s32 gapEnd;

    for (i = 0; i <= 0x23; i++)
        *dst++ = 6;
    for (i = 0; i <= 0xB; i++)
        *dst++ = (s16)(base - 0x30) + offset;
    i = 0x30;
    gapEnd = 0x50 - offset;
    for (; i < gapEnd; i++)
        *dst++ = 0;
    for (; i <= 0x4F; i++)
        *dst++ = (s16)(base - 0x40) + offset;
    *dst = 0;
    gEwramData->hBlankEffect.requestStart = 1;
}

/**
 * @brief Draw the prompt sprite parts at fixed screen positions; frames
 * 0x16/0x17 and 0x19/0x18 follow the yes/no choice yesSelected of the save
 * point in slot ENTITY_PARENT_INDEX.
 */
void SavePoint_DrawPromptMarkers(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *prompt = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    if (prompt != NULL)
    {
        entity->posX.part16.integer = 0x48;
        entity->posY.part16.integer = 0x26;
        entity->animFrame = 0x15;
        Sprite_Draw(entity);
        entity->posX.part16.integer = 0x39;
        entity->posY.part16.integer = 0x3E;
        if (prompt->ext.savePoint.yesSelected)
            entity->animFrame = 0x16;
        else
            entity->animFrame = 0x17;
        Sprite_Draw(entity);
        entity->posX.part16.integer = 0x99;
        if (prompt->ext.savePoint.yesSelected)
            entity->animFrame = 0x19;
        else
            entity->animFrame = 0x18;
        Sprite_Draw(entity);
    }
}

/* Steps of SavePoint_StepPromptFade. */
enum {
    SAVE_POINT_PROMPT_STATE_SHOW = 0,
    SAVE_POINT_PROMPT_STATE_HIDE = 1,
};

/* Steps of SavePoint_StepPromptFade. */
enum {
    SAVE_POINT_PROMPT_START = 0,
    SAVE_POINT_PROMPT_FADE = 1,
    SAVE_POINT_PROMPT_DONE = 2,
};

/**
 * @brief Unreferenced fade step next to the save point code: fade the sprite in
 * (SAVE_POINT_STATE_WAIT_FOR_PLAYER, loading save point palette row 5) or out (SAVE_POINT_STATE_SHOW_PROMPT, restoring
 * the shared row) in 0x2000 steps of fade; return 1 when finished.
 */
s32 SavePoint_StepPromptFade(struct EwramData_EntityData *entity)
{
    s32 done = 0;
    switch (entity->state)
    {
    case SAVE_POINT_PROMPT_STATE_SHOW:
        switch (entity->subState)
        {
        case SAVE_POINT_PROMPT_START:
            entity->hidden = 0;
            entity->ext.savePointPrompt.fade = 0;
            ObjPalette_LoadRange(sSaveWarpRoomPalette, 5, 1, 14);
            entity->subState++;
            break;
        case SAVE_POINT_PROMPT_FADE:
            entity->ext.savePointPrompt.fade += 0x2000;
            if (entity->ext.savePointPrompt.fade > 0xFFFF)
            {
                entity->ext.savePointPrompt.fade = 0x10000;
                entity->subState++;
            }
            break;
        case SAVE_POINT_PROMPT_DONE:
            done = 1;
            break;
        }
        break;
    case SAVE_POINT_PROMPT_STATE_HIDE:
        switch (entity->subState)
        {
        case SAVE_POINT_PROMPT_START:
            entity->hidden = 0;
            entity->ext.savePointPrompt.fade = 0x10000;
            entity->subState++;
            break;
        case SAVE_POINT_PROMPT_FADE:
            entity->ext.savePointPrompt.fade -= 0x2000;
            if (entity->ext.savePointPrompt.fade <= 0)
            {
                entity->ext.savePointPrompt.fade = 0;
                entity->subState++;
                ObjPalette_LoadRange(sSavePointPalette, 14, 1, 14);
            }
            break;
        case SAVE_POINT_PROMPT_DONE:
            entity->hidden = 1;
            done = 1;
            break;
        }
        break;
    }
    return done;
}

/**
 * @brief 5464C | Object 0x1C init: Hud_CloseMessageWindow,
 * Text_SetTileBuffer(VRAM 0x06005000), graphics sSaveWarpRoomGfx (ObjGfx_Find
 * or newly loaded, deleted when neither works) in graphics, palette
 * sSaveWarpRoomPalette to slot 10 (frameBase), affine slot in affine with scale
 * scale, screen position (0x78, 0x50), layer 0x11, Entity_SnapToGround /
 * SavePoint_SpawnAnimParts; plus a helper entity (layer 3, hidden, drawn by
 * SavePoint_DrawPromptMarkers with sprite sSaveWarpRoomSpriteSheet) whose
 * ENTITY_INDEX is kept in byte 1 of hp (SAVE_POINT_MARKERS_INDEX).
 */
void SavePointCreate(struct EwramData_EntityData *entity)
{
    u8 *gfx = sSaveWarpRoomGfx;
    u8 *pal = sSaveWarpRoomPalette;
    s32 graphics;
    struct EwramData_EntityData *child;

    Hud_CloseMessageWindow();
    Text_SetTileBuffer((void *)(VRAM_BASE + 0x5000));
    graphics = ObjGfx_Find(gfx);
    if (graphics < 0 && (graphics = ObjGfx_LoadResource(gfx, 0)) < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.savePoint.graphics = graphics;
    ObjPalette_LoadRange(pal, 0, 4, 10);
    entity->ext.savePoint.frameBase = 10;
    entity->ext.savePoint.affine = ObjAffine_Alloc(1);
    entity->affineIndex = entity->ext.savePoint.affine;
    ObjAffine_Set(0, entity->ext.savePoint.scale, entity->ext.savePoint.scale, 0, 0, entity->ext.savePoint.affine);
    entity->posX.part16.integer = 0x78;
    entity->posY.part16.integer = 0x50;
    entity->spriteLayer = 0x11;
    Entity_SnapToGround(entity);
    SavePoint_SpawnAnimParts(entity);
    child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
    if (child != NULL)
    {
        child->hidden = 1;
        child->spriteLayer = 3;
        SAVE_POINT_MARKERS_INDEX(entity) = ENTITY_INDEX(child);
        ENTITY_PARENT_INDEX(child) = ENTITY_INDEX(entity);
        child->drawFunc = SavePoint_DrawPromptMarkers;
        child->updateFunc = EntityUpdateNothing;
        Sprite_Attach(child, sSaveWarpRoomSpriteSheet, entity->ext.savePoint.graphics, 0xE);
    }
}

#define OWNER(e) (&(*ew)->entityData[ENTITY_BYTE_519((e))])

/* Steps of SavePointUpdate. */
enum {
    SAVE_POINT_GLOW_WAIT = 0,
    SAVE_POINT_GLOW_START = 1,
    SAVE_POINT_GLOW_BRIGHTEN = 2,
    SAVE_POINT_GLOW_DIM = 3,
    SAVE_POINT_GLOW_FINISH = 4,
};

/* Save point / save room object 0x1C. Bg_SetControlIfLevelAllows is declared
 * (math_anim.h) with an s32 third parameter: the original caller passes 0x10 - x
 * without narrowing it to u16. */
void SavePointUpdate(struct EwramData_EntityData *entity)
{
    u16 held = gEwramData->inputData.heldInput;
    u16 pressed = gEwramData->inputData.newInput;
    u8 state = entity->state;
    struct EwramData **ew = &gEwramData;

    switch (state)
    {
    case SAVE_POINT_STATE_WAIT_FOR_PLAYER:
    {
        u8 sub = entity->subState;
        s32 r;
        if (sub == 0)
        {
            if ((pressed & KEY_UP) && Entity_IsInRect((*ew)->playerState.player, 0x68, 0x80, 0x20, 0x37))
            {
                entity->subState++;
                entity->timer = sub;
                break;
            }
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            break;
        }

        r = Player_IsBusy();
        if (r == 0)
        {
            PlaySong(SE_MENU_SELECT);
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            RedSoul_CancelAll();
            gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
            SavePoint_ShowSavePrompt();
            Player_RestoreHPAndMP();
            gEwramData->startPauseEnabled = 0;
            entity->ext.savePoint.yesSelected = 1;
            entity->subState = r;
            entity->state++;
            break;
        }
        if (entity->timer == 3)
            entity->subState = SAVE_POINT_GLOW_WAIT;
        break;
    }
    case SAVE_POINT_STATE_SHOW_PROMPT:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSaveWarpRoomPalette, 4, 1, 0xE);
        owner->hidden = 0;
        entity->state++;
        break;
    }
    case SAVE_POINT_STATE_PROMPT:
    {
        s32 ab = pressed & 3;
        if (ab)
        {
            if ((held & 1) && entity->ext.savePoint.yesSelected)
            {
                struct EwramData *base = *ew;
                SaveData_StorePlayerPosition(&base->gameState);
                SaveData_UpdateSlotSummary(&base->gameState);
                if (!SaveData_SaveSlotToSram(base->gameState.currentSaveSlot))
                {
                    struct EwramData_EntityData *owner;
                    Text_SetDefaultColors();
                    entity->timer = 0;
                    entity->state = SAVE_POINT_STATE_START_SAVE_EFFECT;
                    entity->ext.savePoint.flags |= SAVE_POINT_FLAG_SAVED;
                    PlaySong(SE_MENU_SELECT);
                    owner = OWNER(entity);
                    ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
                    owner->hidden = 1;
                    Text12_ClearRegion();
                    break;
                }
                else
                {
                    struct EwramData_EntityData *owner;
                    PlaySong(SE_MENU_DENIED);
                    owner = OWNER(entity);
                    ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
                    owner->hidden = 1;
                    Text12_ClearRegion();
                    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
                    Text_SetBackgroundColor(2);
                    (*ew)->startPauseEnabled = 1;
                    entity->timer = 0;
                    entity->state = SAVE_POINT_STATE_WAIT_FOR_PLAYER;
                    break;
                }
            }
            PlaySong(SE_MENU_BACK);
            entity->state++;
            break;
        }
        if ((held & KEY_RIGHT) && entity->ext.savePoint.yesSelected)
        {
            PlaySong(SE_MENU_CURSOR);
            entity->ext.savePoint.yesSelected = ab;
            break;
        }
        if (!(held & KEY_LEFT))
            break;
        if (entity->ext.savePoint.yesSelected)
            break;
        PlaySong(SE_MENU_CURSOR);
        entity->ext.savePoint.yesSelected = 1;
        break;
    }
    case SAVE_POINT_STATE_CLOSE_PROMPT:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
        owner->hidden = 1;
        Text12_ClearRegion();
    }
        (*ew)->startPauseEnabled = 1;
        entity->timer = 0;
        entity->state = SAVE_POINT_STATE_WAIT_FOR_PLAYER;
        break;
    case SAVE_POINT_STATE_LOAD_LIGHTS:
    {
        if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 0)
        {
            if (SAVE_POINT_LIGHTS_OUT_DONE(entity) == 0)
            {
                entity->ext.savePoint.scale += 0x800;
                if (entity->ext.savePoint.scale > 0xFFFF)
                    entity->ext.savePoint.scale = 0x10000;
                break;
            }
            entity->ext.savePoint.scale -= 0xCC;
            if (entity->ext.savePoint.scale <= 0)
                entity->ext.savePoint.scale = 0;
            break;
        }
        Bg_SetControlIfLevelAllows(3, 0x50, 0x3FBF);
        Bg_SetControlIfLevelAllows(3, 0x54, 0);
        entity->timer = 0;
        entity->state++;
        break;
    }
    case SAVE_POINT_STATE_LOAD_FADE_OUT:
        Bg_SetControlIfLevelAllows(3, 0x54, entity->timer >> 2);
        if (entity->timer > 0x3F)
        {
            entity->hidden = 1;
            entity->timer = 0;
            entity->state++;
        }
        break;
        entity->timer = 0;
        entity->state++;
        break;
    case SAVE_POINT_STATE_LOAD_FADE_IN:
        Bg_SetControlIfLevelAllows(3, 0x54, 0x10 - entity->timer);
        if (entity->timer <= 0xF)
            break;
        gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        entity->state = SAVE_POINT_STATE_DELETE;
        break;
    case SAVE_POINT_STATE_START_LOAD_EFFECT:
    case SAVE_POINT_STATE_START_SAVE_EFFECT:
        if (SAVE_POINT_SAVE_DONE(entity) != 1)
            break;
        SavePoint_SpawnOrbitLights(entity);
        BgPalette_LoadRange(sSavePointBgResource + 0x378, 0xC, 2, 2);
        entity->state++;
        PlaySong(0xF6);
        break;
    case SAVE_POINT_STATE_SAVE_LIGHTS:
    {
        if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 0)
        {
            if (SAVE_POINT_LIGHTS_OUT_DONE(entity) == 0)
            {
                entity->ext.savePoint.scale += 0x800;
                if (entity->ext.savePoint.scale > 0xFFFF)
                    entity->ext.savePoint.scale = 0x10000;
                if (entity->subState == SAVE_POINT_GLOW_WAIT)
                {
                    entity->subState = SAVE_POINT_GLOW_START;
                    entity->timer = 0;
                }
            }
            else
            {
                entity->ext.savePoint.scale -= 0xCC;
                if (entity->ext.savePoint.scale <= 0)
                    entity->ext.savePoint.scale = 0;
            }
        }
        switch (entity->subState)
        {
        case SAVE_POINT_GLOW_WAIT:
            break;
        case SAVE_POINT_GLOW_START:
            if (entity->timer == 0xE)
            {
                Bg_SetControlIfLevelAllows(3, 0x50, 0x3FBF);
                Bg_SetControlIfLevelAllows(3, 0x54, 0);
                entity->timer = 0;
                entity->subState++;
            }
        case SAVE_POINT_GLOW_BRIGHTEN:
            Bg_SetControlIfLevelAllows(3, 0x54, entity->timer >> 1);
            if (entity->timer > 0x1F)
            {
                Bg_SetControlIfLevelAllows(3, 0x54, 0x10);
                entity->subState++;
                entity->timer = 0;
            }
            break;
        case SAVE_POINT_GLOW_DIM:
            Bg_SetControlIfLevelAllows(3, 0x54, 0x10 - (entity->timer >> 3));
            if (entity->timer > 0x3F)
                entity->subState++;
            break;
        case SAVE_POINT_GLOW_FINISH:
            if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 1)
            {
                (*ew)->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
                Bg_SetControlIfLevelAllows(3, 0x54, 0);
                entity->timer = 0;
                entity->subState = 0;
                entity->state = SAVE_POINT_STATE_DELETE;
            }
            break;
        }
        break;
    }
    case SAVE_POINT_STATE_DELETE:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
        owner->hidden = 1;
        Text12_ClearRegion();
        entity->deleteRequested = 1;
        (*ew)->startPauseEnabled = 1;
        break;
    }
    }

    if (entity->state != SAVE_POINT_STATE_WAIT_FOR_PLAYER)
        SetPlayerInput(1, 0x40);
    ObjAffine_Set(0, entity->ext.savePoint.scale, entity->ext.savePoint.scale, 0, 0, entity->ext.savePoint.affine);
    entity->timer++;
    if ((u8)(entity->timer % 3) == 0 && SAVE_POINT_SAVE_DONE(entity) != 1)
    {
        u8 *blink = &SAVE_POINT_BLINK(entity);
        *blink = 1 - *blink;
        if (*blink)
            BgPalette_LoadRange(sSavePointBgResource + 0x378, 0xA, 2, 2);
        else
            BgPalette_LoadRange(sSavePointBgResource + 0x378, 2, 2, 2);
    }
}

/**
 * @brief Spawn the save point part sprites 0 and 3 of the four-entry part
 * table (update SavePoint_UpdateAnimPart) at the parent position.
 * Return 1 when at least one part was created.
 */
s32 SavePoint_SpawnAnimParts(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *entity;
    s32 created = 0;
    s32 i;
    struct PartInit parts[4] = {
        { 0, parent->ext.savePoint.frameBase + 2, SavePoint_UpdateAnimPart, 0x13 },
        { 2, parent->ext.savePoint.frameBase + 3, SavePoint_UpdateAnimPart, 0x14 },
        { 7, parent->ext.savePoint.frameBase + 3, SavePoint_UpdateAnimPart, 0x14 },
        { 4, parent->ext.savePoint.frameBase + 1, SavePoint_UpdateAnimPart, 0x14 },
    };

    for (i = 0; i <= 3; i++)
    {
        if (i >= 1 && i <= 2)
            continue;
        entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
        if (entity == NULL)
            continue;
        entity->posX.whole = parent->posX.whole;
        entity->posY.whole = parent->posY.whole;
        if (parts[i].anim == 2 || parts[i].anim == 7)
        {
            entity->posY.part16.integer -= 0x9F;
            if (parts[i].anim == 2)
                entity->posX.part16.integer -= 0x30;
            else
                entity->posX.part16.integer += 0x30;
        }
        entity->scrollWithBg = 1;
        entity->drawFunc = Sprite_DrawEntity;
        Sprite_Attach(entity, sSaveWarpRoomSpriteSheet, parent->ext.savePoint.graphics, parts[i].palette);
        Anim_StartIndexed(entity, parts[i].anim, 0, 1);
        Anim_Update(entity);
        entity->spriteLayer = parts[i].layer;
        entity->updateFunc = parts[i].update;
        entity->ext.savePointPart.owner = parent;
        entity->timer = 4;
        created = 1;
    }
    return created;
}

static inline void AssignPalette(struct EwramData_EntityData *e, struct EwramData_EntityData *owner)
{
    e->affineIndex = owner->ext.savePoint.affine;
}
/**
 * @brief After a successful save, spawn eight lights (update
 * SavePoint_UpdateOrbitLight) around the save point. Return 1 when any
 * was created.
 */
s32 SavePoint_SpawnOrbitLights(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *entity;
    s32 created = 0;
    struct PartInit parts[1] = {
        { 2, parent->ext.savePoint.frameBase + 3, SavePoint_UpdateOrbitLight, 0x11 },
    };
    s32 i;
    s32 j;

    j = 0;
    for (i = 0; i <= 7; i++)
    {
        entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
        if (entity == NULL)
            continue;
        entity->posX.whole = parent->posX.whole;
        entity->posY.whole = parent->posY.whole;
        entity->scrollWithBg = 1;
        entity->drawFunc = Sprite_DrawEntity;
        Sprite_Attach(entity, sSaveWarpRoomSpriteSheet, parent->ext.savePoint.graphics, parts[j].palette);
        Anim_StartIndexed(entity, parts[j].anim, 0, 1);
        entity->spriteLayer = parts[j].layer;
        entity->updateFunc = parts[j].update;
        entity->ext.savePointPart.owner = parent;
        entity->ext.savePointLight.index = i;
        entity->ext.savePointLight.radius.whole = 0x80000;
        entity->ext.savePointLight.phase = 0;
        SAVE_POINT_LIGHT_SPIN(entity) = 0;
        entity->state = 0;
        entity->timer = 2;
        AssignPalette(entity, parent);
        entity->affine = 1;
        created = 1;
    }
    return created;
}

/* Animation-driven completion and request flags for the object 0x1C effect. */
struct EffectOwnerState {
    u8 pad[0x24];
    u16 flags;
    u8 pad26[10];
    u8 done, request;
};
/**
 * @brief Wait for owner flag 2, play the next animation, request the owner at
 * animation step 2 and delete itself when done.
 */
void SavePoint_UpdateAnimPart(struct EwramData_EntityData *entity)
{
    struct EffectOwnerState *owner = (struct EffectOwnerState *)entity->ext.savePointPart.owner;
    switch (entity->state)
    {
    case SAVE_ANIM_PART_STATE_WAIT:
        if (owner->flags & 2)
            entity->state = SAVE_ANIM_PART_STATE_START;
        break;
    case SAVE_ANIM_PART_STATE_START:
        switch (entity->animScriptIndex)
        {
        case 0:
            Anim_StartIndexed(entity, 1, 0, 1);
            break;
        case 4:
            Anim_StartIndexed(entity, 5, 0, 1);
            break;
        }
        entity->state++;
        break;
    case SAVE_ANIM_PART_STATE_RUN:
        switch (entity->animScriptIndex)
        {
        case 2:
        case 7:
            if (owner->done == 1)
                entity->deleteRequested = 1;
            break;
        case 1:
        case 5:
            if (entity->animStep == 2)
                owner->request = 1;
            else if (entity->animDone)
            {
                if (--entity->timer == 0)
                {
                    entity->deleteRequested = 1;
                    owner->done = 1;
                }
            }
            break;
        }
        break;
    }
    Anim_Update(entity);
}

/* Steps of SavePoint_UpdateOrbitLight. */
enum {
    SAVE_POINT_LIGHT_STATE_GATHER = 0,
    SAVE_POINT_LIGHT_STATE_ORBIT = 1,
};

/**
 * @brief Spiral outwards, then orbit inwards onto the player; tell the owner
 * (SAVE_POINT_LIGHTS_OUT_DONE, SAVE_POINT_LIGHTS_IN_DONE) when each phase
 * ends. Emits sparkles.
 */
void SavePoint_UpdateOrbitLight(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner;
    s32 state;
    s32 s;
    s32 c;
    s32 r;
    u32 step;
    s32 rad;

    owner = entity->ext.savePointPart.owner;
    state = entity->state;
    switch (state)
    {
    case SAVE_POINT_LIGHT_STATE_GATHER:
        s = Sin(entity->ext.savePointLight.index << 13);
        c = Cos((entity->ext.savePointLight.index << 13));
        rad = entity->ext.savePointLight.radius.whole;
        r = rad >> 16;
        s *= r;
        c *= r;
        entity->posY.whole = s + 0x500000;
        entity->posX.whole = c + 0x760000;
        if ((u32)entity->ext.savePointLight.phase <= 0x1DFFFF)
            step = (u32)entity->ext.savePointLight.phase >> 16;
        else
            step = ((u32)entity->ext.savePointLight.phase >> 16) * 3;
        entity->ext.savePointLight.radius.whole = rad + (step << 13);
        entity->ext.savePointLight.phase += 0x10000;
        SAVE_POINT_LIGHT_SPIN(entity) += 0x800;
        if (*(vs32 *)&entity->ext.savePointLight.radius.whole > 0xFFFFFF)
        {
            entity->state++;
            entity->timer = 2;
            entity->spriteLayer = 9;
            entity->ext.savePointLight.radius.whole = 0x1000000;
            SAVE_POINT_LIGHTS_OUT_DONE(owner) = 1;
            entity->ext.savePointLight.phase = 0;
        }
        break;
    case SAVE_POINT_LIGHT_STATE_ORBIT:
        s = Sin((entity->ext.savePointLight.index << 13) + entity->ext.savePointLight.phase);
        c = Sin((entity->ext.savePointLight.index << 13) + ANGLE_90 + entity->ext.savePointLight.phase);
        r = entity->ext.savePointLight.radius.part16.integer;
        s *= r;
        c *= r;
        entity->posX.whole = c + 0x780000;
        entity->posY.whole = s + 0x500000;
        entity->posX.whole += (Target_GetPixelX(entity) << 16) - owner->posX.whole;
        entity->posY.whole = entity->posY.whole + ((Target_GetPixelY(entity) << 16) - owner->posY.whole) + 0x200000;
        entity->ext.savePointLight.radius.whole -= 0x30000;
        entity->ext.savePointLight.phase += 0x200;
        if (entity->ext.savePointLight.radius.whole <= 0)
        {
            SAVE_POINT_LIGHTS_IN_DONE(entity->ext.savePointPart.owner) = state;
            entity->deleteRequested = 1;
        }
        break;
    }
    if ((++entity->timer & 3) == 0)
        SaveSparkle_SpawnAround(entity, 0x10, 0x10);
    Anim_Update(entity);
}

/* The entity that spawned the sparkle, stored as a word. */
#define SPARKLE_OWNER(e) ENTITY_WORD_518(e)

/**
 * @brief Set up the sparkle animation, fly 0xC frames with acceleration
 * accelX / accelY, then rise 8 frames and hide.
 */
void SaveSparkle_Update(struct EwramData_EntityData *entity)
{
    s32 gfx;

    switch (entity->state)
    {
    case SAVE_SPARKLE_STATE_INIT:
        gfx = ObjGfx_Find(sSaveWarpRoomGfx);
        Sprite_Attach(entity, sSaveWarpRoomSpriteSheet, gfx, entity->palette);
        entity->drawFunc = SaveSparkle_Draw;
        Anim_StartIndexed(entity, 3, 0, 1);
        entity->timer = 0xC;
        entity->scrollWithBg = 1;
        entity->velY.whole = -Q16(1);
        entity->state++;
        break;
    case SAVE_SPARKLE_STATE_FLY:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        if (--entity->timer == 0)
        {
            entity->deleteRequested = 1;
            entity->state = SAVE_SPARKLE_STATE_RISE;
            entity->timer = 0;
        }
        break;
    case SAVE_SPARKLE_STATE_RISE:
        entity->posY.whole -= entity->velY.whole;
        if (++entity->timer > 8)
            entity->deleteRequested = 1;
        break;
    }
    Anim_Update(entity);
}

/**
 * @brief Spawn a sparkle at a random spot inside a width x height box around
 * the entity, with its velocity (accelX / accelY) and palette.
 */
void SaveSparkle_SpawnAround(struct EwramData_EntityData *entity, u16 width, u16 height)
{
    s32 x = entity->posX.whole + ((u16)((RandomNumberGenerator() & (width - 1)) - (width >> 1)) << 16);
    s32 y = entity->posY.whole + ((u16)((RandomNumberGenerator() & (height - 1)) - (height >> 1)) << 16);

    SaveSparkle_Create(x, y, entity->accelX.whole, entity->accelY.whole, 0, entity->palette, entity);
}

/**
 * @brief Create a sparkle (update SaveSparkle_Update) at (x, y) with velocity,
 * lifetime, a random drift, palette and owner, one layer below it.
 */
void SaveSparkle_Create(s32 x, s32 y, s32 accelX, s32 accelY, s32 phase, u8 palette, struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, SaveSparkle_Update);

    if (child != NULL)
    {
        child->posX.whole = x;
        child->posY.whole = y;
        child->accelX.whole = accelX;
        child->accelY.whole = accelY;
        child->ext.particlePair.phase = phase;
        child->ext.particlePair.offsetX = ((RandomNumberGenerator() & 0x1F) << 16) - 0x100000;
        child->ext.particlePair.offsetY = ((RandomNumberGenerator() & 0x1F) << 16) - 0x100000;
        child->palette = palette;
        SPARKLE_OWNER(child) = (s32)entity;
        child->spriteLayer = entity->spriteLayer + 1;
        child->affineIndex = entity->affineIndex;
    }
}

/**
 * @brief Same as Effect_DrawAtOffsetPair.
 */
void SaveSparkle_Draw(struct EwramData_EntityData *entity)
{
    Sprite_Draw(entity);
    entity->posX.whole += entity->ext.particlePair.offsetX;
    entity->posY.whole += entity->ext.particlePair.offsetY;
    Sprite_Draw(entity);
    entity->posX.whole -= entity->ext.particlePair.offsetX;
    entity->posY.whole -= entity->ext.particlePair.offsetY;
}

struct RoomExit {
    u8 pad[4];
    s8 direction;
    u8 rest[11];
};
struct ExitRoom {
    u8 pad[0x18];
    struct RoomExit *exits;
    u16 count;
};

static inline s32 RoomX(void)
{
    return (s16)gEwramData->bgInfo[1].xPos.part16.integer;
}
static inline s32 RoomY(void)
{
    return (s16)gEwramData->bgInfo[1].yPos.part16.integer;
}

static inline s32 ExitSum(void)
{
    struct ExitRoom *room;
    s32 sum, i;
    struct GameState *ctx = &gEwramData->gameState;

    room = (struct ExitRoom *)ctx->currentRoomDefinition;
    sum = 0;
    for (i = 0; i < room->count; i++)
        sum += room->exits[i].direction;
    return sum;
}

void SaveWarpRoomWallCreate(struct EwramData_EntityData *entity)
{
    u8 *gfx, *palette, *sprite;
    s32 layer, graphics, sum, i;
    if (entity->spawnParam0 == 0)
    {
        gfx = sWarpRoomGfx;
        palette = sWarpRoomPalette;
        sprite = sWarpRoomSpriteSheet;
        layer = 0xC;
    }
    else
    {
        gfx = sSaveWarpRoomGfx;
        palette = sSaveWarpRoomPalette;
        sprite = sSaveWarpRoomSpriteSheet;
        layer = 0xA;
    }
    graphics = ObjGfx_Find(gfx);
    if (graphics < 0)
        graphics = ObjGfx_LoadResource(gfx, 0);
    ObjPalette_LoadRange(palette, 0, 1, layer);
    Sprite_Attach(entity, sprite, graphics, layer);
    entity->spriteLayer = 0x11;
    sum = ExitSum();
    if (entity->spawnParam0 == 0)
    {
        entity->animFrame = 0xB;
        if (sum == 1)
        {
            entity->posX.part16.integer -= 0xD0;
            entity->ext.saveWarpRoomWall.exitRight = 1;
            entity->flipX = 0;
        }
        else if (sum == -1)
        {
            entity->ext.saveWarpRoomWall.exitRight = 0;
            entity->flipX = 1;
        }
        else if (sum == 0)
        {
            EntityDelete(entity);
            return;
        }
    }
    else
    {
        entity->animFrame = 0x14;
        if (sum == 1)
        {
            entity->posX.part16.integer = 0x10;
            entity->posY.part16.integer = 0x70;
            entity->ext.saveWarpRoomWall.exitRight = 1;
            entity->flipX = 0;
        }
        else if (sum == -1)
        {
            entity->posX.part16.integer = 0xE0;
            entity->posY.part16.integer = 0x70;
            entity->ext.saveWarpRoomWall.exitRight = 0;
            entity->flipX = 1;
        }
        else if (sum == 0)
        {
            EntityDelete(entity);
            return;
        }
    }
    for (i = 0; i <= 0x30; i += 0x10)
    {
        s32 x = (s16)entity->posX.part16.integer;
        struct BgLayerState *bg = &gEwramData->bgInfo[1];
        s32 y;
        x += (s16)bg->xPos.part16.integer;
        x -= entity->flipX * 16;
        y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
        Collision_SetBlock(x, y - i);
    }
}

/* Object 0x1D has no per-frame update. */
void SaveWarpRoomWallUpdate(struct EwramData_EntityData *entity)
{
}

/* Unreferenced draw routine next to SaveWarpRoomWallUpdate (warp room): draw
 * the object, then on alternating frame pairs a pulsing affine copy (frame
 * 6) 28 px above it. */
void SaveWarpRoomWall_DrawPulsingOverlay(struct EwramData_EntityData *entity)
{
    u8 frame = entity->animFrame;
    entity->affine = 0;
    Sprite_Draw(entity);
    entity->affine = 1;
    if (gEwramData->frameCounter & 2)
    {
        s32 scale = (Sin(gEwramData->frameCounter << 11) >> 3) + 0xE000;
        ObjAffine_Set(0, scale, scale, 0, 0, entity->ext.saveWarpRoomWall.affineSlot);
        entity->objMode = 1;
        entity->posY.part16.integer -= 28;
        entity->animFrame = 6;
        Sprite_Draw(entity);
        entity->objMode = 0;
        entity->posY.part16.integer += 28;
    }
    entity->animFrame = frame;
}

void EmptyObject1ECreate(struct EwramData_EntityData *entity)
{
}

void EmptyObject1EUpdate(struct EwramData_EntityData *entity)
{
}

/* Unreferenced: advance the animation (next to the empty EmptyObject1E
 * callbacks). */
void EmptyObject1E_AnimUpdate(struct EwramData_EntityData *entity)
{
    Anim_Update(entity);
}
