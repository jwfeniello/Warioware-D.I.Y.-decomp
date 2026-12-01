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
extern u8 target_021a2b73;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02005ba4(void *, s32);
void target_0200f144(void *, void *, u16, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02043ae4(void *, s32);
void target_021e5594(void *, u8);

void ov004_021e735c_usa_m2c_consensus_sweep_sp2p4_natural_s(void *arg0, void *arg1) {
    if (target_021a2b73 != 0) {
        target_0200f144(arg0 + 0x16690, arg1, 8U, 4);
        target_02037bd4(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 0;
        target_021e5594(arg0, 0U);
        target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x80190));
        target_02005ba4(arg0 + 0x120, 0xE);
    }
}

void ov004_021e73f8_usa_m2c_consensus_sweep_sp2p4_natural_s(void *arg0, void *arg1) {
    if (target_021a2b73 != 1) {
        target_0200f144(arg0 + 0x16690, arg1, 8U, 4);
        target_02037bd4(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 1;
        target_021e5594(arg0, 1U);
        target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x80192));
        target_02005ba4(arg0 + 0x120, 0xE);
    }
}

void ov004_021e7494_usa_m2c_consensus_sweep_sp2p4_natural_s(void *arg0, void *arg1) {
    if (target_021a2b73 != 2) {
        target_0200f144(arg0 + 0x16690, arg1, 8U, 4);
        target_02037bd4(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 2;
        target_021e5594(arg0, 2U);
        target_02043ae4(arg0 + 0x23E8, (s32) target_0200c3cc(&target_021a2760, 0x80191));
        target_02005ba4(arg0 + 0x120, 0xE);
    }
}

