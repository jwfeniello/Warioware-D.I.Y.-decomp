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
 target_0200aa2c();
 target_0200e460();
 target_0200ee2c();
 target_0200f084();
 target_020176c4();
 target_021fd148();
 target_021fdd2c();
 target_021fe188();
 target_021ff044();
 target_021ff4e0();
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern s32 target_021a2ba0;
extern s32 target_021a2c64;
s32 target_0200c3cc();
s32 target_02030fec();

void ov017_021fb984_usa_m2c_sweep_sp2p4_byte(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xB62A) = arg1;
    target_0200aa2c(((void *)arg0) + 0xAE68, M2C_FIELD(arg0, s16 *, 0xB62A));
}

void ov017_021fbbbc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r5;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    target_0200ee2c(((void *)arg0) + 0x2E80, 0);
    target_0200e460(((void *)arg0) + 0x2E80);
    target_021fd148(arg0, target_021a2c64, target_021a2ba0);
    temp_r5 = target_02030fec(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c64);
    M2C_FIELD(arg0, s32 *, 0xFBD4) = (s32) target_021a2c64;
    target_021fdd2c(arg0, temp_r5, 0, 0);
    target_021ff4e0(arg0, temp_r5);
    target_021fe188(arg0);
    target_021ff044(arg0, 0, 1, 1);
    target_0200f084(((void *)arg0) + 0xA918, 0, 0, 8, 4);
    target_020176c4(((void *)arg0) + 0x22E4, target_0200c3cc(&target_021a2760, 0x110000));
}

void ov017_021fbcb0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r5;

    target_0200ee2c(((void *)arg0) + 0x2E80, 0);
    target_0200e460(((void *)arg0) + 0x2E80);
    target_021fd148(arg0, target_021a2c64, target_021a2ba0);
    temp_r5 = target_02030fec(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c64);
    M2C_FIELD(arg0, s32 *, 0xFBD4) = (s32) target_021a2c64;
    target_021fdd2c(arg0, temp_r5, 0, 0);
    target_021ff4e0(arg0, temp_r5);
    target_0200f084(((void *)arg0) + 0xA918, 0, 0, 8, 4);
    target_020176c4(((void *)arg0) + 0x22E4, target_0200c3cc(&target_021a2760, 0x110000));
}

