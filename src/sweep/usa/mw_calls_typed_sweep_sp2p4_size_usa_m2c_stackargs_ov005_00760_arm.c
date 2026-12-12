/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveTransferPromptCursor ov005_022026f8_usa_m2c_stackargs_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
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
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void MoveTransferPromptCursor(void *arg0, void *arg1, s32 arg2) {
    u8 outgoing_0;
    s32 temp_r4;

    if (arg1 != NULL) {
        temp_r4 = (arg2 * 0x170) + (s32) (((void *)arg0) + 0x27EC0);
        if (((u32) (M2C_FIELD(temp_r4, u8 *, 0x20) << 0x1C) >> 0x1F) == 0) {
            SetControlPositionAndRefresh((void *) temp_r4, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16));
            SetControlVisibility((void *) temp_r4, 1);
            return;
        }
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt((void *) temp_r4, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, outgoing_0);
    }
}

