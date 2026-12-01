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


extern M2C_UNK (*target_022566b4)(s32 *);
extern M2C_UNK target_022521ac;
extern s32 *(*target_022566a0)(s32, M2C_UNK);
extern s32 target_02249968();
extern s32 target_02249994();
extern s32 target_02249d3c();
extern s32 target_0224f12c;
extern s32 target_022566b0;
s32 target_02245cd0();
s32 target_02248fb0();
s32 target_02248fcc();
s32 target_0224a708(void *);

s32 ov030_0224a0dc_usa_recovered_operand(M2C_UNK *arg0, s32 *arg1, u32 arg2, M2C_UNK *arg3) {
    s32 *spC;
    s32 sp8;
    s32 temp_r0;
    s32 var_r6;
    s32 *temp_r0_2;

    s32 required = M2C_FIELD(arg0, u32 *, 0xAC); if (arg2 < (u32) required) {
        target_022566b0 = 7;
        return 0;
    }
    temp_r0 = target_0224a708(arg0);
    if (temp_r0 > 0x20) {
        target_022566b0 = 7;
        return 0;
    }
    if (temp_r0 <= 0) {
        var_r6 = 0;
    } else {
        var_r6 = target_02248fb0();
    }
    temp_r0_2 = target_022566a0(var_r6 + 1, 4);
    if (temp_r0_2 == NULL) {
        target_022566b0 = 1;
        return 0;
    }
    if (target_02249994(&spC, &sp8, &target_0224f12c, arg1, (s32) M2C_FIELD(arg0, u32 *, 0xAC), arg3) == 0) {
        target_022566b4(temp_r0_2);
        return 0;
    }
    if ((var_r6 <= 0) || (*((u8 *)temp_r0_2 + target_02248fcc(temp_r0_2, arg0, temp_r0)) = 0, (target_02245cd0(sp8, &target_022521ac, temp_r0_2) != 0))) {
        M2C_FIELD(spC, s32 *, 4) = 3;
        M2C_FIELD(spC, s32 **, 0x10) = temp_r0_2;
        M2C_FIELD(spC, u32 *, 0x14) = (u32) M2C_FIELD(arg0, u32 *, 0xAC);
        if (target_02249d3c(spC, sp8) != 0) {
            return 1;
        }
        target_022566b4(temp_r0_2);
        return 0;
    }
    target_02249968(spC, sp8);
    target_022566b4(temp_r0_2);
    target_022566b0 = 1;
    return 0;
}
