/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleResourceChunk1AAlt main_0200bd84_usa_hybrid
#define NNSi_G2dFontGetTextWidth target_0208a1cc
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

struct Data_HandleResourceChunk1AAlt_arg1 {
    u8 padding_0[16];
    u32 field_10;
};
s32 NNSi_G2dFontGetTextWidth(void **, s32, s8 *);

void HandleResourceChunk1AAlt(s32 arg0, struct Data_HandleResourceChunk1AAlt_arg1 *arg1) {
    u16 temp_r1_2;
    u32 temp_r0;
    u8 temp_r0_2;
    u8 temp_r1;
    void *temp_r4;

    if (arg0 != 0x1A) {
        return;
    }
    temp_r0 = arg1->field_10;
    arg1->field_10 = (temp_r0 + M2C_FIELD(temp_r0, u8 *, 0)) - 1;
    temp_r1 = M2C_FIELD(temp_r0, u8 *, 1);
    switch (temp_r1) {
    case 0xFE:
        return;
    case 0xFF:
        if (M2C_FIELD(temp_r0, u8 *, 2) != 0) {
            return;
        }
        temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 4);
        switch (temp_r0_2) {
        case 0:
            M2C_FIELD(arg1, s32 *, 0x1C) = 1;
            return;
        case 1:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xD;
            return;
        case 2:
            M2C_FIELD(arg1, s32 *, 0x1C) = 5;
            return;
        case 3:
            M2C_FIELD(arg1, s32 *, 0x1C) = 8;
            return;
        case 4:
            M2C_FIELD(arg1, s32 *, 0x1C) = 9;
            return;
        case 5:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0xB;
            return;
        case 6:
            M2C_FIELD(arg1, s32 *, 0x1C) = 3;
            return;
        }
        break;
    case 0x2:
        temp_r4 = M2C_FIELD(arg1, void **, 0x20);
        if (temp_r4 == NULL) {
            return;
        }
        temp_r1_2 = M2C_FIELD(temp_r0, u8 *, 2) | (M2C_FIELD(temp_r0, u8 *, 3) << 8);
        M2C_FIELD(temp_r4, u16 *, 0) = temp_r1_2;
        M2C_FIELD(temp_r4, s8 *, 0x24) = 0;
        if ((temp_r1_2 != 0) && (temp_r1_2 != 1) && (temp_r1_2 != 2)) {

        } else {
            M2C_FIELD(temp_r4, s32 *, 4) = (s32) M2C_FIELD(temp_r0, u8 *, 4);
        }
        M2C_FIELD(temp_r4, s32 *, 8) = NNSi_G2dFontGetTextWidth(M2C_FIELD(arg1, void ***, 4), M2C_FIELD(arg1, s32 *, 8), (s8 *) arg1->field_10);
        return;
    }
}

