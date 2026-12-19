/*
 * Text ids of the conversations (Conversation_LoadNextText), generated from the ROM.
 */
#include "types.h"

/* Conversations (struct ConversationTextList): { -, closing text, count, text ids..., 0 }.
 * scene_data.h is not included: struct ConversationTextTable declares one list only. */
const u16 sConversationTextList0[] = {
    0x31, 0x35, 3, 0x32, 0x33, 0x34, 0, 0,
};

const u16 sConversationTextList1[] = {
    0x36, 0x3A, 3, 0x37, 0x38, 0x39, 0, 0,
};

const u16 sConversationTextList2[] = {
    0x36, 0x3E, 3, 0x3B, 0x3C, 0x3D, 0, 0,
};

const u16 sConversationTextList3[] = {
    0x36, 0x42, 3, 0x3F, 0x40, 0x41, 0, 0,
};

const u16 sConversationTextList4[] = {
    0x45, 0x50, 0xA, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0,
};

const u16 sConversationTextList5[] = {
    0x45, 0x52, 0xA, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0,
};

const u16 sConversationTextList6[] = {
    0x54, 0x58, 3, 0x55, 0x56, 0x57, 0, 0,
};

/* struct ConversationTextTable with all seven lists (the header declares one). */
const struct {
    u32 count;
    const u16 *lists[7];
} sConversationTextTable = {
    7,
    {
        sConversationTextList0,
        sConversationTextList1,
        sConversationTextList2,
        sConversationTextList3,
        sConversationTextList4,
        sConversationTextList6,
        sConversationTextList5,
    },
};
