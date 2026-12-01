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
 target_0200138c();
 target_02005b54();
 target_02005f30();
 target_0200604c();
 target_02008c18();
 target_02009380();
 target_0200e360();
 target_0200e460();
 target_0200e4a4();
 target_0200ea20();
 target_0200ee2c();
 target_0200feb4();
 target_02011960();
 target_02011f90();
 target_0201683c();
 target_02016854();
 target_020168f8();
 target_020176c4();
 target_0202c25c();
 target_02035084();
 target_02037bd4();
 target_02038ca0();
 target_02039e10();
 target_0203a888();
 target_020b5f70();
 target_021e08e0();
 target_021e2c6c();
 target_021e2d8c();
 target_021e2f18();
 target_021e3118();
 target_021e3244();
M2C_UNK target_02011758();
M2C_UNK target_02012898();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5710;
extern M2C_UNK target_021e5978;
extern M2C_UNK target_021e59d8;
extern M2C_UNK target_021e5a48;
extern M2C_UNK target_021e63a4;
extern M2C_UNK target_021e64e4;
extern M2C_UNK target_021e64f4;
extern M2C_UNK target_021e6504;
extern s32 target_021a2bec;
extern s32 target_021a2c34;
s32 target_0200c3cc();
s32 target_02039df4();

void * ov008_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x3B19C);
    target_02035084(arg0, &target_021e5710);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    target_020b5f70(((void *)arg0) + 0x224D8, 2, 0x28, target_01ff81c4, target_01ff81fc);
    target_01ff81c4(((void *)arg0) + 0x22528);
    target_020b5f70(((void *)arg0) + 0x22550, 4, 0x28, target_01ff81c4, target_01ff81fc);
    target_02008c18(((void *)arg0) + 0x225F0);
    target_02008c18(((void *)arg0) + 0x22604);
    target_02008c18(((void *)arg0) + 0x22618);
    target_02008c18(((void *)arg0) + 0x2262C);
    target_02008c18(((void *)arg0) + 0x22640);
    target_02005b54(((void *)arg0) + 0x22654);
    target_02005b54(((void *)arg0) + 0x2265C);
    target_02005b54(((void *)arg0) + 0x22664);
    target_0200feb4(((void *)arg0) + 0x2266C);
    target_020b5f70(((void *)arg0) + 0x22744, 0xB, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x23714);
    target_020b5f70(((void *)arg0) + 0x237EC, 0xD, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x24A9C);
    target_020b5f70(((void *)arg0) + 0x24B74, 5, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x252A4);
    target_020b5f70(((void *)arg0) + 0x2537C, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x2593C);
    target_020b5f70(((void *)arg0) + 0x25A14, 0x12, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x273F4);
    target_020b5f70(((void *)arg0) + 0x274CC, 0x22, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x2A5AC);
    target_020b5f70(((void *)arg0) + 0x2A684, 0x30, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x2EB84);
    target_020b5f70(((void *)arg0) + 0x2EC5C, 8, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x2F7DC);
    target_02039e10(((void *)arg0) + 0x2F8B4);
    target_02011f90(((void *)arg0) + 0x2FA44);
    target_0201683c(((void *)arg0) + 0x2FB44);
    target_0203a888(((void *)arg0) + 0x2FB50);
    M2C_FIELD(arg0, s32 *, 0x224C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x224CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x224D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x224D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2FB24) = -1;
    return arg0;
}

void ov008_021e0e6c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_021e08e0();
    switch (target_021a2c34) {
    case 0:
        target_0200604c(&target_020ca010, 0x16);
        if (target_02039df4() != 0) {
            target_02005f30(&target_020ca010, 0x161);
        }
        break;
    case 1:
        target_0200604c(&target_020ca010, 0x17);
        if (target_02039df4() != 0) {
            target_02005f30(&target_020ca010, 0x162);
        }
        break;
    case 2:
        target_0200604c(&target_020ca010, 0x18);
        if (target_02039df4() != 0) {
            target_02005f30(&target_020ca010, 0x163);
        }
        break;
    }
    target_0200e360(((void *)arg0) + 0xC84);
    target_0200e360(((void *)arg0) + 0x237EC);
    target_0200e360(((void *)arg0) + 0x23C3C);
    target_0200e360(((void *)arg0) + 0x23DAC);
    target_0200e360(((void *)arg0) + 0x23F1C);
    target_0200e360(((void *)arg0) + 0x2408C);
    target_0200e360(((void *)arg0) + 0x241FC);
}

void ov008_021e0f7c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        target_0202c25c(&target_021a2d24);
    }
    target_02011960((void *) ((M2C_FIELD(arg0, s32 *, 0x2FB24) * 0x170) + (s32) (((void *)arg0) + 0x24B74)), 0, 0);
    M2C_FIELD(arg0, s32 *, 0x2FB24) = -1;
    target_021e2c6c(arg0);
    target_021e2d8c(arg0);
    target_021e2f18(arg0);
    target_021e3118(arg0);
    target_021e3244(arg0);
    target_02038ca0(arg0, ((void *)arg0) + 0x22528, target_0200c3cc(&target_021a2760, target_021a2c34 + 0x3000B));
}

void ov008_021e1748_usa_m2c_sweep_sp2p4_natural(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x2FB24) != -1) {
        return;
    }
    if (target_021a2bec == M2C_FIELD(arg1, u8 *, 0xBC)) {
        return;
    }
    target_02037bd4(arg0, arg1, 0, 0, 0);
    target_021a2bec = (s32) M2C_FIELD(arg1, u8 *, 0xBC);
    target_021e2d8c(arg0);
    target_021e2f18(arg0);
    target_021e3118(arg0);
    target_021e3244(arg0);
    target_02016854(arg0 + 0x2FB44, (target_021a2bec * 0x28) + (s32) (arg0 + 0x224D8), 0x27, 1);
    target_020168f8(arg0 + 0x2FB44);
}

void ov008_021e209c_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    target_0200ea20(arg0 + 0x2FB50, 0);
    target_0200136c(&target_021e63a4);
    switch (target_021a2c34) {
    case 0:
        target_02009380(&target_021a0ad0, &target_021e64e4, 0, 0);
        break;
    case 1:
        target_02009380(&target_021a0ad0, &target_021e64f4, 0, 0);
        break;
    case 2:
        target_02009380(&target_021a0ad0, &target_021e6504, 0, 0);
        break;
    }
    target_0200ea20(arg0 + 0x252A4, 1);
    target_0200ee2c(arg0 + 0x237EC, 1);
    target_0200e460(arg0 + 0x237EC);
    target_0200ea20(arg0 + 0x23C3C, 1);
    target_0200ea20(arg0 + 0x23DAC, 1);
    target_0200e4a4(arg0 + 0x23C3C);
    M2C_FIELD(arg0, u8 *, 0x23C68) = (u8) ((M2C_FIELD(arg0, u8 *, 0x23C68) & ~1) | 1);
    target_0200e460(arg0 + 0x23C3C);
    target_02038ca0(arg0, arg0 + 0x22528, target_0200c3cc(&target_021a2760, target_021a2c34 + 0x3000B));
    target_020176c4(arg0 + 0x22E4, target_0200c3cc(&target_021a2760, target_021a2c34 + 0x40003));
}

