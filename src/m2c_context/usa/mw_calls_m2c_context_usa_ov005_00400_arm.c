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


 target_021fc71c();
extern M2C_UNK target_021a2760;
extern s32 target_0200c3cc();
extern s32 target_021efa54();
extern s32 target_021f0774();
extern s32 target_021f0800();
extern void *target_021a2b90;

void ov005_021f0938_usa_context(s32 arg0, s32 arg1) {
    M2C_FIELD(target_021a2b90, s8 *, 0x15CC) = 0;
    if (arg1 > 0x64) {
        M2C_FIELD(target_021a2b90, s32 *, 0x15C8) = 0;
        return;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x15C8) = arg1;
}

s32 ov005_021f0880_usa_context(void *arg0) {
    if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        return 0;
    }
    if (target_021f0774((s32) arg0) != 0) {
        return 0;
    }
    if (target_021f0800((u32) arg0) == 0) {
        return 1;
    }
    return 0;
}

void ov005_021f0a5c_usa_context(s32 arg0, s32 arg1) {
    M2C_FIELD(target_021a2b90, s8 *, 0x1684) = 0;
    if (arg1 > 0x1E) {
        M2C_FIELD(target_021a2b90, s32 *, 0x1680) = 0;
        return;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x1680) = arg1;
}

void ov005_021f15f4_usa_context(void *arg0) {
    s32 var_r1;

    if (M2C_FIELD(arg0, s32 *, 0x25F0) == 0) {
        if (target_021efa54() != 0) {
            var_r1 = 0x70029;
        } else {
            var_r1 = 0x70028;
        }
    } else if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        var_r1 = 0x70027;
    } else if (target_021f0774((s32) arg0) != 0) {
        var_r1 = 0x70026;
    } else {
        var_r1 = 0x70025;
    }
    target_021fc71c(arg0, target_0200c3cc((s32) &target_021a2760, var_r1), 0);
}

