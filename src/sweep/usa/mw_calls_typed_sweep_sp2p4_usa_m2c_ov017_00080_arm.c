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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02012c1c();
 target_020168f8();
 target_02031458();
 target_02037bd4();
 target_02037cf8();
 target_021e98b0();
 target_021f1d0c();
 target_021f2aa4();
 target_021f3720();
 target_021f3ae8();
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;

void ov017_021eb478_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_02037cf8(arg0, arg1, 0U, 0);
    target_021f1d0c(arg0);
    target_02012c1c(((void *)arg0) + 0x1D440 + (target_021a2c88 << 7), ((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7));
    target_020168f8((target_021a2c88 * 0xC) + (s32) (((void *)arg0) + 0x1CE04));
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021a2c88 -= 1;
    target_021e98b0(&target_021a2c88, 0, target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) - 1);
    target_021f3720(arg0);
    target_021f3ae8(arg0, 0);
    target_021f2aa4(arg0);
}

void ov017_021eb574_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_02037cf8(arg0, arg1, 0U, 0);
    target_021f1d0c(arg0);
    target_02012c1c(((void *)arg0) + 0x1D440 + (target_021a2c88 << 7), ((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7));
    target_020168f8((target_021a2c88 * 0xC) + (s32) (((void *)arg0) + 0x1CE04));
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021a2c88 += 1;
    target_021e98b0(&target_021a2c88, 0, target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) - 1);
    target_021f3720(arg0);
    target_021f3ae8(arg0, 0);
    target_021f2aa4(arg0);
}

