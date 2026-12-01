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


extern s32 target_021f78e4_a0(void);
extern s32 target_021f78e4_a1(void *);
extern u64 target_020b3f68_a2(s32, s32);
extern u8 target_021f78a0_a1(void *);
extern void target_0200aa2c_a2(void *, s16);
extern void target_0200ea20_a2(void *, s32);
extern void target_0200f084_a5(void *, s16, s32, u16, u8);
extern void target_021f3560_a1(void *);
extern void target_021f3698_a1(void *);
extern void target_021f374c_a1(void *);
extern void target_021f38f0_a1(void *);
extern void target_021f4510_a1(void *);
extern void target_021f6f18_a1(void *);
s32 target_020b3f68(s32, s32);
s32 target_021f78e4(void *);
u8 target_021f78a0(void *);
void  target_02011960_a4(void *, s32, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_021f3560(void *);
void target_021f3698(void *);
void target_021f374c(void *);
void target_021f38f0(void *);
void target_021f4510(void *);
void target_021f6f18(void *);

void ov018_021f4af8_usa_recovered_operand(void *arg0, s32 arg1, s32 arg2) {
    u8 outgoing_0;
    s32 var_r1;
    u8 temp_r0_2;
    s32 var_ip;

    u8 temp_r0_3;
    void *temp_r0;

    target_021f6f18_a1(arg0);
    target_021f3560_a1(arg0);
    target_021f38f0_a1(arg0);
    target_021f4510_a1(arg0);
    if (arg1 != 0) {
        temp_r0 = arg0 + 0xDA14;
        if (target_021f78e4_a1(arg0) == 0) {
            target_0200ea20_a2((void *)((int)arg0 + 0xda14), 1);
            target_0200ea20_a2((void *)((int)arg0 + 0xdb84), 0);
            target_0200aa2c_a2((void *)((int)arg0 + 0xb1dc), 0xa6);
            outgoing_0 = 4;
            target_0200f084_a5((void *)((int)arg0 + 0xd5c4), 0xa2, -0x15, 8, outgoing_0);
        } else {
            target_0200ea20_a2((void *)((int)arg0 + 0xda14), 0);
            target_0200ea20_a2((void *)((int)arg0 + 0xdb84), 1);
            target_0200aa2c_a2((void *)((int)arg0 + 0xb1dc), 0xa8);
            outgoing_0 = 4;
            target_0200f084_a5((void *)((int)arg0 + 0xd5c4), 0xa2, 0xb, 8, outgoing_0);
        }
        M2C_FIELD(arg0, s32 *, 0x1C5E8) = target_021f78e4_a1(arg0);
    }
    if (arg2 != 0) {
        temp_r0_2 = target_021f78a0_a1(arg0);
        if (temp_r0_2 == 0) {
            var_ip = 0xAB;
        } else if ((u32) temp_r0_2 < 6U) {
            var_ip = (s32) target_020b3f68_a2(temp_r0_2 * 0x24, 6) + 0xAB;
        } else {
            var_ip = (s32) target_020b3f68_a2((temp_r0_2 - 6) * 0x24, 0xc) + 0xCF;
        }
        M2C_FIELD(arg0, s16 *, 0xB6E8) = var_ip;
        target_02011960_a4(arg0 + 0xD454, 0, (s32) temp_r0_2, (s32) (arg0 + 0xB600));
        target_021f38f0_a1(arg0);
        target_021f374c_a1(arg0);
        target_021f3698_a1(arg0);
        temp_r0_3 = target_021f78a0_a1(arg0);
        if (temp_r0_3 == -1U) {
            var_r1 = 0x78;
        } else {
            var_r1 = (temp_r0_3 * 0xA) + 0x3C;
        }
        M2C_FIELD(arg0, s32 *, 0x1C5EC) = var_r1;
    }
}
