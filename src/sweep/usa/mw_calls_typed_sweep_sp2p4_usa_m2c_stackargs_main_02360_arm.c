/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define strncmp target_020ab684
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021ccd6c;
extern s8 target_020c4400;
s32 target_0205a618(void *);
s32 strncmp(s8 *, M2C_UNK *, s32);
void target_02050014(s32);
void target_02050028(s32, s32);
void target_020505c4(void);
void gsifree(void *);
void target_02056ee4(void *);
void target_02057304(void *);
void target_02057564(void);
void target_02057568(void);
void target_0205a620(s32 *);
void target_0205ada4(void *);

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
    target_02056ee4(((void *)arg0) + 0x54);
    target_02056ee4(((void *)arg0) + 0x78);
    target_02056ee4(((void *)arg0) + 0x9C);
    target_02056ee4(((void *)arg0) + 0xC0);
    target_02056ee4(((void *)arg0) + 0xE4);
    if (M2C_FIELD(arg0, s32 *, 0x164) != 0) {
        target_0205ada4(arg0);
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

void main_02057dc8_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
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
        if (strncmp(&target_020c4400, M2C_FIELD(arg0, s32 **, 0x14), 8) != 0) {
            M2C_FIELD(arg0, s32 *, 0x194) = 0;
            M2C_FIELD(arg0, s32 *, 0x190) = 0;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
}

