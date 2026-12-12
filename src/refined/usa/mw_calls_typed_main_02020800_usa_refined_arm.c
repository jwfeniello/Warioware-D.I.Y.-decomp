/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleChannelStateResponse main_02020800_usa_refined
#define FlagChannelEventPending target_0201ef1c
#define RequestChannelState target_0201ef74
#define FlagChannelEventMatch target_0201eef0
#define CloseConnectionSlot target_0201f2f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK FlagChannelEventMatch();
M2C_UNK FlagChannelEventPending();
M2C_UNK RequestChannelState();
M2C_UNK CloseConnectionSlot();

void HandleChannelStateResponse(void *arg0, void *arg1) {
    u16 temp_r1;

    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xA);
        return;
    }
    temp_r1 = M2C_FIELD(arg1, u16 *, 4);
    switch (temp_r1) {
    case 10:
        FlagChannelEventMatch(arg0, 0xA);
        CloseConnectionSlot(arg0, 1);
        return;
    case 11:
        return;
    default:
        RequestChannelState(arg0, 5);
        FlagChannelEventPending(arg0, 0xA);
        return;
    }
}

