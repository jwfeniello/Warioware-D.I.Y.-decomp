/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSlotIconToCanvas main_0202cce8_usa_refined
#define SetCanvasPixel target_01ff89bc
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define GetTiledPixel4bpp target_0202ccb8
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


M2C_UNK SetCanvasPixel();
s32 IsObjectSlotUsed();
s32 GetObjectAnimationByte();
s32 GetObjectFrameTiles_02031498();
u8 GetTiledPixel4bpp();

void DrawObjectSlotIconToCanvas(s32 arg0, M2C_UNK *arg1, s32 arg2, M2C_UNK arg3) {
    s32 temp_r4;
    s32 temp_r0;
    s32 temp_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;
    u8 var_r3;

    if (IsObjectSlotUsed(arg0, arg2) == 0) {
        return;
    }
    temp_r0 = GetObjectFrameTiles_02031498(arg0, arg2, arg3, 0);
    if (temp_r0 == 0) {
        return;
    }
    temp_r4 = GetObjectAnimationByte(arg0, arg2) + 1;
    var_r7 = 0;
    temp_r6 = temp_r4 * 2;
    do {
        var_r8 = 0;
loop_6:
        var_r3 = GetTiledPixel4bpp(temp_r0, var_r8 * temp_r4, var_r7 * temp_r4, temp_r6);
        if (var_r3 == 0) {
            var_r3 = 0xE;
        }
        SetCanvasPixel(arg1, var_r8 + 8, var_r7 + 8, var_r3);
        var_r8 += 1;
        if (var_r8 < 0x10) {
            goto loop_6;
        }
        var_r7 += 1;
    } while (var_r7 < 0x10);
    var_r8_2 = -1;
    do {
        SetCanvasPixel(arg1, var_r8_2 + 8, 7, 1U);
        SetCanvasPixel(arg1, var_r8_2 + 8, 0x18, 1U);
        var_r8_2 += 1;
    } while (var_r8_2 < 0x11);
    var_r8_3 = -1;
    do {
        SetCanvasPixel(arg1, 7, var_r8_3 + 8, 1U);
        SetCanvasPixel(arg1, 0x18, var_r8_3 + 8, 1U);
        var_r8_3 += 1;
    } while (var_r8_3 < 0x11);
}

