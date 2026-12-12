/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvalidateEditorListItems ov019_021fc764_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define ClearEditorActionHighlights ov019_021fd344_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define AnimateEditorSlotControlMove target_021fd270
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void AnimateEditorSlotControlMove(void *, s32, s32);

void InvalidateEditorListItems(void *arg0) {
    s32 temp_ip;
    s32 temp_r3;
    s32 var_ip;
    s32 var_lr;
    u8 temp_r1;
    u8 temp_r2;

    M2C_FIELD(arg0, s32 *, 0x2B85C) = (s32) M2C_FIELD(arg0, s32 *, 0x2B858);
    var_lr = 0;
    M2C_FIELD(arg0, u8 *, 0x11CAC) = (u8) ((M2C_FIELD(arg0, u8 *, 0x11CAC) & ~1) | 1);
    do {
        temp_ip = (var_lr * 0x170) + (s32) (arg0 + 0x11D58);
        temp_r2 = M2C_FIELD(temp_ip, u8 *, 0x2C);
        var_lr += 1;
        M2C_FIELD(temp_ip, s8 *, 0x2C) = (s8) ((temp_r2 & ~1) | 1);
    } while (var_lr < 7);
    var_ip = 0;
    M2C_FIELD(arg0, u8 *, 0x12794) = (u8) ((M2C_FIELD(arg0, u8 *, 0x12794) & ~1) | 1);
    do {
        temp_r3 = (var_ip * 0x170) + (s32) (arg0 + 0x12840);
        temp_r1 = M2C_FIELD(temp_r3, u8 *, 0x2C);
        var_ip += 1;
        M2C_FIELD(temp_r3, s8 *, 0x2C) = (s8) ((temp_r1 & ~1) | 1);
    } while (var_ip < 0x16);
}

u32 ClearEditorActionHighlights(void *arg0) {
    u32 temp_r0;

    M2C_FIELD(arg0, u8 *, 0xF0BC) = (u8) (M2C_FIELD(arg0, u8 *, 0xF0BC) & ~1);
    AnimateEditorSlotControlMove(arg0, 1, 3);
    M2C_FIELD(arg0, u8 *, 0xEF4C) = (u8) (M2C_FIELD(arg0, u8 *, 0xEF4C) & ~1);
    temp_r0 = (u32) (M2C_FIELD(arg0, u8 *, 0xEDDC) << 0x1F) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    AnimateEditorSlotControlMove(arg0, 0, 3);
    M2C_FIELD(arg0, u8 *, 0xEDDC) = (u8) (M2C_FIELD(arg0, u8 *, 0xEDDC) & ~1);
    return (u32) (arg0 + 0xE000);
}

