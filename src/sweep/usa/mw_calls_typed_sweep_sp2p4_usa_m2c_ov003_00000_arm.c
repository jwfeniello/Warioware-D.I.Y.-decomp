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
 target_0200138c();
 target_0200feb4();
 target_02011f90();
 target_02035084();
 target_02043ae4();
 target_02045d24();
 target_020b5f70();
extern M2C_UNK target_02011758;
extern M2C_UNK target_02012898;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021dfa6c;
extern M2C_UNK target_021dfbbc;
extern M2C_UNK target_021dfc1c;
extern M2C_UNK target_021dfc8c;
extern s32 target_021a2cbc;
s32 target_0200c3cc();

void * ov003_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x4C68);
    target_02035084(arg0, &target_021dfa6c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfbbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C68) = &target_021dfc8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfc1c;
    target_0200feb4(((void *)arg0) + 0x24D8);
    target_020b5f70(((void *)arg0) + 0x25B0, 9, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x32A0);
    target_020b5f70(((void *)arg0) + 0x3378, 0xE, 0x170, &target_02011758, &target_02012898);
    target_02011f90(((void *)arg0) + 0x4798);
    target_02045d24(((void *)arg0) + 0x4874);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4C64) = 1;
    return arg0;
}

void ov003_021df3c0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x4C64) == 0) {
        switch (target_021a2cbc) {
        case 0:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220003));
            return;
        case 1:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220004));
            return;
        case 2:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220005));
            return;
        }
    } else {
        switch (target_021a2cbc) {
        case 0:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220001));
            return;
        case 1:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220002));
            return;
        case 2:
            target_02043ae4(((void *)arg0) + 0x23E8, target_0200c3cc(&target_021a2760, 0x220006));
            return;
        }
    }
}

