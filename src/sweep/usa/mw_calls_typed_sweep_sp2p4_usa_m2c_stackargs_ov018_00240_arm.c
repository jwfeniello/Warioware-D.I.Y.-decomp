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
extern u8 *target_021a2c1c;
s32 target_020b3f68(s32, s32);
u8 target_02031e90(void *);
void target_0200aa2c(void *, s16);

void ov018_021f38f0_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r1;
    u8 temp_r0;
    u8 temp_r4;

    temp_r0 = target_02031e90(target_021a2c1c);
    temp_r4 = temp_r0;
    if (M2C_FIELD(target_021a2c1c, u8 *, 2) == 0) {
        target_0200aa2c(((void *)arg0) + 0x18CC4, 0x18F);
        target_0200aa2c(((void *)arg0) + 0x18E34, 0x18F);
        target_0200aa2c(((void *)arg0) + 0x18FA4, 0x18F);
        return;
    }
    target_0200aa2c(((void *)arg0) + 0x18CC4, (s16) (target_020b3f68((s32) temp_r0, 0x3C) + 0x185));
    temp_r1 = SECOND_REG(target_020b3f68_pair((s32) temp_r4, 0x3C));
    target_0200aa2c(((void *)arg0) + 0x18E34, (s16) (target_020b3f68(temp_r1, 0xA) + 0x185));
    target_0200aa2c(((void *)arg0) + 0x18FA4, (s16) (SECOND_REG(target_020b3f68_pair(temp_r1, 0xA)) + 0x185));
}

