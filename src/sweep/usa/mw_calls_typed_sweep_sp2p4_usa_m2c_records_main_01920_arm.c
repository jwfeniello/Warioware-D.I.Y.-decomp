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

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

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
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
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

