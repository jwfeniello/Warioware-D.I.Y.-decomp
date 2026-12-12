/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyCanvasToolStep_BrushLine ov017_021ee1f4_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasBrushOutlineStep ov017_021ee24c_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasToolStep_PatternLine ov017_021ee2a4_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasToolStep_LineFill ov017_021ee2fc_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasBrushEllipseStep ov017_021ee354_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasInsetEllipseStep ov017_021ee3ac_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasFilledEllipseStep ov017_021ee404_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasFloodFillStep ov017_021ee45c_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasToolStep_ResizeBuffer ov017_021ee764_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasToolStep_FreeBuffer ov017_021ee7bc_usa_m2c_sweep_sp2p4_byte
#define ApplyCanvasToolStep_BurstParticle ov017_021ee814_usa_m2c_sweep_sp2p4_byte
#define UpdateGraphicsEditorControlVisibility ov017_021eefa0_usa_m2c_sweep_sp2p4_byte
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetControlVisibility target_0200ea20
#define DrawEditorGlyphWithSprite target_021f1524
#define StampCanvasBrushLine target_02013704
#define StepCanvasBrushOutline target_02013918
#define StepCanvasPatternLineRow target_02013b30
#define StepCanvasLineFillRow target_02013bf0
#define StepBrushEllipse target_0201429c
#define StepInsetBrushEllipse target_0201463c
#define StepFilledPatternEllipse target_02014a8c
#define FloodFillStep target_02014eb4
#define ResizeCanvasBuffer target_02015528
#define FreeCanvasToolBuffer target_02015e9c
#define UpdateBurstParticleTool target_020163fc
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
 SetControlVisibility();
 DrawEditorGlyphWithSprite();
 ApplyGraphicsSelection();
 FinishGraphicsToolStep_021f4ea4();
extern s32 target_021a2c88;
s32 StampCanvasBrushLine();
s32 StepCanvasBrushOutline();
s32 StepCanvasPatternLineRow();
s32 StepCanvasLineFillRow();
s32 StepBrushEllipse();
s32 StepInsetBrushEllipse();
s32 StepFilledPatternEllipse();
s32 FloodFillStep();
s32 ResizeCanvasBuffer();
s32 FreeCanvasToolBuffer();
s32 UpdateBurstParticleTool();

void ApplyCanvasToolStep_BrushLine(void *arg0) {
    if (StampCanvasBrushLine(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasBrushOutlineStep(void *arg0) {
    if (StepCanvasBrushOutline(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasToolStep_PatternLine(void *arg0) {
    if (StepCanvasPatternLineRow(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasToolStep_LineFill(void *arg0) {
    if (StepCanvasLineFillRow(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasBrushEllipseStep(void *arg0) {
    if (StepBrushEllipse(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasInsetEllipseStep(void *arg0) {
    if (StepInsetBrushEllipse(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasFilledEllipseStep(void *arg0) {
    if (StepFilledPatternEllipse(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasFloodFillStep(void *arg0) {
    if (FloodFillStep(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasToolStep_ResizeBuffer(void *arg0) {
    if (ResizeCanvasBuffer(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasToolStep_FreeBuffer(void *arg0) {
    if (FreeCanvasToolBuffer(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ApplyCanvasToolStep_BurstParticle(void *arg0) {
    if (UpdateBurstParticleTool(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    ApplyGraphicsSelection(arg0);
    FinishGraphicsToolStep_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void UpdateGraphicsEditorControlVisibility(void *arg0) {
    s32 var_r1;

    SetControlVisibility(((void *)arg0) + 0x1C7D0, 0);
    DrawEditorGlyphWithSprite(arg0, 0x28);
    if ((M2C_FIELD(arg0, s16 *, 0x2C62) == 6) && (M2C_FIELD(arg0, s32 *, 0x1CD94) != 2) && ((u32) M2C_FIELD(arg0, u32 *, 0x2648) >= 3U)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xE158, var_r1);
}

