/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureMessageGlyph main_0200b7d4_usa_m2c_consensus_composed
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;


void MeasureMessageGlyph(s8 arg0, void *arg1) {
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r2;

    if (arg0 != 0x1A) {
        return;
    }
    temp_r2 = M2C_FIELD(arg1, void **, 0x10);
    M2C_FIELD(arg1, void **, 0x10) = (void *) ((temp_r2 + M2C_FIELD(temp_r2, u8 *, 0)) - 1);
    temp_r0 = M2C_FIELD(temp_r2, u8 *, 1);
    switch (temp_r0) {
    case 0xFE:
        return;
    case 0xFF:
        if (M2C_FIELD(temp_r2, u8 *, 2) != 0) {
            return;
        }
        temp_r0_2 = M2C_FIELD(temp_r2, u8 *, 4);
        switch (temp_r0_2) {
        case 0:
            M2C_FIELD(arg1, s32 *, 0x1C) = 1;
            return;
        case 1:
            M2C_FIELD(arg1, s32 *, 0x1C) = 2;
            return;
        case 2:
            M2C_FIELD(arg1, s32 *, 0x1C) = 3;
            return;
        case 3:
            M2C_FIELD(arg1, s32 *, 0x1C) = 4;
            return;
        case 4:
            M2C_FIELD(arg1, s32 *, 0x1C) = 5;
            return;
        case 5:
            M2C_FIELD(arg1, s32 *, 0x1C) = 6;
            return;
        case 6:
            M2C_FIELD(arg1, s32 *, 0x1C) = 7;
            return;
        case 7:
            M2C_FIELD(arg1, s32 *, 0x1C) = 8;
            return;
        default:
            return;
        }
        break;
    }
}

