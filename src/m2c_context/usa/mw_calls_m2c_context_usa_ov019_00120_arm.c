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


extern M2C_UNK target_020c97d8;
extern s32 target_020059b4();
extern s32 target_020b3f68();
extern s32 target_021f0d64();

void ov019_021f0c5c_usa_context(void *arg0, void *arg1) {
    s16 temp_r4;
    s16 temp_r7;
    s32 temp_r6;
    s32 var_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    if (target_021f0d64(arg0) >= 1) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return;
    }
    temp_r6 = target_021f0d64(arg0);
    temp_r7 = M2C_FIELD(arg1, s16 *, 0x56);
    temp_r4 = M2C_FIELD(arg1, s16 *, 0x52);
    M2C_FIELD(arg0, s32 *, 0x2B85C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B86C) + target_020b3f68(temp_r6 * (M2C_FIELD(target_020059b4(&target_020c97d8), u16 *, 2) - (temp_r4 + temp_r7)), M2C_FIELD(arg0, s32 *, 0x2B870)));
}

void ov019_021f0ce0_usa_context(void *arg0, void *arg1) {
    s16 temp_r4;
    s16 temp_r7;
    s32 temp_r6;
    s32 var_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    if (target_021f0d64(arg0) >= 1) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return;
    }
    temp_r6 = target_021f0d64(arg0);
    temp_r7 = M2C_FIELD(arg1, s16 *, 0x56);
    temp_r4 = M2C_FIELD(arg1, s16 *, 0x52);
    M2C_FIELD(arg0, s32 *, 0x2B85C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B86C) + target_020b3f68(temp_r6 * (M2C_FIELD(target_020059b4(&target_020c97d8), u16 *, 2) - (temp_r4 + temp_r7)), M2C_FIELD(arg0, s32 *, 0x2B870)));
}

