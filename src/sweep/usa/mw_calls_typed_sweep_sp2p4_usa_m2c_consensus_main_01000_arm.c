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
s32 target_02024770(void *);
void target_02020b8c(s32);
void target_02023d6c(u8 *, s32, s32);

void main_020219cc_usa_m2c_consensus_sweep_sp2p4_natural(s32 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x31AA) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0xF9C) != 0) {
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0xF80) != 0) {
        target_02020b8c(0x61A);
    }
    M2C_FIELD(arg0, s32 *, 0xF80) = 0;
    if (!(target_02024770(arg0) & 4)) {
        M2C_FIELD(arg0, s32 *, 0xF80) = 1;
        target_02023d6c((u8 *) arg0, 1, 3);
        return;
    }
    if (!(target_02024770(arg0) & 2)) {
        M2C_FIELD(arg0, s32 *, 0xF80) = 3;
        target_02023d6c((u8 *) arg0, 1, 5);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xF80) = 2;
    target_02023d6c((u8 *) arg0, 1, 2);
}

