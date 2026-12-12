/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTextCursorRow main_02043d08_usa_m2c
#define GetTextPanelOffset main_02045cd4_usa_m2c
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




void ResetTextCursorRow(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s16 *, 0xC8) > 0) {
        M2C_FIELD(arg0, s16 *, 0xC8) = 0;
        M2C_FIELD(arg0, s16 *, 0xCA) = (s16) (M2C_FIELD(arg0, s16 *, 0xCA) + 0xD);
    }
}

s32 GetTextPanelOffset(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x13F5) == 0) {
        return 8;
    }
    return ((0x18 - M2C_FIELD(arg0, u8 *, 0x13F2)) * 8) + 8;
}

