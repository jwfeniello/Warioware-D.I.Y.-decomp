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
 target_02005ba4();
 target_0200ea20();
 target_02011960();
 target_02028b6c();
 target_02037bd4();
 target_020401b0();
 target_021e59cc();
 target_021e5c04();
 target_021e647c();
 target_021e72a0();
 target_021e97e8();
 target_021eb2c8();
 target_021ecc44();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c7c;
extern s32 target_021a2cc4;
extern u8 target_021a2b68;

void ov002_021e3768_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 4);
    M2C_FIELD(arg0, u8 *, 0x2DC53) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC53) & ~2);
    target_02011960(((void *)arg0) + 0x10104, 0U, 0U);
    target_0200ea20(((void *)arg0) + 0x4C54, 0);
    target_0200ea20(((void *)arg0) + 0x642C, 0);
    target_021e59cc(arg0, 0);
    target_021e647c(arg0, target_021a2be0 + 5, 0);
    target_021eb2c8(arg0, 0x2000, 0x1000, 3);
    target_02037bd4(arg0, arg1, 0, 1, 0);
}

void ov002_021e3ea4_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e5c04(arg0, 0);
    target_021e647c(arg0, 2, 0);
    target_020401b0(((void *)arg0) + 0x18128);
    M2C_FIELD(arg0, u8 *, 0x18148) = (u8) (M2C_FIELD(arg0, u8 *, 0x18148) | 0x80);
    M2C_FIELD(arg0, s32 *, 0x2DC7C) = 0x2000;
    M2C_FIELD(arg0, s8 *, 0x2EA1C) = 0;
    target_021ecc44(arg0, 0x10);
    if (target_021a2b68 != 0) {
        M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    }
}

void ov002_021e45d8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_021a2cc4 = 0;
    target_021a2c7c = M2C_FIELD(arg0, s32 *, 0x21AB4);
    target_02028b6c(M2C_FIELD(arg0, s32 *, 0x21B08), target_021a2c04, M2C_FIELD(arg0, s32 *, 0x21AB8));
    target_020401b0(((void *)arg0) + 0x18128);
    M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
    target_021e72a0(arg0, 1, 0, 1);
    target_021e97e8(arg0, 0, 0U);
    target_02005ba4(((void *)arg0) + 0x120, 0x24);
}

