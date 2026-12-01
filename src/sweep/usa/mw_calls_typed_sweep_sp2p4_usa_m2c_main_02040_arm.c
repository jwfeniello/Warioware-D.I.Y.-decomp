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
 target_02008c18();
 target_0200feb4();
 target_02011758();
 target_02011f90();
 target_02035084();
 target_02039e10();
 target_02045d24();
 target_02046ad8();
 target_020b5f70();
M2C_UNK target_0204f474();
extern M2C_UNK target_020c295c;
extern M2C_UNK target_020c2afc;
extern M2C_UNK target_020c2b5c;
extern M2C_UNK target_020c2bcc;
void target_02012898();
void target_0204d470();

void * main_0204d474_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0xCA54);
    target_02035084(arg0, &target_020c295c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    target_02008c18(((void *)arg0) + 0x24D8);
    target_0200feb4(((void *)arg0) + 0x24EC);
    target_020b5f70(((void *)arg0) + 0x25C4, 0x64, 0x170, target_02011758, target_02012898);
    target_02039e10(((void *)arg0) + 0xB584);
    target_02011758(((void *)arg0) + 0xB714);
    target_02045d24(((void *)arg0) + 0xB884);
    target_02011f90(((void *)arg0) + 0xBC74);
    target_02046ad8(((void *)arg0) + 0xBD50);
    target_020b5f70(((void *)arg0) + 0xC060, 0x5B, 0x1C, target_0204f474, target_0204d470);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC05C) = -1;
    return arg0;
}

