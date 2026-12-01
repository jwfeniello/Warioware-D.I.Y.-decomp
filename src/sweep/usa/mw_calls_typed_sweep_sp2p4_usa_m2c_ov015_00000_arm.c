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
 target_0200138c();
 target_02005b54();
 target_02008c18();
 target_02008c44();
 target_0200feb4();
 target_02011bc0();
 target_02011f90();
 target_0201683c();
 target_02035084();
 target_02039e10();
 target_0203a888();
 target_02046ad8();
 target_020b5f70();
M2C_UNK target_02011758();
M2C_UNK target_02011b58();
M2C_UNK target_02012898();
M2C_UNK target_020129c0();
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK target_021e33f8;
extern M2C_UNK target_021e3468;

void * ov015_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x21AA8);
    target_02035084(arg0, &target_021e316c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &target_021e3468;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e33f8;
    target_01ff81c4(((void *)arg0) + 0x124D8);
    target_01ff81c4(((void *)arg0) + 0x12500);
    target_0201683c(((void *)arg0) + 0x12528);
    target_02008c18(((void *)arg0) + 0x12534);
    target_02008c18(((void *)arg0) + 0x12548);
    target_02008c18(((void *)arg0) + 0x1255C);
    target_020b5f70(((void *)arg0) + 0x12570, 2, 0x14, target_02008c18, target_02008c44);
    target_02008c18(((void *)arg0) + 0x12598);
    target_02005b54(((void *)arg0) + 0x125AC);
    target_02011bc0(((void *)arg0) + 0x125B4);
    target_020b5f70(((void *)arg0) + 0x1269C, 2, 0x174, target_02011b58, target_020129c0);
    target_0200feb4(((void *)arg0) + 0x12984);
    target_020b5f70(((void *)arg0) + 0x12A5C, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x1301C);
    target_020b5f70(((void *)arg0) + 0x130F4, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x136B4);
    target_020b5f70(((void *)arg0) + 0x1378C, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x13A6C);
    target_020b5f70(((void *)arg0) + 0x13B44, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x13E24);
    target_020b5f70(((void *)arg0) + 0x13EFC, 0x11, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x1576C);
    target_020b5f70(((void *)arg0) + 0x15844, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x15B24);
    target_020b5f70(((void *)arg0) + 0x15BFC, 2, 0x170, target_02011758, target_02012898);
    target_02039e10(((void *)arg0) + 0x15EDC);
    target_02011f90(((void *)arg0) + 0x1606C);
    target_02046ad8(((void *)arg0) + 0x16148);
    target_0203a888(((void *)arg0) + 0x16454);
    M2C_FIELD(arg0, s32 *, 0x124C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x124CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x124D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x124D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x21AA0) = 0;
    M2C_FIELD(arg0, s32 *, 0x21AA4) = 0;
    return arg0;
}

