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
#define StepCanvasBrushOutline target_02013918
#define StepCanvasPatternLineRow target_02013b30
#define StepCanvasLineFillRow target_02013bf0
#define StepBrushEllipse target_0201429c
#define StepInsetBrushEllipse target_0201463c
#define StepFilledPatternEllipse target_02014a8c
#define FloodFillStep target_02014eb4
#define StepCanvasSpinEffect target_02015528
#define StepCanvasScatterEffect target_02015e9c
#define UpdateBurstParticleTool target_020163fc
#define DrawEditorGlyphWithSprite target_021f1524
#define gGraphicsEditFrame target_021a2c88
#define StepCanvasBrushLine target_02013704
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetControlVisibility(GraphicsWidget *, s32);
void DrawEditorGlyphWithSprite(GraphicsEditor *, s32);
void ApplyGraphicsSelection(GraphicsEditor *);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
extern s32 gGraphicsEditFrame; /* frame being edited */

/* The ITCM canvas tool steps: each draws one step into the canvas and
 * returns nonzero when the operation is complete. */
s32 StepCanvasBrushLine(GraphicsCanvas *);
s32 StepCanvasBrushOutline(GraphicsCanvas *);
s32 StepCanvasPatternLineRow(GraphicsCanvas *);
s32 StepCanvasLineFillRow(GraphicsCanvas *);
s32 StepBrushEllipse(GraphicsCanvas *);
s32 StepInsetBrushEllipse(GraphicsCanvas *);
s32 StepFilledPatternEllipse(GraphicsCanvas *);
s32 FloodFillStep(GraphicsCanvas *);
s32 StepCanvasSpinEffect(GraphicsCanvas *);
s32 StepCanvasScatterEffect(GraphicsCanvas *);
s32 UpdateBurstParticleTool(GraphicsCanvas *);

/* The canvas being drawn on: canvas[frame][canvasBuffer]. */
#define CURRENT_CANVAS(editor) (&(editor)->canvas[gGraphicsEditFrame][(editor)->canvasBuffer])

/* Per-frame updates of a running tool step (toolStep). Each runs one ITCM
 * step on the current canvas; when it reports done, the selection is
 * applied, the step is finished and toolStep is cleared. */

void ApplyCanvasToolStep_BrushLine(GraphicsEditor *editor) {
    if (StepCanvasBrushLine(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepCanvasBrushOutline. */
void ApplyCanvasBrushOutlineStep(GraphicsEditor *editor) {
    if (StepCanvasBrushOutline(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepCanvasPatternLineRow. */
void ApplyCanvasToolStep_PatternLine(GraphicsEditor *editor) {
    if (StepCanvasPatternLineRow(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepCanvasLineFillRow. */
void ApplyCanvasToolStep_LineFill(GraphicsEditor *editor) {
    if (StepCanvasLineFillRow(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepBrushEllipse. */
void ApplyCanvasBrushEllipseStep(GraphicsEditor *editor) {
    if (StepBrushEllipse(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepInsetBrushEllipse. */
void ApplyCanvasInsetEllipseStep(GraphicsEditor *editor) {
    if (StepInsetBrushEllipse(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepFilledPatternEllipse. */
void ApplyCanvasFilledEllipseStep(GraphicsEditor *editor) {
    if (StepFilledPatternEllipse(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with FloodFillStep. */
void ApplyCanvasFloodFillStep(GraphicsEditor *editor) {
    if (FloodFillStep(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepCanvasSpinEffect. */
void ApplyCanvasToolStep_ResizeBuffer(GraphicsEditor *editor) {
    if (StepCanvasSpinEffect(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with StepCanvasScatterEffect. */
void ApplyCanvasToolStep_FreeBuffer(GraphicsEditor *editor) {
    if (StepCanvasScatterEffect(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Tool step with UpdateBurstParticleTool. */
void ApplyCanvasToolStep_BurstParticle(GraphicsEditor *editor) {
    if (UpdateBurstParticleTool(CURRENT_CANVAS(editor)) == 0) {
        return;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
}

/* Hides the tool highlight, draws the glyph surface back to sprite VRAM,
 * and shows widget 6 of toolPanel only for the stamp tool when no stamp
 * drag (step 2) runs and the chosen stamp is at least 3 tiles wide. */
void UpdateGraphicsEditorControlVisibility(GraphicsEditor *editor) {
    s32 visible;

    SetControlVisibility(&editor->toolCursors[TOOL_HIGHLIGHT], 0);
    DrawEditorGlyphWithSprite(editor, GRAPHICS_SPRITE_VRAM);
    if ((editor->toolGroup.selected == GRAPHICS_TOOL_STAMP) && (editor->toolStep != 2) && ((u32) editor->stampImage.widthTiles >= 3U)) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility(&editor->toolPanel[6], visible);
}
