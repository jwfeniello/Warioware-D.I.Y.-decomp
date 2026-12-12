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
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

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

