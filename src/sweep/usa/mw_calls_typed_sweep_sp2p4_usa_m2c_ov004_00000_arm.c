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
 target_01ff81c4();
 target_01ff81fc();
 target_0200136c();
 target_02089fc4();
 target_020b5f70();
extern M2C_UNK target_021f0d98;
extern M2C_UNK target_021f0da0;
s32 target_02001304();

void * ov004_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_020b5f70(arg0, 2, 0x28, target_01ff81c4, target_01ff81fc);
    target_020b5f70(((void *)arg0) + 0x50, 0x28, 0x28, target_01ff81c4, target_01ff81fc);
    target_020b5f70(((void *)arg0) + 0x690, 8, 0x28, target_01ff81c4, target_01ff81fc);
    target_01ff81c4(((void *)arg0) + 0x7D0);
    M2C_FIELD(arg0, s32 *, 0x8C4) = 0;
    return arg0;
}

void ov004_021de674_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200136c(&target_021f0d98);
    M2C_FIELD(arg0, s32 *, 0x8C4) = target_02001304(&target_021f0da0, 0);
    target_02089fc4(((void *)arg0) + 0x8BC, M2C_FIELD(arg0, s32 *, 0x8C4));
}

