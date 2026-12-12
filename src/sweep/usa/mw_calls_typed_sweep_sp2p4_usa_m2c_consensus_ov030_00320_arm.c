/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillWords_02095524 target_02095524
#define Fill16 target_020954c8
#define MemFill32_0209561c target_0209561c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_02216e1c(s32);
void * target_02221b20(void);
void Fill16(s16, M2C_UNK *, s32);
void FillWords_02095524(s32, void *, s32);
void MemFill32_0209561c(u32, s32, u32);
void target_02217b2c(void);
void target_02221b30(s32);

void ov030_0221c7b4_usa_m2c_consensus_sweep_sp2p4_natural(s32 arg0) {
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r0_5;
    void *temp_r0_6;
    void *temp_r0_7;
    void *temp_r4;
    void *temp_r5;

    M2C_FIELD(target_02221b20(), s8 *, 0xC) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x17C) = 0;
    temp_r5 = target_02221b20();
    M2C_FIELD(temp_r5, s16 *, 0x17E) = (s16) target_02216e1c(0x10000);
    M2C_FIELD(target_02221b20(), s32 *, 0x180) = 0;
    temp_r0 = target_02221b20();
    M2C_FIELD(temp_r0, s32 *, 0x184) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x188) = 0;
    temp_r0_2 = target_02221b20();
    M2C_FIELD(temp_r0_2, s32 *, 0x18C) = 0;
    M2C_FIELD(temp_r0_2, s32 *, 0x190) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A4) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A9) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1AA) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1AB) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1AC) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A7) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A8) = 0;
    M2C_FIELD(target_02221b20(), s16 *, 0x1B2) = 0;
    M2C_FIELD(target_02221b20(), s16 *, 0x1B4) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x1B8) = 0;
    temp_r0_3 = target_02221b20();
    M2C_FIELD(temp_r0_3, s32 *, 0x1E0) = 0;
    M2C_FIELD(temp_r0_3, s32 *, 0x1E4) = 0;
    temp_r0_4 = target_02221b20();
    M2C_FIELD(temp_r0_4, s32 *, 0x1F0) = 0;
    M2C_FIELD(temp_r0_4, s32 *, 0x1F4) = 0;
    FillWords_02095524(0, target_02221b20() + 0x3CC, 0x98);
    if (arg0 == 2) {
        temp_r4 = target_02221b20();
        M2C_FIELD(temp_r4, u8 *, 0x14) = (u8) M2C_FIELD(target_02221b20(), u8 *, 0xD);
        if (M2C_FIELD(target_02221b20(), u8 *, 0x15) == 3) {
            target_02221b30(1);
            return;
        }
        if (M2C_FIELD(target_02221b20(), u8 *, 0x15) != 2) {
            return;
        }
        target_02221b30(0xA);
        return;
    }
    M2C_FIELD(target_02221b20(), s8 *, 0xD) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0xE) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x14) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x17) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x20) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0xE8) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A5) = 0;
    M2C_FIELD(target_02221b20(), s16 *, 0x1B0) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x1BC) = 0;
    temp_r0_5 = target_02221b20();
    M2C_FIELD(temp_r0_5, s32 *, 0x1C0) = 0;
    M2C_FIELD(temp_r0_5, s32 *, 0x1C4) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x1C8) = 0;
    temp_r0_6 = target_02221b20();
    M2C_FIELD(temp_r0_6, s32 *, 0x1CC) = 0;
    M2C_FIELD(temp_r0_6, s32 *, 0x1D0) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x1D4) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x204) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x208) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x2F0) = 0;
    target_02217b2c();
    FillWords_02095524(0, target_02221b20() + 0x24, 0x80);
    Fill16(0, target_02221b20() + 0xA4, 0x40);
    FillWords_02095524(0, target_02221b20() + 0xF4, 0x80);
    FillWords_02095524(0, target_02221b20() + 0x194, 0xC);
    FillWords_02095524(0, target_02221b20() + 0x210, 0x80);
    Fill16(0, target_02221b20() + 0x290, 0x40);
    MemFill32_0209561c(target_02221b20() + 0x2D0, 0, 0x20U);
    FillWords_02095524(0, target_02221b20() + 0x348, 0x84);
    if (arg0 == 1) {
        if (M2C_FIELD(target_02221b20(), u8 *, 0x15) == 0) {
            target_02221b30(3);
            return;
        }
        if (M2C_FIELD(target_02221b20(), u8 *, 0x15) != 1) {
            return;
        }
        target_02221b30(4);
        return;
    }
    M2C_FIELD(target_02221b20(), s8 *, 0x15) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x16) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x18) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x20C) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1A6) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1AE) = 0;
    M2C_FIELD(target_02221b20(), s8 *, 0x1AD) = 0;
    temp_r0_7 = target_02221b20();
    M2C_FIELD(temp_r0_7, s32 *, 0x1F8) = 0;
    M2C_FIELD(temp_r0_7, s32 *, 0x1FC) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x46C) = 0;
    M2C_FIELD(target_02221b20(), s32 *, 0x470) = 0;
}

