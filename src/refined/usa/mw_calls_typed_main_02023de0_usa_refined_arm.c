/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateConnectionStage main_02023de0_usa_refined
#define AbortConnectionStage target_02023524
#define PollStateFlags target_0202359c
#define CancelPendingConnectionOp target_02023970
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


M2C_UNK target_02215d24();
M2C_UNK target_02215d88();
M2C_UNK target_02215dd8();
M2C_UNK target_02216230();
extern s32 AbortConnectionStage();
extern s32 PollStateFlags();
s32 target_02215ee8();
s32 target_0221605c();
s32 target_022162bc();
void CancelPendingConnectionOp();

void UpdateConnectionStage(u8 *arg0) {
    u8 var_r4;
    u8 temp_r0;
    s32 var_r9;
    s32 var_r7;
    s32 var_r5;
    s32 var_r6;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0xF66);
    var_r4 = M2C_FIELD(arg0, u8 *, 0xF65);
    if (temp_r0 == 0) {
        var_r7 = 1;
    } else {
        var_r7 = 0;
    }
    if ((temp_r0 != 0) && (target_02215ee8() != 0) && (var_r4 == 0)) {
        M2C_FIELD(arg0, s8 *, 0xF67) = 1;
        AbortConnectionStage(arg0, 0);
        return;
    }
    var_r5 = 1;
    var_r9 = 0;
    var_r6 = 1;
    if (M2C_FIELD(arg0, u8 *, 0xF8D) != 0) {
        var_r9 = 1;
    } else if (M2C_FIELD(arg0, u8 *, 0xF8C) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0xF84) == 0) {
            var_r9 = 3;
        } else {
            var_r9 = 2;
            CancelPendingConnectionOp(arg0);
        }
    }
    switch (var_r9) {
    case 2:
        break;
    case 1:
        var_r4 = 1;
        M2C_FIELD(arg0, u8 *, 0xF65) = 1U;
        var_r6 = 0;
        break;
    case 3:
        if (target_022162bc() != 0) {
            M2C_FIELD(arg0, u8 *, 0xF66) = 0U;
        } else {
            var_r5 = 0;
        }
        break;
    default:
        var_r5 = 0;
        var_r6 = 0;
        break;
    }
    if (var_r5 != 0) {
        PollStateFlags(arg0, 1, 1);
    }
    if (var_r6 != 0) {
        return;
    }
    if (var_r7 != 0) {
        if ((var_r4 == 0) && (M2C_FIELD(arg0, u8 *, 0xF66) == 0)) {
            target_02215d24(arg0 + 0xA8, M2C_FIELD(arg0, u16 *, 0x64), 1, M2C_FIELD(arg0, u16 *, 0x66));
            target_02215d88(2);
            target_02215dd8();
            M2C_FIELD(arg0, u8 *, 0xF66) = 1U;
        }
    }
    if (var_r4 == 0) {
        return;
    }
    if ((M2C_FIELD(arg0, u8 *, 0xF66) != 0) && (target_0221605c() != 2)) {
        target_02216230();
        M2C_FIELD(arg0, u8 *, 0xF66) = 0U;
    }
    if (M2C_FIELD(arg0, u8 *, 0xF66) != 0) {
        return;
    }
    AbortConnectionStage(arg0, 1);
    M2C_FIELD(arg0, s8 *, 0xF64) = 0;
}

