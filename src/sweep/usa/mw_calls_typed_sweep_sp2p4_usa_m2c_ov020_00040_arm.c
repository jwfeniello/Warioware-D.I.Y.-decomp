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
 target_0208c3b0();
 target_0208c3f0();
extern s32 target_020c0b70;
s32 target_020b3f68();
void * target_02005950();

s32 ov020_021e1980_usa_m2c_sweep_sp2p4_byte(M2C_UNK *arg0) {
    void *var_r0;

    if (M2C_FIELD(arg0, s32 *, 0x814) != 1) {
        var_r0 = ((void *)arg0) + 0x808;
    } else {
        var_r0 = target_02005950(arg0, 0);
    }
    if (M2C_FIELD(var_r0, u16 *, 4) != 0) {
        return 1;
    }
    return 0;
}

void ov020_021e41c4_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    target_0208c3f0(arg0 + 0x411C8, (u16) target_020b3f68(target_020c0b70 << 8, 0x78));
    target_0208c3b0(arg0 + 0x411C8, 0xFFFF, (target_020b3f68(target_020c0b70 * 0x180, 0x78) - 0x180) & ~0x3F);
    target_0208c3f0(arg0 + 0x411D0, (u16) target_020b3f68(target_020c0b70 << 8, 0x78));
    target_0208c3b0(arg0 + 0x411D0, 0xFFFF, (target_020b3f68(target_020c0b70 * 0x180, 0x78) - 0x180) & ~0x3F);
}

