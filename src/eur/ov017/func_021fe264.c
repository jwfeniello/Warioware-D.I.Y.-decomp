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
extern s32 target_021a3460;
s8 * target_0200c46c(M2C_UNK *, s32);
void target_0200eafc(void *, s32);
void target_020177a0(void *, s32);
void target_021fe910(void *);
void target_021fef68(void *);
void target_021ffcec(void *, s32, s32);
void target_021ffd60(void *, s32, s32, s32);
void target_021ffde0(void *, s32, s32, s32, s32);

void ov017_021fe264_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
    s32 outgoing_0;

    target_021fe910(arg0);
    target_021fef68(arg0);
    target_021ffcec(arg0, 1, 0);
    target_021ffd60(arg0, 0, 1, 0);
    outgoing_0 = 0;
    target_021ffde0(arg0, 0, 1, 0, outgoing_0);
    target_0200eafc(((void *)arg0) + 0xFBD8, 1);
    target_0200eafc(((void *)arg0) + 0x2678, 0);
    target_0200eafc(((void *)arg0) + 0x35B0, 0);
    target_0200eafc(((void *)arg0) + 0x6768, 0);
    target_0200eafc(((void *)arg0) + 0x8A28, 0);
    target_0200eafc(((void *)arg0) + 0x7F40, 0);
    target_0200eafc(((void *)arg0) + 0x9B10, 1);
    target_0200eafc(((void *)arg0) + 0x9EC8, 1);
    target_0200eafc(((void *)arg0) + 0xA280, 1);
    target_0200eafc(((void *)arg0) + 0xA918, 0);
    target_0200eafc(((void *)arg0) + 0xAFB0, 0);
    target_0200eafc(((void *)arg0) + 0xC3B8, 0);
    target_0200eafc(((void *)arg0) + 0xF030, 0);
    target_020177a0(((void *)arg0) + 0x22E4, (s32) target_0200c46c(&target_021a3460, 0x110006));
}

