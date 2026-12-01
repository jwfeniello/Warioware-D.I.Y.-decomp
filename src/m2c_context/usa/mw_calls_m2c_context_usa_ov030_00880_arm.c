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


 target_02229dc8();
 target_0222de28();
 target_0222de38();
 target_0224312c();
 target_02243524();
extern s32 target_022297dc();
extern s32 target_0222f9c4();
extern s32 target_02230564();
extern s32 target_02231424();
extern s32 target_022429bc();
extern u8 target_02255718;
extern u8 target_02255720;

void ov030_02230f84_usa_context(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_0224312c(0);
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_0222f9c4);
        return;
    }
    target_0222de38(0, 1);
    target_0222de28((s32 *) target_02231424);
}

void ov030_02230a24_usa_context(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255718 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_0224312c(0);
    if (target_02255718 == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255718 == 0) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_0222f9c4);
        return;
    }
    target_0222de38(0, 1);
    target_0222de28((s32 *) target_02230564);
}

