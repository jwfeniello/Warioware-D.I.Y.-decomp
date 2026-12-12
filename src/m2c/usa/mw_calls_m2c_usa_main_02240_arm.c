/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define memcmp target_020a8d1c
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


 FreeEntryListWithCallbacks();
 memcmp();

void main_02053dcc_usa_m2c(s32 arg0, s32 arg1) {
    memcmp(arg0, arg1, 0x10);
}

s32 main_02053e20_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, s32 *, 8) != M2C_FIELD(arg1, s32 *, 8)) {
        return 1;
    }
    return 0;
}

s32 main_02053df4_usa_m2c(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, s32 *, 0) != M2C_FIELD(arg1, s32 *, 0)) {
        return 1;
    }
    if (M2C_FIELD(arg0, u16 *, 4) != M2C_FIELD(arg1, u16 *, 4)) {
        return 1;
    }
    return 0;
}

void main_02053dbc_usa_m2c(void *arg0) {
    FreeEntryListWithCallbacks(M2C_FIELD(arg0, s32 *, 0x20));
}

s32 main_02053be8_usa_m2c(u32 arg0, void *arg1) {
    if (arg0 <= 0x7FU) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) arg0;
        return 1;
    }
    if (arg0 <= 0x7FFU) {
        M2C_FIELD(arg1, s8 *, 0) = (s8) (((s32) arg0 >> 6) | 0xC0);
        M2C_FIELD(arg1, s8 *, 1) = (s8) ((arg0 & 0x3F) | 0x80);
        return 2;
    }
    M2C_FIELD(arg1, s8 *, 0) = (s8) (((s32) arg0 >> 0xC) | 0xE0);
    M2C_FIELD(arg1, s8 *, 1) = (s8) ((((s32) arg0 >> 6) & 0x3F) | 0x80);
    M2C_FIELD(arg1, s8 *, 2) = (s8) ((arg0 & 0x3F) | 0x80);
    return 3;
}

