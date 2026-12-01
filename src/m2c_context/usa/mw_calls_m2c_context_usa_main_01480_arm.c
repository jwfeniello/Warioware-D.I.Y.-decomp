/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


extern s32 target_0202e5f0();
extern s32 target_0202e614();
extern s32 target_0202e664();

s32 main_020310dc_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) target_0202e614((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg3);
    }
    return -1;
}

s32 main_020310a4_usa_context(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) target_0202e5f0((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg2);
    }
    return 2;
}

s32 main_02031458_usa_context(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 >= 0) && (arg1 < 0xF)) {
        return (s32) target_0202e664((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg2);
    }
    return 0;
}

