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
 target_0202a4c8();
 target_0203a2dc();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c90;

void ov016_021e07a8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    switch (target_021a2c90) {
    case 0:
        target_0203a2dc(((void *)arg0) + 0xC144, 5);
        return;
    case 1:
        target_0203a2dc(((void *)arg0) + 0xC144, 0xC);
        return;
    case 2:
        target_0203a2dc(((void *)arg0) + 0xC144, 0x13);
        return;
    }
}

void ov016_021e0984_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0202a4c8(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB48), 3);
    switch (target_021a2c90) {
    case 0:
        target_0203a2dc(((void *)arg0) + 0xC144, 7);
        return;
    case 1:
        target_0203a2dc(((void *)arg0) + 0xC144, 0xE);
        return;
    case 2:
        target_0203a2dc(((void *)arg0) + 0xC144, 0x15);
        return;
    }
}

