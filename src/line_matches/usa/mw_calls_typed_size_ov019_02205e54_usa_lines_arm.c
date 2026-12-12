/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPositionPreviewIcon ov019_02205e54_usa_lines
#define SetCanvasPixel target_01ff89bc
#define ClampInt_021e93b8 target_021e93b8
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 _s32_div_f(s32, s32);
void SetCanvasPixel(void *, s32, s32, u8);
void ClampInt_021e93b8(s32 *, s32, s32);

void DrawPositionPreviewIcon(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp4;
    s32 sp0;
    s32 temp_r2;
    s32 var_r5;
    s32 var_r5_2;

    var_r5 = 0;
    do {
        SetCanvasPixel((void *) arg3, arg4 + var_r5, arg5, 4U);
        SetCanvasPixel((void *) arg3, arg4 + var_r5, arg5 + 0xD, 4U);
        var_r5 += 1;
    } while (var_r5 < 0x14);
    var_r5_2 = 1;
    do {
        SetCanvasPixel((void *) arg3, arg4, arg5 + var_r5_2, 4U);
        SetCanvasPixel((void *) arg3, arg4 + 0x13, arg5 + var_r5_2, 4U);
        var_r5_2 += 1;
    } while (var_r5_2 < 0xD);
    sp4 = _s32_div_f(arg1 * 0x14, 0xC0);
    sp0 = (s32) ((arg2 * 0xE) + ((u32) ((arg2 * 0xE) >> 6) >> 0x19)) >> 7;
    ClampInt_021e93b8(&sp4, 1, 0x12);
    ClampInt_021e93b8(&sp0, 1, 0xC);
    SetCanvasPixel((void *) arg3, (arg4 + sp4) - 1, (arg5 + sp0) - 1, 7U);
    SetCanvasPixel((void *) arg3, arg4 + sp4, (arg5 + sp0) - 1, 7U);
    SetCanvasPixel((void *) arg3, (arg4 + sp4) - 1, arg5 + sp0, 7U);
    SetCanvasPixel((void *) arg3, arg4 + sp4, arg5 + sp0, 7U);
}

