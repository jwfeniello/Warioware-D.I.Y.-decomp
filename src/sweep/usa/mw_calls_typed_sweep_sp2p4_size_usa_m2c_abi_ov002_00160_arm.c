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
M2C_UNK target_0200274c();
M2C_UNK target_0209561c();
M2C_UNK target_020ab0b0();
extern M2C_UNK target_021a2d24;
s16 target_021ebd1c();
s32 target_021ebd98();
s32 target_021ebe18();
s32 target_021ebe58();
s32 target_021ebe98();
u32 target_02002730();
u32 target_021ebc28();
void target_021eb87c();

void ov002_021eb5e4_usa_m2c_abi_sweep_sp2p4_natural_s(s32 arg0, s32 (*arg1)(s32, s32 unused2, u32 unused3, s32), M2C_UNK *arg2) {
    M2C_UNK *var_r7;
    s32 temp_r3;
    s32 var_ip;
    s32 var_lr;
    u32 temp_r10;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7;
    u32 temp_r8;

    var_r7 = arg2;
    if (arg1 == NULL) {
        if (var_r7 == NULL) {
            var_r7 = &target_021a2d24;
        }
        temp_r4 = target_02002730(0x21C0, 0);
        temp_r5 = target_02002730(0x21C0, 0);
        temp_r6 = target_02002730(0x21C0, 0);
        target_0209561c(arg0 + 0x2E8B4, 0, 0x5A);
        target_0209561c(arg0 + 0x2E90E, 0, 0x5A);
        target_0209561c(arg0 + 0x2E968, 0, 0x5A);
        target_0209561c(arg0 + 0x2E9C2, 0, 0x5A);
        var_ip = 0;
        do {
            var_lr = 0;
loop_5:
            temp_r3 = (var_lr * 0x30) + ((var_ip * 0x1E0) + arg0);
            M2C_FIELD(temp_r3, s8 *, 0x2DD75) = -1;
            M2C_FIELD(temp_r3, s8 *, 0x2E315) = -1;
            var_lr += 1;
            if (var_lr < 0xA) {
                goto loop_5;
            }
            var_ip += 1;
        } while (var_ip < 3);
        temp_r10 = target_021ebc28(arg0, var_r7, temp_r4, arg1, target_021ebd1c, target_021ebd98);
        temp_r8 = target_021ebc28(arg0, var_r7, temp_r5, arg1, target_021ebd1c, target_021ebe18);
        temp_r7 = target_021ebc28(arg0, var_r7, temp_r6, arg1, target_021ebd1c, target_021ebe58);
        target_020ab0b0(temp_r4, temp_r10, 0x30, target_021ebe98);
        target_020ab0b0(temp_r5, temp_r8, 0x30, target_021ebe98);
        target_020ab0b0(temp_r6, temp_r7, 0x30, target_021ebe98);
        target_021eb87c(arg0, temp_r4, temp_r10, arg0 + 0x2DD74, arg0 + 0x2E314, arg0 + 0x2E8B4, arg0 + 0x2E968);
        target_021eb87c(arg0, temp_r5, temp_r8, arg0 + 0x2DF54, arg0 + 0x2E4F4, 0, 0);
        target_021eb87c(arg0, temp_r6, temp_r7, arg0 + 0x2E134, arg0 + 0x2E6D4, arg0 + 0x2E90E, arg0 + 0x2E9C2);
        if (temp_r4 != 0) {
            target_0200274c(temp_r4);
        }
        if (temp_r5 != 0) {
            target_0200274c(temp_r5);
        }
        if (temp_r6 != 0) {
            target_0200274c(temp_r6);
        }
    }
}

