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
 target_0200136c();
 target_02007994();
 target_020079c0();
 target_02007a58();
extern M2C_UNK target_020b803c;
extern M2C_UNK target_020c20f0;

void main_02040c04_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200136c(&target_020c20f0);
    target_020079c0(((void *)arg0) + 0xDC);
    target_02007994(((void *)arg0) + 0xDC, 0xB0);
    target_02007a58(((void *)arg0) + 0xDC, M2C_FIELD(&target_020b803c, s32 *, 4), 0);
}

