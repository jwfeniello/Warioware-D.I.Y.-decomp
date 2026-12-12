/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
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
 target_02229764();
 target_02229dc8();
 target_02229e60();
 target_02229ef0();
 target_02229f28();
 target_0222de28();
 target_0222de38();
 target_0222e060();
 target_0222e14c();
 target_0222e1dc();
 target_02230b0c();
 target_02230d00();
 target_02231470();
 target_0223d1e0();
 target_022429e0();
 target_0224312c();
 target_022434d0();
 target_02243524();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_022317a0;
extern M2C_UNK target_02251234;
extern M2C_UNK target_02251248;
extern M2C_UNK target_0225125c;
extern M2C_UNK target_02251270;
extern s8 target_02255728;
extern u8 target_02255718;
extern u8 target_0225571c;
extern u8 target_02255720;
extern u8 target_02255724;
s32 target_0222e1a8();
s32 target_0223e818();
s32 target_022429bc();
u8 target_02229cf4();
void target_0222f9c4();
void target_022300dc();
void target_02230a24();
void target_02230b78();
void target_02230cc4();
void target_02230d80();
void target_02230de8();
void target_02230e24();
void target_02230f84();
void target_022312cc();
void target_02231328();
void target_022314f0();
void target_02231550();

void ov030_02231328_usa_m2c(void) {
    if (((M2C_FIELD(&target_02255724, u8 *, 0) != 0) || (M2C_FIELD(&target_02255724, u8 *, 1) == 0)) && (target_0222e1a8() == 0)) {
        return;
    }
    target_0224312c(0);
    target_02243524(0, 0x15);
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_0222de38(0, 1);
    if (M2C_FIELD(&target_02255724, u8 *, 0) != 0) {
        target_0222de28(target_02230cc4);
        return;
    }
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        target_02243524(1, 1);
        target_0222de28(target_0222f9c4);
        return;
    }
    target_0222de28(target_022300dc);
}

void ov030_02231470_usa_m2c(void) {
    target_02229e60(&target_02251270, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022309c0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if (target_02255718 == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_02230a24);
}

void ov030_02230adc_usa_m2c(void) {
    target_0225571c = 0;
    target_02230b0c();
    target_02229f28(0x21);
    target_0222de28(target_02230b78);
}

void ov030_022310fc_usa_m2c(void) {
    target_02229e60(&target_0225125c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02230d80_usa_m2c(void) {
    target_022429e0(2, 0, 0x15, 8);
    target_022434d0(0, 0x15);
    if (target_02255720 != 0) {
        target_022429e0(2, 1, 1, 8);
        target_022434d0(1, 1);
    }
    target_0222de28(target_02230de8);
}

void ov030_02231424_usa_m2c(void) {
    target_0222e060(&target_022317a0);
    target_02255728 = 0;
    target_02231470();
    target_02229f28(0x1C);
    target_02229494(0);
    target_0223d1e0(0xB);
    target_0222de28(target_022314f0);
}

void ov030_02230f20_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_02230f84);
}

void ov030_022312cc_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((M2C_FIELD(&target_02255724, u8 *, 0) == 0) && (M2C_FIELD(&target_02255724, u8 *, 1) == 1)) {
        target_0222e1dc();
    } else {
        target_0222e14c();
    }
    target_0222de28(target_02231328);
}

void ov030_02231524_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(1);
    target_0222de28(target_02231550);
}

void ov030_02230d00_usa_m2c(void) {
    target_02229e60(&target_02251248, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

s32 ov030_02231404_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_02230de8_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(3);
    target_0222de28(target_02230e24);
}

void ov030_02230b0c_usa_m2c(void) {
    target_02229e60(&target_02251234, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02231270_usa_m2c(void) {
    if (target_0223e818() != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_022312cc);
}

void ov030_02230cc4_usa_m2c(void) {
    target_02230d00();
    target_02229f28(0x20);
    target_02255720 = target_02229cf4(0x3C, -1, 0);
    target_0222de28(target_02230d80);
}

