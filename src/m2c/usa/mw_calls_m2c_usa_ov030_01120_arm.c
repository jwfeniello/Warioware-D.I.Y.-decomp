/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
#define LoadBgCharDataE target_02091e44
#define InitProfileSprites target_02238fe0
#define LoadNetworkProfile target_0223c9fc
#define InitSetupWindow target_0223e494
/* NAMES END */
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


 target_02229494();
 target_02229564();
 target_02229764();
 target_02229820();
 target_02229cf4();
 target_02229dc8();
 target_02229e60();
 target_02229ea0();
 target_02229ef0();
 target_02229f28();
 target_0222a320();
 target_0222a37c();
 target_0222de28();
 target_0222de38();
 target_0222de74();
 target_0222e4a0();
 target_0222e50c();
 target_02238574();
 target_022389f4();
 target_02238ed0();
 InitProfileSprites();
 target_02239650();
 target_0223c0e8();
 target_0223c11c();
 target_0223c150();
 LoadNetworkProfile();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
 target_022429e0();
 target_0224312c();
 target_02243524();
extern M2C_UNK target_0209182c;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK target_022514e0;
extern M2C_UNK target_022514f4;
extern M2C_UNK target_0225150c;
extern M2C_UNK target_02251524;
extern M2C_UNK target_02251538;
extern M2C_UNK target_02251550;
extern M2C_UNK target_02251568;
extern M2C_UNK target_0225576c;
extern u8 target_02255764;
extern u8 target_02255768;
s32 target_022297dc();
s32 target_0222e530();
s32 target_0223c250();
s32 target_022429bc();
void * target_0223c5d8();
void * target_022438b4();
void target_02231fac();
void target_02237aa8();
void target_0223861c();
void target_022386b0();
void target_02238760();
void target_022387f4();
void target_02238940();
void target_02238a9c();
void target_02238b2c();
void target_022390e8();
void target_02239bb0();

void ov030_02238574_usa_m2c(void) {
    target_02229e60(&target_022514f4, &LoadBgCharDataE);
    target_02229e60(&target_0225150c, &target_0209182c);
    target_02229e60(&target_02251524, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022389f4_usa_m2c(void) {
    target_02229e60(&target_02251538, &LoadBgCharDataE);
    target_02229e60(&target_02251550, &target_0209182c);
    target_02229e60(&target_02251568, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238e70_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x20, 4);
    M2C_FIELD(&target_0225576c, void **, 4) = temp_r0;
    M2C_FIELD(temp_r0, s8 *, 0x1D) = 0;
    target_02238ed0();
    target_0222a320(1);
    target_02229cf4(0x2F, -1, 0);
    target_02229ea0(0);
    InitProfileSprites();
    target_02239650();
    target_0222de28(target_022390e8);
}

void ov030_0223832c_usa_m2c(void) {
    target_02229e60(&target_022514e0, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238780_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_02255764 == 0) {
        target_02229764();
    }
    if (target_02255764 == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x14, 8);
    target_0222de28(target_022387f4);
}

void ov030_02238518_usa_m2c(void) {
    target_02255764 = 0;
    target_02238574();
    target_0222a37c();
    target_02229cf4(0x37, -1, 0);
    target_02229ea0(2);
    target_02229f28(0x24);
    target_02229494(0);
    target_0223d1e0(0xB);
    target_0222de28(target_0223861c);
}

void ov030_022388bc_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_0222e530();
    switch (temp_r0) {
    case 1:
        target_02255764 = 1;
        target_0222de28(target_02238760);
        return;
    case 4:
        target_02255764 = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        target_02229820();
        target_0222de28(target_02238940);
        return;
    }
}

void ov030_022387f4_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255764 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_02229564();
    target_0224312c(0);
    if (target_02255764 == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255764 == 0) {
        target_0222e50c();
        target_0222de38(2, 1);
        target_0222de28(target_02239bb0);
        return;
    }
    target_0222de38(0, 0);
    target_0222de28(target_02237aa8);
}

void ov030_02238670_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_0222e4a0();
    target_02229ef0(1);
    target_0222de28(target_022386b0);
}

void ov030_0223898c_usa_m2c(void) {
    M2C_FIELD(&target_02255768, s16 *, 2) = 0;
    M2C_FIELD(&target_02255768, u8 *, 0) = 0;
    target_022389f4();
    target_02229cf4(0x33, -1, 0);
    target_0222a37c();
    target_02229ea0(2);
    target_02229f28(0x33);
    target_02229494(0);
    target_0223c0e8();
    target_0223c150();
    target_0223d1e0(0xA);
    target_0222de28(target_02238a9c);
}

void ov030_02238d58_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    do {

    } while (target_0223c250() == 0);
    target_02229564();
    target_0224312c(0);
    target_02229dc8();
    target_02243524(1, 1);
    target_02243524(0, 0x15);
    if (target_02255768 != 1) {
        target_0223c11c();
        LoadNetworkProfile(M2C_FIELD(target_0223c5d8(), u8 *, 0xF4));
        target_0222de38(2, 1);
        target_0222de28(target_02239bb0);
        return;
    }
    target_0222de38(0, 1);
    target_0222de74(0, 0);
    target_0222de28(target_02231fac);
}

void ov030_02238af0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(1);
    target_0222de28(target_02238b2c);
}

s32 ov030_022384f8_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

