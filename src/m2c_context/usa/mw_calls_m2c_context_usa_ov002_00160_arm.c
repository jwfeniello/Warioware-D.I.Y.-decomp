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


extern s32 target_0202a510();
extern s32 target_0202a528();
extern s32 target_0202a540();
extern s32 target_0202a558();
extern s32 target_0202a570();
extern s32 target_0202a588();
extern s32 target_0202a5e0();
extern s32 target_0202a5f8();

s32 ov002_021ebe58_usa_context(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) target_0202a510((s32) arg0, arg2, arg3);
    case 1:
        return (s32) target_0202a528((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 ov002_021ebe18_usa_context(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) target_0202a5e0((s32) arg0, arg2, arg3);
    case 1:
        return (s32) target_0202a5f8((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 ov002_021ebdd8_usa_context(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) target_0202a570((s32) arg0, arg2, arg3);
    case 1:
        return (s32) target_0202a588((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 ov002_021ebd98_usa_context(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) target_0202a540((s32) arg0, arg2, arg3);
    case 1:
        return (s32) target_0202a558((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 ov002_021eb548_usa_context(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    if (M2C_FIELD(arg1, s8 *, 1) == -1) {
        return 0;
    }
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        return 1;
    }
    return 0;
}

