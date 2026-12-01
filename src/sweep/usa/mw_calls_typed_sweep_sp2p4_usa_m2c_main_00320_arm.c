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
 target_02089b04();
u16 * target_02088374();

void main_0200aa2c_usa_m2c_sweep_sp2p4_byte(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x78) = arg1;
    if ((s32) M2C_FIELD(arg0, s16 *, 0x78) < 0) {
        return;
    }
    target_02089b04(((void *)arg0) + 0x20, target_02088374(M2C_FIELD(arg0, s32 *, 0x1C), (u16) arg1));
    M2C_FIELD(arg0, s32 *, 0x2C) = 1;
}

