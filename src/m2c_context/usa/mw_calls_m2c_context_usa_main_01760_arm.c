/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsUtf8Char309B main_0203ceb8_usa_context
#define IsUtf8Char309C main_0203cedc_usa_context
#define IsCharNull3 main_0203ce38_usa_context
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




s32 IsUtf8Char309B(void *arg0, s32 arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0) == 0xE3) && (M2C_FIELD(arg1, u8 *, 1) == 0x82) && (M2C_FIELD(arg1, u8 *, 2) == 0x9B)) {
        return 1;
    }
    return 0;
}

s32 IsUtf8Char309C(void *arg0, s32 arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0) == 0xE3) && (M2C_FIELD(arg1, u8 *, 1) == 0x82) && (M2C_FIELD(arg1, u8 *, 2) == 0x9C)) {
        return 1;
    }
    return 0;
}

s32 IsCharNull3(void *arg0, s32 arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0) == 0) && (M2C_FIELD(arg1, u8 *, 1) == 0) && (M2C_FIELD(arg1, u8 *, 2) == 0)) {
        return 1;
    }
    return 0;
}

