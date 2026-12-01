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
extern M2C_UNK target_021c5d28;
extern s32 target_021a2d24;
s32 target_0220247c(s32);
void target_0202b44c(M2C_UNK *, s32);
void target_020956d8(void *, u32, u32);

void ov005_02202a90_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2) {
    target_0202b44c(&target_021a2d24, target_0220247c(arg1));
    if (arg2 == 0) {
        return;
    }
    target_020956d8(&target_021c5d28, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x39FA4), 0x5B00U);
}

