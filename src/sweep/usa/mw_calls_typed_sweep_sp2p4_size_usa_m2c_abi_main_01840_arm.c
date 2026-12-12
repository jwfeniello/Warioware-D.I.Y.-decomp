/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawModeTypeLabelPanel main_02040f98_usa_m2c_abi_sweep_sp2p4_byte_s
#define SetKeyboardButtonsVisible main_02042388_usa_m2c_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define FillCanvasRowWithColor target_01ff83b0
#define CopyTilesWithDefault target_01ff87cc
#define DrawMenuSubPageEntry target_02040e78
#define DrawAlignedSpriteLabel target_02041598
#define LayoutKeyboardTextControls target_020422a8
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
M2C_UNK FillCanvasRowWithColor();
M2C_UNK CopyTilesWithDefault();
M2C_UNK SetControlVisibility();
extern s32 DrawMenuSubPageEntry();
void DrawAlignedSpriteLabel();
void LayoutKeyboardTextControls();

void DrawModeTypeLabelPanel(void *arg0, void *arg1, s32 arg2, u8 arg3) {
    M2C_UNK *temp_r0;

    if (arg1 != NULL) {
        M2C_FIELD(arg0, u8 *, 0x1C5) = arg3;
        if (M2C_FIELD(arg0, s32 *, 0x1C8) != 0) {
            LayoutKeyboardTextControls(arg0, 0);
        }
        DrawMenuSubPageEntry(arg0, arg1, arg2);
        if (M2C_FIELD(arg0, M2C_UNK **, 0x224) != NULL) {
            M2C_FIELD(arg1, s8 *, 0x5A) = 0;
            DrawAlignedSpriteLabel(arg0, M2C_FIELD(arg0, M2C_UNK **, 0x224), ((void *)arg1) + 0x48, 8, 2, 1, 0U, 0U, 0U, 0U);
        }
        temp_r0 = M2C_FIELD(arg0, M2C_UNK **, 0x228);
        if (temp_r0 != NULL) {
            SetControlVisibility(temp_r0, 0);
        }
        if (M2C_FIELD(arg0, u8 *, 0x1C5) != 0) {
            FillCanvasRowWithColor(((void *)arg0) + 0x110, 0, 1, M2C_FIELD(arg0, s32 *, 0x118));
            CopyTilesWithDefault(((void *)arg0) + 0x110, M2C_FIELD(arg0, s32 *, 0xD8), 0x5400);
        }
    }
}

void SetKeyboardButtonsVisible(void *arg0, s32 arg1) {
    M2C_UNK *temp_r0;
    M2C_UNK var_r5;
    s32 var_r4;

    if (arg1 == 1) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    var_r4 = 0;
    do {
        temp_r0 = M2C_FIELD((arg0 + (var_r4 * 4)), M2C_UNK **, 0x288);
        if (temp_r0 != NULL) {
            SetControlVisibility(temp_r0, var_r5);
        }
        var_r4 += 1;
    } while (var_r4 < 3);
}

