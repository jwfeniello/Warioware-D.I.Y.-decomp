/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMessageEntryText main_02044b0c_usa_m2c_records_sweep_sp2p4_natural
#define ExpandTextMarkers target_0200c084
#define ResetMessageScrollState target_02045c94
#define SetMessageArg target_0200c250
#define UpdateMessageScrollPosition target_02044bfc
#define FlushPendingStreamIfNeeded target_02044db0
#define ComputeMessageScrollPosition target_02045c58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_ExpandTextMarkers_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_LoadMessageEntryText_arg0 {
    u8 padding_0[5120];
    u8 field_1400;
};
struct Data_UpdateMessageScrollPosition_arg0 {
    u8 padding_0[5107];
    u8 field_13f3;
    u8 padding_13f4[12];
    u8 field_1400;
};
struct Data_FlushPendingStreamIfNeeded_arg0 {
    u8 padding_0[5114];
    s16 field_13fa;
    s16 field_13fc;
    s16 field_13fe;
};
struct Data_ComputeMessageScrollPosition_arg0 {
    u8 padding_0[5106];
    u8 field_13f2;
    u8 padding_13f3[2];
    u8 field_13f5;
    u8 padding_13f6[4];
    s16 field_13fa;
    u16 field_13fc;
};
struct Data_ResetMessageScrollState_arg0 {
    u8 padding_0[5012];
    u32 field_1394;
    u8 padding_1398[76];
    u32 field_13e4;
    u8 padding_13e8[22];
    u16 field_13fe;
};
extern M2C_UNK target_021a2d5f;
s8 * ExpandTextMarkers(struct Data_ExpandTextMarkers_arg0 *, s8 *);
void * ResetMessageScrollState(struct Data_ResetMessageScrollState_arg0 *);
void SetMessageArg(void *, s32, s32);
void UpdateMessageScrollPosition(struct Data_UpdateMessageScrollPosition_arg0 *);
void FlushPendingStreamIfNeeded(struct Data_FlushPendingStreamIfNeeded_arg0 *);
void ComputeMessageScrollPosition(struct Data_ComputeMessageScrollPosition_arg0 *);

void LoadMessageEntryText(struct Data_LoadMessageEntryText_arg0 *arg0, s32 arg1) {
    u8 temp_r3;

    temp_r3 = arg0->field_1400;
    if (((u32) (temp_r3 << 0x1D) >> 0x1F) != 0) {
        arg0->field_1400 = temp_r3 & ~4;
        FlushPendingStreamIfNeeded((struct Data_FlushPendingStreamIfNeeded_arg0 *) arg0);
    } else if ((s32) (s8) arg0->padding_0[0x13F1] > 0) {
        arg0->field_1400 = temp_r3 & ~4;
        UpdateMessageScrollPosition((struct Data_UpdateMessageScrollPosition_arg0 *) arg0);
    }
    arg0->field_1400 &= ~4;
    SetMessageArg(&arg0->padding_0[0x390] + 0x1000, 0xC, (s32) &target_021a2d5f);
    ExpandTextMarkers((struct Data_ExpandTextMarkers_arg0 *) (&arg0->padding_0[0x390] + 0x1000), (s8 *) arg1);
    M2C_FIELD(arg0, s32 *, 0x13E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x13EC) = 0;
    arg0->padding_0[0x13F0] = 1;
    arg0->padding_0[0x13F4] = 8;
    ComputeMessageScrollPosition((struct Data_ComputeMessageScrollPosition_arg0 *) arg0);
    ResetMessageScrollState((struct Data_ResetMessageScrollState_arg0 *) arg0);
}

