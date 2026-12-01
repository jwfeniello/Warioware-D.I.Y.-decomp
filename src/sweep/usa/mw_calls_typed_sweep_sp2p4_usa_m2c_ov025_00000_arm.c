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
 target_02008fac();
 target_0200aa6c();
 target_0200ea20();
 target_02011758();
 target_02012898();
 target_020b5f70();
 target_021de4e0();
 target_021efc74();
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021efe54;
extern M2C_UNK target_021f0504;
extern M2C_UNK target_021f0564;
extern M2C_UNK target_021f0664;

void * ov025_021e8080_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x44FFC);
    target_021de4e0(arg0, &target_021efe54);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f0504;
    M2C_FIELD(arg0, M2C_UNK **, 0x44FFC) = &target_021f0664;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f0564;
    target_01ff81c4(((void *)arg0) + 0x4231C);
    target_020b5f70(((void *)arg0) + 0x42344, 5, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x423A8, 5, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x4240C, 0xA, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x424D4, 0xA, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x4259C, 0xA, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x42664, 0xA, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x4272C, 6, 0x14, target_02008c18, target_02008c44);
    target_02008c18(((void *)arg0) + 0x427A4);
    target_02008c18(((void *)arg0) + 0x427B8);
    target_02008c18(((void *)arg0) + 0x427CC);
    target_02008c18(((void *)arg0) + 0x427E0);
    target_02008c18(((void *)arg0) + 0x427F4);
    target_02008c18(((void *)arg0) + 0x42808);
    target_02008c18(((void *)arg0) + 0x4281C);
    target_02008c18(((void *)arg0) + 0x42830);
    target_02008c18(((void *)arg0) + 0x42844);
    target_02008c18(((void *)arg0) + 0x42858);
    target_02008c18(((void *)arg0) + 0x4286C);
    target_02008c18(((void *)arg0) + 0x42880);
    target_02008c18(((void *)arg0) + 0x42894);
    target_02008c18(((void *)arg0) + 0x428A8);
    target_02008c18(((void *)arg0) + 0x428BC);
    target_02008c18(((void *)arg0) + 0x428D0);
    target_02008c18(((void *)arg0) + 0x428E4);
    target_02008c18(((void *)arg0) + 0x428F8);
    target_020b5f70(((void *)arg0) + 0x4290C, 3, 0x170, target_02011758, target_02012898);
    target_02011758(((void *)arg0) + 0x42D5C);
    target_02011758(((void *)arg0) + 0x42ECC);
    target_02011758(((void *)arg0) + 0x4303C);
    target_02011758(((void *)arg0) + 0x431AC);
    target_02011758(((void *)arg0) + 0x4331C);
    target_02011758(((void *)arg0) + 0x4348C);
    target_02011758(((void *)arg0) + 0x435FC);
    target_02011758(((void *)arg0) + 0x4376C);
    target_02011758(((void *)arg0) + 0x438DC);
    target_02011758(((void *)arg0) + 0x43A4C);
    target_02011758(((void *)arg0) + 0x43BBC);
    target_02011758(((void *)arg0) + 0x43D2C);
    target_020b5f70(((void *)arg0) + 0x43E9C, 3, 0x170, target_02011758, target_02012898);
    target_020b5f70(((void *)arg0) + 0x442EC, 9, 0x170, target_02011758, target_02012898);
    target_02005b54(((void *)arg0) + 0x44FF0);
    M2C_FIELD(arg0, s32 *, 0x422EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x422FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x42300) = 0;
    M2C_FIELD(arg0, s32 *, 0x42304) = 0;
    M2C_FIELD(arg0, s32 *, 0x42308) = 0;
    M2C_FIELD(arg0, s32 *, 0x4230C) = 0;
    M2C_FIELD(arg0, s32 *, 0x42310) = 0;
    M2C_FIELD(arg0, s32 *, 0x42314) = 0;
    M2C_FIELD(arg0, s32 *, 0x42318) = 0;
    M2C_FIELD(arg0, s8 *, 0x44FE1) = 1;
    return arg0;
}

void ov025_021ece7c_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    target_021efc74();
    if (temp_r4 >= 0xE) {
        target_0200ea20(((void *)arg0) + 0x431AC, 1);
        target_0200ea20(((void *)arg0) + 0x4331C, 1);
    }
    if ((temp_r4 >= 6) && (temp_r4 <= 0x5A)) {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x4281C);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x42830);
        M2C_FIELD(arg0, u8 *, 0x44FE0) = 0U;
    } else if (M2C_FIELD(arg0, u8 *, 0x44FE0) != 0) {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x4286C);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x42880);
    } else {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x427CC);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x427E0);
    }
    if (temp_r4 < 0x51) {
        return;
    }
    target_0200aa6c(((void *)arg0) + 0x43104, 0xE);
}

void ov025_021ecf90_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    target_021efc74();
    if ((temp_r4 >= 6) && (temp_r4 <= 0x5A)) {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x42844);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x42858);
        M2C_FIELD(arg0, u8 *, 0x44FE0) = 0U;
    } else if (M2C_FIELD(arg0, u8 *, 0x44FE0) != 0) {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x4286C);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x42880);
    } else {
        target_02008fac(&target_021a0af8, 0, ((void *)arg0) + 0x427CC);
        target_02008fac(&target_021a0b48, 0, ((void *)arg0) + 0x427E0);
    }
    if (temp_r4 <= 0x10) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x4272C);
    } else if (temp_r4 <= 0x11) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x42740);
    } else if (temp_r4 <= 0x12) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x42754);
    } else if (temp_r4 <= 0x51) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x42768);
    } else if (temp_r4 <= 0x52) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x4277C);
    } else if (temp_r4 <= 0x53) {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x42790);
    } else {
        target_02008fac(&target_021a0ae4, 0, ((void *)arg0) + 0x4272C);
    }
    if (temp_r4 < 0x4C) {
        return;
    }
    target_0200aa6c(((void *)arg0) + 0x42E24, (s16) (M2C_FIELD(arg0, s32 *, 0x411F4) + 0x1D));
}

