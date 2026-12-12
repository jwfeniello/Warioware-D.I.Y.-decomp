/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFileOperation main_02098cc0_usa_m2c
#define FileResetSeekState main_02098dc0_usa_m2c
#define FlushAndClearCodeRange main_0209925c_usa_m2c
#define FileReadAsync main_02098f04_usa_m2c
#define FileRead main_02098f14_usa_m2c
#define InitArenaHeap main_02099220_usa_m2c
#define DC_InvalidateRange target_02093df0
#define IC_InvalidateRange target_02093e64
#define MemFill32_0209561c target_0209561c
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


 DC_InvalidateRange();
 IC_InvalidateRange();
 MemFill32_0209561c();
 target_02098298();
 target_02098710();
 target_02098c04();
extern M2C_UNK target_021d6614;

s32 StartFileOperation(M2C_UNK *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, M2C_UNK **, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x38) = arg4;
    M2C_FIELD(arg0, s32 *, 0x30) = arg2;
    M2C_FIELD(arg0, s32 *, 0x34) = arg3;
    if (target_02098298(arg0, 7) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) ((M2C_FIELD(arg0, s32 *, 0xC) | 0x10) & ~0x20);
    return 1;
}

s32 FileResetSeekState(M2C_UNK *arg0) {
    if (target_02098298(arg0, 8) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0xE;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) & ~0x30);
    return 1;
}

void FlushAndClearCodeRange(void *arg0) {
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    temp_r5 = M2C_FIELD(arg0, s32 *, 8);
    temp_r6 = temp_r5 + M2C_FIELD(arg0, s32 *, 0xC);
    IC_InvalidateRange(temp_r4, temp_r6);
    DC_InvalidateRange(temp_r4, temp_r6);
    MemFill32_0209561c(temp_r4 + temp_r5, 0, temp_r6 - temp_r5);
}

void FileReadAsync(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    target_02098c04(arg0, arg1, arg2, 1);
}

void FileRead(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    target_02098c04(arg0, arg1, arg2, 0);
}

void InitArenaHeap(s32 arg0, u32 arg1) {
    target_02098710(&target_021d6614, arg0, arg1);
}

