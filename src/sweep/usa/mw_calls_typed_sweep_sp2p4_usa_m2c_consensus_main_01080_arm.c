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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_02025d0c(void *);
s32 target_02025d84(void *, s32);
s32 target_0224aa44(s32, s32, s32, s32);
s32 target_0224aaf0(s32, s32);
s32 target_0224ab8c(s32, s32, s32, s32);

s32 main_02025878_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (target_02025d0c(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return target_02025d84(arg0, target_0224aa44(arg1, arg2, arg3, arg4));
}

s32 main_020258d0_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (target_02025d0c(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return target_02025d84(arg0, target_0224ab8c(arg1, arg2, arg3, arg4));
}

s32 main_02025928_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2) {
    if (target_02025d0c(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return target_02025d84(arg0, target_0224aaf0(arg1, arg2));
}

