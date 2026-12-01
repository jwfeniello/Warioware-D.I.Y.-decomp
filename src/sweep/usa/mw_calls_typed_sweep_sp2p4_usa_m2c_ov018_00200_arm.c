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
 target_0202e688();
 target_020346e8();
 target_02037bd4();
 target_02038880();
 target_021f1d08();
 target_021f3560();
 target_021f374c();
 target_021f38f0();
 target_021f4584();
 target_021f5ba0();
 target_021f66a4();
 target_021f6df4();
 target_021f6f18();
extern M2C_UNK target_021a2760;
extern s32 target_021a2bfc;
extern void *target_021a2c1c;
s32 target_0200c3cc();

void ov018_021efac8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r1;

    target_02011960((target_021a2bfc * 0x170) + (((void *)arg0) + 0xE66C), 0, 0);
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x1C604);
    target_021a2bfc = temp_r1;
    target_021f6df4(arg0, temp_r1, 0);
    target_020346e8(((void *)arg0) + 0x1C5E4, target_021a2bfc << 5);
    target_021f66a4(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void ov018_021efb48_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_021f4584();
    target_0202e688((target_021a2bfc * 0x114) + (s32) (target_021a2c1c + 7));
    target_021f6f18(arg0);
    target_021f3560(arg0);
    target_021f5ba0(arg0, target_021a2bfc);
    target_021f38f0(arg0);
    target_021f374c(arg0);
    target_0200ea20(((void *)arg0) + 0xB844, 0);
    target_0200ea20(((void *)arg0) + 0xBD6C, 1);
    M2C_FIELD(arg0, u8 *, 0xA854) = (u8) (M2C_FIELD(arg0, u8 *, 0xA854) & ~0x80);
    target_02005ba4(((void *)arg0) + 0x25A0, 0x24);
}

void ov018_021f1c64_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_02038880(arg0, 1, 0, 0x1E, 0x15, 9, 2, 0xC, 2, ((void *)arg0) + 0x2500, target_0200c3cc(&target_021a2760, 0x160009), 0x220, 0, 1, 2, 0xB, 0xC);
    target_021f1d08(arg0);
}

