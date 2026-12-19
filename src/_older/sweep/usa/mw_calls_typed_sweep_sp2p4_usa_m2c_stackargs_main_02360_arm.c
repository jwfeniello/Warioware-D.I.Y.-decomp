/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiRedirectConnection main_02057dc8_usa_m2c_stackargs_sweep_sp2p4_byte
#define gsifree target_0205122c
#define ghiFreeBuffer target_02056ee4
#define str_https_020c4400 target_020c4400
#define strncmp target_020ab684
#define ghiPostCleanupState target_0205ada4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_021ccd6c;
extern s8 str_https_020c4400;
s32 target_0205a618(void *);
s32 strncmp(s8 *, M2C_UNK *, s32);
void target_02050014(s32);
void target_02050028(s32, s32);
void target_020505c4(void);
void gsifree(void *);
void ghiFreeBuffer(void *);
void target_02057304(void *);
void target_02057564(void);
void target_02057568(void);
void target_0205a620(s32 *);
void ghiPostCleanupState(void *);

s32 main_02057bc0_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
    M2C_UNK (*temp_r2)(void *, void *);
    s32 *temp_r0_2;
    s32 temp_r0;
    s32 temp_r1;

    if (arg0 == NULL) {
        return 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        return 0;
    }
    temp_r1 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r1 < 0) {
        return 0;
    }
    if (temp_r1 >= (s32) M2C_FIELD(&target_021ccd6c, s32 *, 0)) {
        return 0;
    }
    target_02057564();
    gsifree(M2C_FIELD(arg0, void **, 0x14));
    gsifree(M2C_FIELD(arg0, void **, 0x18));
    gsifree(M2C_FIELD(arg0, void **, 0x24));
    gsifree(M2C_FIELD(arg0, void **, 0x2C));
    gsifree(M2C_FIELD(arg0, void **, 0x12C));
    gsifree(M2C_FIELD(arg0, void **, 0x188));
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_r0 != -1) {
        target_02050028(temp_r0, 2);
        target_02050014(M2C_FIELD(arg0, s32 *, 0x4C));
    }
    ghiFreeBuffer(((void *)arg0) + 0x54);
    ghiFreeBuffer(((void *)arg0) + 0x78);
    ghiFreeBuffer(((void *)arg0) + 0x9C);
    ghiFreeBuffer(((void *)arg0) + 0xC0);
    ghiFreeBuffer(((void *)arg0) + 0xE4);
    if (M2C_FIELD(arg0, s32 *, 0x164) != 0) {
        ghiPostCleanupState(arg0);
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 **, 0x160);
    if ((temp_r0_2 != NULL) && (target_0205a618(temp_r0_2) != 0)) {
        target_0205a620(M2C_FIELD(arg0, s32 **, 0x160));
        M2C_FIELD(arg0, s32 **, 0x160) = NULL;
    }
    if (M2C_FIELD(arg0, s32 *, 0x198) != 0) {
        temp_r2 = M2C_FIELD(arg0, M2C_UNK (**)(void *, void *), 0x1A4);
        if (temp_r2 != NULL) {
            temp_r2(arg0, ((void *)arg0) + 0x190);
        }
        M2C_FIELD(arg0, s32 *, 0x198) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(&target_021ccd6c, s32 *, 4) = (s32) (M2C_FIELD(&target_021ccd6c, s32 *, 4) - 1);
    target_02057568();
    return 1;
}

void ghiRedirectConnection(void *arg0) {
    M2C_UNK (*temp_r2)(void *, void *);

    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    if (M2C_FIELD(arg0, void **, 0x1B0) != NULL) {
        target_020505c4();
        gsifree(M2C_FIELD(arg0, void **, 0x1B0));
        M2C_FIELD(arg0, void **, 0x1B0) = NULL;
    }
    gsifree(M2C_FIELD(arg0, s32 **, 0x14));
    M2C_FIELD(arg0, s32 **, 0x14) = (s32 *) M2C_FIELD(arg0, s32 **, 0x12C);
    M2C_FIELD(arg0, s32 **, 0x12C) = NULL;
    gsifree(M2C_FIELD(arg0, void **, 0x18));
    M2C_FIELD(arg0, void **, 0x18) = NULL;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    gsifree(M2C_FIELD(arg0, void **, 0x24));
    M2C_FIELD(arg0, void **, 0x24) = NULL;
    target_02050028(M2C_FIELD(arg0, s32 *, 0x4C), 2);
    target_02050014(M2C_FIELD(arg0, s32 *, 0x4C));
    M2C_FIELD(arg0, s32 *, 0x4C) = -1;
    target_02057304(((void *)arg0) + 0x54);
    target_02057304(((void *)arg0) + 0x78);
    target_02057304(((void *)arg0) + 0x9C);
    target_02057304(((void *)arg0) + 0xC0);
    M2C_FIELD(arg0, s32 *, 0x10C) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
    M2C_FIELD(arg0, s32 *, 0x11C) = 0;
    M2C_FIELD(arg0, s32 *, 0x154) = 0;
    if (M2C_FIELD(arg0, s32 *, 0x198) != 0) {
        temp_r2 = M2C_FIELD(arg0, M2C_UNK (**)(void *, void *), 0x1A4);
        if (temp_r2 != NULL) {
            temp_r2(arg0, ((void *)arg0) + 0x190);
        }
        M2C_FIELD(arg0, s32 *, 0x198) = 0;
        if (strncmp(&str_https_020c4400, M2C_FIELD(arg0, s32 **, 0x14), 8) != 0) {
            M2C_FIELD(arg0, s32 *, 0x194) = 0;
            M2C_FIELD(arg0, s32 *, 0x190) = 0;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
}

