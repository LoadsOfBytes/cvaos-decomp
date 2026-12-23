/*
 * Text ids of the conversations (Conversation_LoadNextText), generated from the ROM.
 */
#include "types.h"
#include "constants/text_ids.h"

/* Conversations (struct ConversationTextList): { opening text, closing text, count, text ids..., 0 }.
 * scene_data.h is not included: struct ConversationTextTable declares one list only. */
/* CONVERSATION_MINA_ABOUT_YOKO */
const u16 sConversationTextList0[] = {
    TEXT_MINA_HOW_IS_YOKO,
    TEXT_MINA_YOKO_CLOSING,
    3,
    TEXT_MINA_YOKO_UNCONSCIOUS,
    TEXT_MINA_YOKO_IN_PAIN,
    TEXT_MINA_YOKO_CRIES_OUT,
    0, 0,
};

/* CONVERSATION_MINA_WELL */
const u16 sConversationTextList1[] = {
    TEXT_MINA_HOW_ARE_YOU,
    TEXT_MINA_WELL_CLOSING,
    3,
    TEXT_MINA_PERFECTLY_FINE,
    TEXT_MINA_A_BIT_TIRED,
    TEXT_MINA_ALRIGHT,
    0, 0,
};

/* CONVERSATION_MINA_TIRED */
const u16 sConversationTextList2[] = {
    TEXT_MINA_HOW_ARE_YOU,
    TEXT_MINA_TIRED_CLOSING,
    3,
    TEXT_MINA_HEADACHES,
    TEXT_MINA_BODY_HEAVY,
    TEXT_MINA_UNEASY,
    0, 0,
};

/* CONVERSATION_MINA_ILL */
const u16 sConversationTextList3[] = {
    TEXT_MINA_HOW_ARE_YOU,
    TEXT_MINA_ILL_CLOSING,
    3,
    TEXT_MINA_EXHAUSTED,
    TEXT_MINA_PASSING_OUT,
    TEXT_MINA_LOSING_CONTROL,
    0, 0,
};

/* CONVERSATION_HINT */
const u16 sConversationTextList4[] = {
    TEXT_MINA_ARIKADO_MESSAGE,
    TEXT_HINT_CLOSING,
    10,
    TEXT_HINT_GLIDE,
    TEXT_HINT_SWAP_HP_MP,
    TEXT_HINT_WATER_WALL,
    TEXT_HINT_INVISIBLE_ENEMY,
    TEXT_HINT_TIME_STOP,
    TEXT_HINT_JUMP_FROM_WATER,
    TEXT_HINT_UNDERWATER,
    TEXT_HINT_ALTAR_DEMON,
    TEXT_HINT_ANCIENT_BOOKS,
    TEXT_HINT_TWISTED_SPACE,
    0,
};

/* CONVERSATION_HINT_AWAKENED */
const u16 sConversationTextList5[] = {
    TEXT_MINA_ARIKADO_MESSAGE,
    TEXT_HINT_CLOSING_AWAKENED,
    10,
    TEXT_HINT_GLIDE,
    TEXT_HINT_SWAP_HP_MP,
    TEXT_HINT_WATER_WALL,
    TEXT_HINT_INVISIBLE_ENEMY,
    TEXT_HINT_TIME_STOP,
    TEXT_HINT_JUMP_FROM_WATER,
    TEXT_HINT_UNDERWATER,
    TEXT_HINT_ALTAR_DEMON,
    TEXT_HINT_ANCIENT_BOOKS,
    TEXT_HINT_TWISTED_SPACE,
    0,
};

/* CONVERSATION_YOKO_UNCONSCIOUS */
const u16 sConversationTextList6[] = {
    TEXT_YOKO_SILENT,
    TEXT_YOKO_CLOSING,
    3,
    TEXT_YOKO_ASLEEP,
    TEXT_YOKO_REGAIN_CONSCIOUSNESS,
    TEXT_YOKO_DONT_DIE,
    0, 0,
};

/* struct ConversationTextTable with all seven lists (the header declares one). */
const struct {
    u32 count;
    const u16 *lists[7];
} sConversationTextTable = {
    7,
    {
        [CONVERSATION_MINA_ABOUT_YOKO] = sConversationTextList0,
        [CONVERSATION_MINA_WELL] = sConversationTextList1,
        [CONVERSATION_MINA_TIRED] = sConversationTextList2,
        [CONVERSATION_MINA_ILL] = sConversationTextList3,
        [CONVERSATION_HINT] = sConversationTextList4,
        [CONVERSATION_YOKO_UNCONSCIOUS] = sConversationTextList6,
        [CONVERSATION_HINT_AWAKENED] = sConversationTextList5,
    },
};
