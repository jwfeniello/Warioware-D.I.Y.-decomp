/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGraphicsCanvasForAssetType ov017_021e4ff0_usa_event_modes
#define InitPreviewDescriptor target_02016854
#define SetupGraphicsCanvasView target_021e495c
#define GetSpriteTileNumber target_0200aa84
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


extern s32 target_021a2bc0;
extern s32 target_021a2c84;
extern u32 target_021a2c94;
s32 GetSpriteTileNumber(void *);
void InitPreviewDescriptor(void *, void *, s32, u16);
void SetupGraphicsCanvasView(void *, s32, u32, u32, s32, s32, s32, s32);

void ResetGraphicsCanvasForAssetType(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_4;
    s32 temp_r8;
    u16 temp_r7_3;
    u32 temp_r0;
    u32 temp_r2;
    u32 temp_r3;

    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        temp_r7 = arg1 * 0xC;
        InitPreviewDescriptor(arg0 + 0x1CDD4 + temp_r7, arg0 + 0x1D240 + (arg1 << 7), 0x17, 2);
        InitPreviewDescriptor(arg0 + 0x1CE04 + temp_r7, arg0 + 0x1D440 + (arg1 << 7), 0x27, 2);
        if (M2C_FIELD(arg0, u8 *, 0x1CD9D) == 0) {
            M2C_FIELD(arg0, s32 *, 0x1DD84) = 8;
            M2C_FIELD(arg0, s32 *, 0x1DD4C) = 8;
            M2C_FIELD(arg0, s32 *, 0x1DD50) = 8;
            M2C_FIELD(arg0, s32 *, 0x1DDDC) = 0x80;
            M2C_FIELD(arg0, s32 *, 0x1DDE0) = 0x80;
            SetupGraphicsCanvasView(arg0, arg1, 0x10U, 0x10U, 0x10, 0x10, 8, arg2);
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x1DD84) = 2;
        M2C_FIELD(arg0, s32 *, 0x1DD4C) = 0x20;
        M2C_FIELD(arg0, s32 *, 0x1DD50) = 0x20;
        M2C_FIELD(arg0, s32 *, 0x1DDDC) = 0x80;
        M2C_FIELD(arg0, s32 *, 0x1DDE0) = 0x80;
        SetupGraphicsCanvasView(arg0, arg1, 0x40U, 0x40U, 0x40, 0x40, 2, arg2);
        return;
    }
    switch (target_021a2c94) {
    case 0:
    case 2:
        temp_r7_2 = arg1 * 0xC;
        InitPreviewDescriptor(arg0 + 0x1CDD4 + temp_r7_2, arg0 + 0x1D240 + (arg1 << 7), 0x17, 2);
        InitPreviewDescriptor(arg0 + 0x1CE04 + temp_r7_2, arg0 + 0x1D440 + (arg1 << 7), 0x27, 2);
        M2C_FIELD(arg0, s32 *, 0x1DD44) = 0;
        M2C_FIELD(arg0, s32 *, 0x1DD48) = 0;
        M2C_FIELD(arg0, s32 *, 0x1DDDC) = 0xC0;
        M2C_FIELD(arg0, s32 *, 0x1DDE0) = 0x80;
        SetupGraphicsCanvasView(arg0, arg1, 0xC0U, 0x80U, 0xC0, 0x80, 1, arg2);
        break;
    case 1:
        temp_r8 = arg1 * 0xC;
        temp_r7_3 = (u16) GetSpriteTileNumber((arg1 * 0x170) + (s32) (arg0 + 0xF918) + 0xC8);
        InitPreviewDescriptor(arg0 + 0x1CDD4 + temp_r8, arg0 + 0x1D240 + (arg1 << 7), 0x17, 2);
        InitPreviewDescriptor(arg0 + 0x1CE04 + temp_r8, arg0 + 0x1D440 + (arg1 << 7), 0x28, temp_r7_3);
        M2C_FIELD(arg0, s32 *, 0x1DD44) = -0x20;
        M2C_FIELD(arg0, s32 *, 0x1DD48) = 0;
        M2C_FIELD(arg0, s32 *, 0x1DDDC) = 0x80;
        M2C_FIELD(arg0, s32 *, 0x1DDE0) = 0x80;
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x1CD90);
        switch (temp_r0) {
        case 0:
            SetupGraphicsCanvasView(arg0, arg1, 0x40U, 0x40U, 0x10, 0x10, 8, arg2);
            return;
        case 1:
            SetupGraphicsCanvasView(arg0, arg1, 0x40U, 0x40U, 0x20, 0x20, 4, arg2);
            return;
        case 2:
            SetupGraphicsCanvasView(arg0, arg1, 0x40U, 0x40U, 0x30, 0x30, 2, arg2);
            return;
        case 3:
            SetupGraphicsCanvasView(arg0, arg1, 0x40U, 0x40U, 0x40, 0x40, 2, arg2);
            return;
        default: break;
        }
        break;
    case 3:
    case 4:
    case 5:
        temp_r7_4 = arg1 * 0xC;
        InitPreviewDescriptor(arg0 + 0x1CDD4 + temp_r7_4, arg0 + 0x1D240 + (arg1 << 7), 0x17, 2);
        InitPreviewDescriptor(arg0 + 0x1CE04 + temp_r7_4, arg0 + 0x1D440 + (arg1 << 7), 0x27, 2);
        M2C_FIELD(arg0, s32 *, 0x1DD44) = 0;
        M2C_FIELD(arg0, s32 *, 0x1DD48) = 0;
        M2C_FIELD(arg0, s32 *, 0x1DDDC) = 0xC0;
        M2C_FIELD(arg0, s32 *, 0x1DDE0) = 0x80;
        temp_r2 = target_021a2c84 * 8;
        temp_r3 = target_021a2bc0 * 8;
        SetupGraphicsCanvasView(arg0, arg1, temp_r2, temp_r3, (s32) temp_r2, (s32) temp_r3, 1, arg2);
        break;
    default:
        break;

    }
    return;
}

