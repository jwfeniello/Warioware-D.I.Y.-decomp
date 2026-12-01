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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern u64 target_020b3f68_pair();
extern void *target_021a2c1c;
s32  target_020b3f68_a3(s32, s32, s32);
s32 target_020b3f68(s32, s32);
s32 target_021f7588_a2525204430(void *);
u8  target_02031e90_a2(void *, s32);
u8  target_021f78a0_a2(void *, s32);
u8 target_02031e90(void *);
u8 target_021f78a0(void *);
void target_0200aa2c(void *, s16);

void ov018_021f374c_usa_recovered_operand(void *arg0) {
    s32 var_r4;
    s32 temp_r1;
    s32 temp_r5;
    s32 var_r1;
    s32 var_r1_2;
    s16 temp_r4;
    s32 var_r6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r2;

    var_r4 = target_021f7588_a2525204430(arg0);
    temp_r0 = target_021f78a0(arg0);
    if (temp_r0 == -1U) {
        var_r1 = 0x78;
    } else {
        var_r1 = (temp_r0 * 0xA) + 0x3C;
    }
    temp_r5 = target_020b3f68(M2C_FIELD(arg0, s32 *, 0x1C5F8), var_r1) * 0x78;
    temp_r0_2 = target_021f78a0_a2(arg0, 0x78);
    temp_r2 = M2C_FIELD(target_021a2c1c, u8 *, 2);
    if (temp_r0_2 == -1U) {
        var_r1_2 = 0x78;
    } else {
        var_r1_2 = (temp_r0_2 * 0xA) + 0x3C;
    }
    var_r6 = 0;
    temp_r1 = target_020b3f68_a3(temp_r2 * 0xF0000, var_r1_2, (s32) temp_r2) * 0x78;
    if (temp_r5 >= temp_r1) {
        var_r6 = 1;
    }
    if (var_r4 > (s32) target_02031e90_a2(target_021a2c1c, temp_r1)) {
        var_r4 = (s32) target_02031e90(target_021a2c1c);
    }
    if ((M2C_FIELD(target_021a2c1c, u8 *, 2) == 0) || (var_r6 != 0)) {
        target_0200aa2c(arg0 + 0x18874, 0x18F);
        target_0200aa2c(arg0 + 0x189E4, 0x18F);
        target_0200aa2c(arg0 + 0x18B54, 0x18F);
        return;
    }
    target_0200aa2c(arg0 + 0x18874, (s16) ((s16) target_020b3f68(var_r4, 0x3C) + 0x185));
    temp_r4 = (s16) SECOND_REG(target_020b3f68_pair(var_r4, 0x3C));
    target_0200aa2c(arg0 + 0x189E4, (s16) (target_020b3f68((s32) temp_r4, 0xA) + 0x185));
    target_0200aa2c(arg0 + 0x18B54, (s16) (SECOND_REG(target_020b3f68_pair((s32) temp_r4, 0xA)) + 0x185));
}
