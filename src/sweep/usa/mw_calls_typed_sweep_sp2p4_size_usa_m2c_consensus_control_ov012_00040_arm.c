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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021b5d24;
extern s32 target_021a2760;
extern s32 target_021a2c98;
extern s32 target_021ef1d0;
extern s32 target_021ef34c;
s8 * target_0200c3cc(M2C_UNK *, s32);
u16 target_0203135c(s32);
void target_0200136c(M2C_UNK *);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_020176c4(void *, s32);
void target_02038ca0(void *, void *, s32);
void target_021e7208(void *);
void target_021e7318(void *);
void target_021e87d4(void *, u32);
void target_021e896c(void *, s32, s32);
void target_021e9488(void *);

void ov012_021e45a8_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    target_02038ca0(arg0, arg0 + 0x2578, (s32) target_0200c3cc(&target_021a2760, 0xA0018));
    target_021e7318(arg0);
    target_0200136c(&target_021ef1d0);
    target_02009380(&target_021a0ad0, &target_021ef34c, 0, 0);
    target_021e87d4(arg0, (u32) target_0203135c((s32) &target_021b5d24));
    target_0200ea20(arg0 + 0x2894, 0);
    target_0200ea20(arg0 + 0x997C, 0);
    target_0200ea20(arg0 + 0x17DC4, 0);
    target_0200ea20(arg0 + 0x182EC, 0);
    target_0200ea20(arg0 + 0x2F4C, 0);
    target_0200ea20(arg0 + 0x35E4, 0);
    target_0200ea20(arg0 + 0x399C, 0);
    target_0200ea20(arg0 + 0x3D54, 0);
    M2C_FIELD(arg0, u8 *, 0x2F6C) = (u8) (M2C_FIELD(arg0, u8 *, 0x2F6C) | 0x80);
    target_0200ea20(arg0 + 0x47A4, 1);
    target_0200f084(arg0 + 0xD6F4, 0, 0, 8U, 4U);
    target_0200ee2c(arg0 + 0xD6F4, 0);
    var_r2 = 0;
    do {
        *(s8 *)((u8 *)arg0 + 0x1e828 + var_r2) = 1;
        ++var_r2;
    } while (var_r2 < 4);
    target_021e7208(arg0);
    target_021e896c(arg0, target_021a2c98, 0);
    target_0200ee2c(arg0 + 0xD05C, 0);
    target_021e9488(arg0);
    target_020176c4(arg0 + 0x22E4, (s32) target_0200c3cc(&target_021a2760, 0xB0004));
}

