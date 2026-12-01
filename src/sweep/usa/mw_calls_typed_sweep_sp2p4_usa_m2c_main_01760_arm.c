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
 target_0200ef78();
 target_0200f144();
 target_0203c8e4();

void main_0203bc50_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 0xB4DC) = (s32) M2C_FIELD(arg1, u8 *, 0xBC);
    target_0203c8e4(arg0, 0);
    target_02005ba4(((void *)arg0) + 0x6D8, 0x16);
}

void main_0203c8e4_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        target_0200ef78(((void *)arg0) + 0xB080, (M2C_FIELD(arg0, s32 *, 0xB4DC) * 0x170) + (s32) (((void *)arg0) + 0x7870));
        return;
    }
    target_0200f144(((void *)arg0) + 0xB080, (M2C_FIELD(arg0, s32 *, 0xB4DC) * 0x170) + (s32) (((void *)arg0) + 0x7870), 8, 4);
}

