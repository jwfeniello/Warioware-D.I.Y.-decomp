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
extern s32 target_022566b8;
s32 target_02246bd0(s32);
s32 target_0224a620(void);
void target_0224a5cc(void);
void target_0224a5e0(void);
void target_0224a668(void);

s32 ov030_0224944c_usa_m2c_consensus_sweep_sp2p4_natural(void) {
    s32 temp_r4;

    if (target_0224a620() == 0) {
        target_0224a5cc();
        temp_r4 = target_022566b8;
        target_0224a5e0();
        return target_02246bd0(temp_r4);
    }
    target_0224a668();
    return 0;
}

