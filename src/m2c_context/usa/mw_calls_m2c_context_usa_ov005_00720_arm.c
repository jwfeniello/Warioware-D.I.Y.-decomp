/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasValidTransferSelection ov005_021fff88_usa_context
#define IsTransferStateReady ov005_02200448_usa_context
#define IsTransferDateValid ov005_02201504_usa_context
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferStateAReady target_020264ac
#define Transfer_GetByte31E7 target_02026714
#define Transfer_GetByte31F7 target_020267f0
#define CompareDates target_021de788
#define GetTransferChannelStatus target_021ff998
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


 GetTransferContext_020263b8();
extern s32 IsTransferStateAReady();
extern s32 Transfer_GetByte31E7();
extern s32 Transfer_GetByte31F7();
extern s32 CompareDates();
extern s32 GetTransferChannelStatus();
extern u8 *target_021a2b90;

s32 HasValidTransferSelection(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x28E81) == 0) {
        return 0;
    }
    if (GetTransferChannelStatus(arg0) >= 0) {
        return 1;
    }
    return 0;
}

s32 IsTransferStateReady(void *arg0, s32 arg1, s32 arg2) {
    void **temp_r0;

    temp_r0 = (void **) GetTransferContext_020263b8();
    if (IsTransferStateAReady(temp_r0) != 0) {
        return 1;
    }
    if ((arg1 != 0) && (Transfer_GetByte31F7((s32) temp_r0) != 0)) {
        return 1;
    }
    if ((arg2 != 0) && (Transfer_GetByte31E7(temp_r0) != 0)) {
        return 1;
    }
    return 0;
}

s32 IsTransferDateValid(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (CompareDates(arg1, arg2, arg3, M2C_FIELD(target_021a2b90, s32 *, 0x754) + 0x7D0, M2C_FIELD(target_021a2b90, s32 *, 0x758), M2C_FIELD(target_021a2b90, s32 *, 0x75C)) >= 0) {
        return 1;
    }
    return 0;
}

