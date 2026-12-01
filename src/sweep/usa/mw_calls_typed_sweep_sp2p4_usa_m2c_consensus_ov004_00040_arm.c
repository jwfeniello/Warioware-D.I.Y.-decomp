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
extern s32 target_021a2760;
extern u8 target_021a2b5c;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02005ba4(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f144(void *, void *, u16, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02043ae4(void *, s32);
void target_021e42a4(void *, u8);

void ov004_021e6478_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s16 *, 0x23ACE);
    if (((s32) temp_r3 >= 0xC) && ((s32) temp_r3 < 0x1C)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 2;
        target_0200f084(((void *)arg0) + 0x23ABC, 0, 0x1C, 4U, 4U);
        return;
    }
    if (((s32) temp_r3 > -4) && ((s32) temp_r3 < 0xC)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 0;
        target_0200f084(((void *)arg0) + 0x23ABC, 0, -4, 4U, 4U);
        return;
    }
    if (((s32) temp_r3 > -0x14) && ((s32) temp_r3 < -4)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 0;
        target_0200f084(((void *)arg0) + 0x23ABC, 0, -4, 4U, 4U);
        return;
    }
    if ((s32) temp_r3 <= -0x24) {
        return;
    }
    if ((s32) temp_r3 > -0x14) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x2B54) = 1;
    target_0200f084(((void *)arg0) + 0x23ABC, 0, -0x24, 4U, 4U);
}

void ov004_021e6b4c_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1) {
    if (target_021a2b5c == 0) {
        return;
    }
    target_021a2b5c = 0;
    target_021e42a4(arg0, 0U);
    target_02037bd4(arg0, arg0 + 0x10D58, 0U, 0, 0);
    target_0200f144(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    target_02005ba4(arg0 + 0x120, 0xE);
    target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x8016C));
}

void ov004_021e6be0_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1) {
    if (target_021a2b5c == 1) {
        return;
    }
    target_021a2b5c = 1;
    target_021e42a4(arg0, 1U);
    target_02037bd4(arg0, arg0 + 0x10D58, 0U, 0, 0);
    target_0200f144(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    target_02005ba4(arg0 + 0x120, 0xE);
    target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x80167));
}

void ov004_021e6c74_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1) {
    if (target_021a2b5c == 2) {
        return;
    }
    target_021a2b5c = 2;
    target_021e42a4(arg0, 2U);
    target_02037bd4(arg0, arg0 + 0x10D58, 0U, 1, 0);
    target_0200f144(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    target_02005ba4(arg0 + 0x120, 0xE);
    target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x80168));
}

