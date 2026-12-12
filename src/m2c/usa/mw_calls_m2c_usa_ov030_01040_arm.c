/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
#define LoadBgCharDataE target_02091e44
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


 target_02229e60();
 target_0222de28();
 target_0222de88();
 target_02235b74();
 target_0223731c();
 target_0223b9c8();
 target_0223c5d8();
 target_0223d1e0();
 target_0223e7c0();
extern M2C_UNK target_0209182c;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK target_02251474;
extern M2C_UNK target_0225148c;
extern M2C_UNK target_022514a4;
extern M2C_UNK target_0225574c;
s32 target_02235af0();
s32 target_0223e804();
s32 target_02243cbc();
s32 target_02243cfc();
s32 target_02243d3c();
s32 target_02244b80();
u32 target_0208f7e8();
void target_02235ff4();
void target_02236f74();
void target_0223703c();
void target_02237838();

void ov030_02237858_usa_m2c(s8 arg0) {
    M2C_FIELD(&target_0225574c, s8 *, 1) = arg0;
}

void ov030_022377f8_usa_m2c(void) {
    if (target_0223e804() != 0) {
        return;
    }
    target_0223d1e0(6);
    target_0223e7c0();
    target_0223b9c8(M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0xC));
    target_0222de28(target_02237838);
}

void ov030_02237888_usa_m2c(void) {
    target_02229e60(&target_02251474, &LoadBgCharDataE);
    target_02229e60(&target_0225148c, &target_0209182c);
    target_02229e60(&target_022514a4, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02235870_usa_m2c(void) {
    if ((M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0x38) == 0) && (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x45) == 0)) {
        if (target_02235af0() != 0) {
            return;
        }
        if (target_02243cbc(1) != 0) {
            target_02235b74(M2C_FIELD(&target_0225574c, u8 *, 0));
            return;
        }
        if (target_02243cbc(2) != 0) {
            target_0223d1e0(7);
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s8 *, 0x40) = 0xD;
            target_0222de28(target_02235ff4);
            return;
        }
        if (target_02243cfc(0x200) != 0) {
            if (M2C_FIELD(&target_0225574c, u16 *, 4) == 0x91) {
                if (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) != 0) {
                    return;
                }
                target_0223d1e0(9);
                M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 1U;
                return;
            }
            target_0223d1e0(0x13);
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0x38) = target_02244b80(0, target_0223703c, 0, 0x78);
            return;
        }
        if (target_02243d3c(0x200) != 0) {
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 0U;
            return;
        }
        if (target_02243cfc(0x100) != 0) {
            if (M2C_FIELD(&target_0225574c, u16 *, 4) == 0) {
                if (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) != 0) {
                    return;
                }
                target_0223d1e0(9);
                M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 1U;
                return;
            }
            target_0223d1e0(0x13);
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0x38) = target_02244b80(0, target_02236f74, 0, 0x78);
            return;
        }
        if (target_02243d3c(0x100) != 0) {
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 0U;
            return;
        }
        if (target_02243cfc(0x40) != 0) {
            target_0223731c(1);
            return;
        }
        if (target_02243d3c(0x40) != 0) {
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 0U;
            return;
        }
        if (target_02243cfc(0x80) != 0) {
            target_0223731c(3);
            return;
        }
        if (target_02243d3c(0x80) != 0) {
            M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x47) = 0U;
            return;
        }
        if (target_02243cfc(0x20) != 0) {
            target_0223731c(0);
            return;
        }
        if (target_02243cfc(0x10) == 0) {
            return;
        }
        target_0223731c(2);
    }
}

s32 ov030_02236f0c_usa_m2c(u8 arg0) {
    s32 var_r1;
    u32 var_r0;

    var_r0 = target_0208f7e8(M2C_FIELD(&target_0225574c, u16 *, 4), 0x1D);
    var_r1 = 0;
loop_1:
    if (var_r0 == arg0) {
        return var_r1;
    }
    var_r1 += 1;
    var_r0 += 1;
    if (var_r1 >= 4) {
        return -1;
    }
    goto loop_1;
}

void ov030_0223579c_usa_m2c(void) {
    s32 sp0;

    target_0223c5d8();
    target_0222de88(0, &sp0);
    if (sp0 != 0) {
        return;
    }
    M2C_FIELD(&target_0225574c, s16 *, 4) = 0;
    M2C_FIELD(&target_0225574c, s8 *, 0) = 0;
    M2C_FIELD(&target_0225574c, s8 *, 2) = 0;
}

