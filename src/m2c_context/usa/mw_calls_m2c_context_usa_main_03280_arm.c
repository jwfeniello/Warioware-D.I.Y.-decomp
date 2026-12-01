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


 target_02085a54();
 target_020870dc();
 target_02094564();
 target_02094790();
 target_020947e0();
 target_02094b80();
extern s32 target_020945dc();
extern s32 target_020947d0();
extern s32 target_02094b6c();
extern s32 target_021cf50c;

s32 main_02084c08_usa_context(void) {
    s32 temp_r0;

    temp_r0 = target_02094b6c();
    if (target_021cf50c == 0) {
        target_02094b80(temp_r0);
        return 1;
    }
    if (M2C_FIELD(target_021cf50c, s32 *, 0x2260) != 1) {
        target_02094b80(temp_r0);
        return 1;
    }
    target_021cf50c = 0;
    target_02094b80(temp_r0);
    return 0;
}

s32 main_02084af0_usa_context(s32 arg0, u32 arg1) {
    s32 temp_r0;

    temp_r0 = target_02094b6c();
    if (target_021cf50c != 0) {
        target_02094b80(temp_r0);
        return 1;
    }
    if (arg0 == 0) {
        target_02094b80(temp_r0);
        return 1;
    }
    if (arg0 & 0x1F) {
        target_02094b80(temp_r0);
        return 1;
    }
    if (arg1 < 0x2300U) {
        target_02094b80(temp_r0);
        return 6;
    }
    target_021cf50c = arg0;
    M2C_FIELD(arg0, s32 *, 0x2260) = 1;
    M2C_FIELD(target_021cf50c, s16 *, 0x2280) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x2268) = 0;
    M2C_FIELD(target_021cf50c, s8 *, 0x226A) = 0;
    M2C_FIELD(target_021cf50c, s8 *, 0x226B) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x2282) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x22F8) = 0;
    target_02085a54();
    target_020870dc();
    if (target_020945dc() == 0) {
        target_02094564();
    }
    if (target_020947d0() == 0) {
        target_02094790();
    }
    target_020947e0(target_021cf50c + 0x22CC);
    target_02094b80(temp_r0);
    return 0;
}

