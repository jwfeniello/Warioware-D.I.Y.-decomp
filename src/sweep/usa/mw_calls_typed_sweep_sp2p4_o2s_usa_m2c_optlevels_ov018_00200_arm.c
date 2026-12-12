/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundSlotPromptValue ov018_021f2b58_usa_m2c_sweep_sp2p4_natural_o2s
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
#define SetSoundSlotSelection target_021f4ce0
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
M2C_UNK PlaySoundEffect();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK AnimatePromptTextFromTable();
M2C_UNK SetSoundSlotSelection();

void SelectSoundSlotPromptValue(void *arg0, void *arg1) {
    u8 temp_r6;

    temp_r6 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0x209FC) != temp_r6) {
        AnimatePromptTextFromTable(arg0, arg1, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x209FC) = (s32) temp_r6;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x1B834, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16), 8, 4);
        SetSoundSlotSelection(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC), (u8) M2C_FIELD(arg0, s32 *, 0x209FC));
        PlaySoundEffect(arg0 + 0x25A0, 0xE);
    }
}

