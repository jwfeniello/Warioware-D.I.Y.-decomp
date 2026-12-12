/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsModeControls_Tool33b8 ov017_021ef78c_usa_m2c_sweep_sp2p4_byte
#define ShowGraphicsStampModeControls ov017_021ef840_usa_m2c_sweep_sp2p4_byte
#define ShowGraphicsModeControls_Tool36a0 ov017_021ef9c8_usa_m2c_sweep_sp2p4_byte
#define InitFirstFramePreview ov017_021f2a18_usa_m2c_sweep_sp2p4_natural
#define RenderPreviousFrameOnionSkin ov017_021f2aa4_usa_m2c_sweep_sp2p4_natural
#define PositionScrollWidget_021f34d0 ov017_021f34d0_usa_m2c_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define RefreshGraphicsSelectionView target_021ef75c
#define WritePackedTileRegion target_01ff8bc4
#define GetGraphicsEditTargetData target_021f5ec8
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlOffsetX target_0200f520
#define InitPreviewDescriptor target_02016854
#define SetupSpriteTileOffset target_02016860
#define InitFramePreviewCanvas target_02035d60
#define WrapValueToRange target_021e98b0
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define GetObjectAnimationByte16 target_02031458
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 InitCanvasSurface();
 FillBufferRange();
 WritePackedTileRegion();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 SetControlPositionAndRefresh();
 SetControlOffsetX();
 InitPreviewDescriptor();
 SetupSpriteTileOffset();
 InitFramePreviewCanvas();
 WrapValueToRange();
 RefreshGraphicsSelectionView();
 PositionGraphicsToolCursor_021f35e0();
 PositionGraphicsToolCursor_021f3650();
 PositionGraphicsToolCursor_021f36b8();
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204784;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
s32 GetObjectAnimationByte16();
s32 GetGraphicsEditTargetData();

void ShowGraphicsModeControls_Tool33b8(void *arg0) {
    s32 var_r1;

    RefreshGraphicsSelectionView();
    SetControlVisibility(((void *)arg0) + 0x33B8, 0);
    PositionGraphicsToolCursor_021f35e0(arg0);
    M2C_FIELD(arg0, u8 *, 0x2BB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x2BB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3B28) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3B28) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x90C4) = (u8) (M2C_FIELD(arg0, u8 *, 0x90C4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9234) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9234) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x93A4) = (u8) (M2C_FIELD(arg0, u8 *, 0x93A4) & ~1);
    if ((M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) && (M2C_FIELD(arg0, u8 *, 0x1CD9D) == 0)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xB1D4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xB1D4) & ~1) | (var_r1 & 1));
}

void ShowGraphicsStampModeControls(void *arg0) {
    M2C_UNK var_r1_2;
    s32 var_r1;
    s32 var_r2;
    s32 var_r4;

    RefreshGraphicsSelectionView();
    SetControlVisibility(((void *)arg0) + 0x352C, 0);
    PositionGraphicsToolCursor_021f3650(arg0);
    M2C_FIELD(arg0, u8 *, 0x2BB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x2BB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x4924) = (u8) ((M2C_FIELD(arg0, u8 *, 0x4924) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x6578) = (u8) (M2C_FIELD(arg0, u8 *, 0x6578) & ~1);
    var_r4 = 0;
    M2C_FIELD(arg0, u8 *, 0x7AB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x7AB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x7C28) = (u8) ((M2C_FIELD(arg0, u8 *, 0x7C28) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x8D0C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x8D0C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x90C4) = (u8) (M2C_FIELD(arg0, u8 *, 0x90C4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9234) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9234) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x93A4) = (u8) (M2C_FIELD(arg0, u8 *, 0x93A4) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) == 0) {
        var_r1 = 1;
        if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
            var_r1 = 0;
        }
        if (var_r1 == 0) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        if (M2C_FIELD(arg0, s16 *, 0x49CE) == (4 - var_r2)) {
            var_r4 = 1;
        }
    }
    SetControlVisibility((s32) (((void *)arg0) + 0x9658), 1);
    if (var_r4 != 0) {
        SetSpriteAnimationIndex(((void *)arg0) + 0x9720, 0x61);
    }
    M2C_FIELD(arg0, u8 *, 0x9678) = (u8) (M2C_FIELD(arg0, u8 *, 0x9678) & ~0x80);
    M2C_FIELD(arg0, u8 *, 0x9684) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9684) & ~1) | (var_r4 & 1));
    M2C_FIELD(arg0, u8 *, 0xB1D4) = (u8) (M2C_FIELD(arg0, u8 *, 0xB1D4) & ~1);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x2648) >= 3U) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility((s32) (((void *)arg0) + 0xE158), var_r1_2);
}

void ShowGraphicsModeControls_Tool36a0(void *arg0) {
    s32 var_r1;

    RefreshGraphicsSelectionView();
    SetControlVisibility(((void *)arg0) + 0x36A0, 0);
    PositionGraphicsToolCursor_021f36b8(arg0);
    M2C_FIELD(arg0, u8 *, 0x2BB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x2BB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x5150) = (u8) ((M2C_FIELD(arg0, u8 *, 0x5150) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x6578) = (u8) (M2C_FIELD(arg0, u8 *, 0x6578) & ~1);
    M2C_FIELD(arg0, u8 *, 0x7AB8) = (u8) (M2C_FIELD(arg0, u8 *, 0x7AB8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x7C28) = (u8) ((M2C_FIELD(arg0, u8 *, 0x7C28) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x8D0C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x8D0C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x90C4) = (u8) (M2C_FIELD(arg0, u8 *, 0x90C4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9234) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9234) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x93A4) = (u8) (M2C_FIELD(arg0, u8 *, 0x93A4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x9684) = (u8) (M2C_FIELD(arg0, u8 *, 0x9684) & ~1);
    M2C_FIELD(arg0, u8 *, 0xB1D4) = (u8) (M2C_FIELD(arg0, u8 *, 0xB1D4) & ~1);
    if (target_021a2c94 != 2) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xA654) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA654) & ~1) | (var_r1 & 1));
    M2C_FIELD(arg0, u8 *, 0xA7C4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA7C4) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xA934) = (u8) ((M2C_FIELD(arg0, u8 *, 0xA934) & ~1) | 1);
}

void InitFirstFramePreview(void *arg0) {
    if (target_021a2c94 != 1) {
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x1D654) = 1;
    InitCanvasSurface(arg0 + 0x1D640, 0x18U, 0x10U);
    WritePackedTileRegion(arg0 + 0x1D640, GetGraphicsEditTargetData(arg0, 0, 0));
    InitPreviewDescriptor(arg0 + 0x1CE34, arg0 + 0x1D640, 0x27, 2);
    SetupSpriteTileOffset(arg0 + 0x1CE34);
}

void RenderPreviousFrameOnionSkin(void *arg0) {
    s32 sp0;
    s32 temp_r0;

    if (target_021a2c94 != 1) {
        return;
    }
    temp_r0 = GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c);
    if (temp_r0 <= 1) {
        FillBufferRange(arg0 + 0x259C, 0);
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x25B0) = 1;
    InitFramePreviewCanvas(arg0 + 0x259C, M2C_FIELD(arg0, s32 *, 0x1CD90));
    sp0 = target_021a2c88 - 1;
    WrapValueToRange(&sp0, 0, temp_r0 - 1);
    WritePackedTileRegion(arg0 + 0x259C, GetGraphicsEditTargetData(arg0, target_021a2c94, sp0));
}

void PositionScrollWidget_021f34d0(void *arg0) {
    SetControlPositionAndRefresh(arg0 + 0xB318, M2C_FIELD(&target_02204784, s16 *, 0x42), M2C_FIELD(&target_02204784, s16 *, 0x44));
    SetControlOffsetX(arg0 + 0xB318, 0x20);
    M2C_FIELD(arg0, u8 *, 0xB344) = (u8) (M2C_FIELD(arg0, u8 *, 0xB344) & ~1);
}

