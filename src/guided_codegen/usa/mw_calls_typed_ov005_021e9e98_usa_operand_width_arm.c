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
M2C_UNK target_02012198();
M2C_UNK target_021fbcd8();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02205490;
s32 target_02202b54();
u32 target_021e5a34();
void target_021ea6ac();

void ov005_021e9e98_usa_operand_width(void *arg0) {
    u32 temp_r0;

    if (target_02202b54() == 0) {
        return;
    }
    temp_r0 = target_021e5a34(M2C_FIELD(arg0, s32 *, 0x28E7C), 1);
    M2C_FIELD(arg0, u32 *, 0x28E90) = temp_r0;
    switch (temp_r0) {
    case 0:
        break;
    case 7:
    case 8:
    case 9:
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
        return;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return;
    }
}
