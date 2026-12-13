/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessFieldB318 ov017_021f51e0_usa_m2c
#define StopGraphicsToolSound ov017_021f51c8_usa_m2c
#define GetClampedCanvasY ov017_021f5d20_usa_m2c
#define ViewToCanvasX ov017_021f5c98_usa_m2c
#define UpdateFrameIndicator ov017_021f3720_usa_m2c
#define GetClampedCanvasX ov017_021f5cd8_usa_m2c
#define ViewToCanvasY ov017_021f5cb8_usa_m2c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
#define gGraphicsEditFrame target_021a2c88
#define StopSoundHandle_02005be0 target_02005be0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetObjectArtFrameCount target_02031458
#define HandleGraphicsToolOptionButton target_021e8968
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void StopSoundHandle_02005be0();
void SetControlVisibility();
void MoveWidgetToAbsolutePositionAlt();
void SetEntryAnimation();
s32 GetObjectArtFrameCount();
s32 _s32_div_f();
void ClampInt_021e4664();
void HandleGraphicsToolOptionButton();
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditAnimation; /* its animation */
extern s32 target_021f5c98();
extern s32 target_021f5cb8();
extern u32 gGraphicsEditFrame; /* frame being edited */

/* Runs the tool option handler for main control 25. */
void ProcessFieldB318(GraphicsEditor *editor) {
    HandleGraphicsToolOptionButton(editor, &editor->buttons[25]);
}

/* Stops the tool sound. */
void StopGraphicsToolSound(GraphicsEditor *editor) {
    StopSoundHandle_02005be0(&editor->toolSound, 0);
}

/* Converts a y offset from the view centre to a canvas row
 * (ViewToCanvasY) and clamps it to the drawable rows, which are centred
 * in the surface. */
s32 GetClampedCanvasY(GraphicsEditor *editor, s32 y) {
    s32 row;
    s32 margin;
    s32 height;

    row = target_021f5cb8(editor, y);
    height = editor->canvasHeight;
    margin = (height - editor->imageHeight) / 2;
    ClampInt_021e4664(&row, margin, height - margin - 1);
    return row;
}

/* Converts an x offset from the view centre (in screen pixels) to a canvas
 * column: (scrollX * zoom + x) / zoom. */
s32 ViewToCanvasX(GraphicsEditor *editor, s32 x) {
    s32 zoom;

    zoom = editor->zoom;
    return _s32_div_f((editor->scrollX * zoom) + x, zoom);
}

/* Shows the frame being edited and the frame count of its animation, moves
 * the frame marker, and shows the frame step buttons when there are at
 * least two frames. */
void UpdateFrameIndicator(GraphicsEditor *editor) {
    s32 frameCount;

    frameCount = GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation);
    SetEntryAnimation(&editor->frameWidgets[FRAME_NUMBER], 0U, gGraphicsEditFrame);
    SetEntryAnimation(&editor->frameWidgets[FRAME_COUNT], 0U, frameCount - 1);
    MoveWidgetToAbsolutePositionAlt(&editor->frameWidgets[FRAME_MARKER], (s16) ((gGraphicsEditFrame * 0xC) + 0xB2), 0x43, 8, 4);
    SetControlVisibility(&editor->frameWidgets[FRAME_STEP_BUTTONS], frameCount >= 2);
    SetControlVisibility(&editor->frameWidgets[FRAME_STEP_BUTTONS + 1], frameCount >= 2);
}

/* The x counterpart of GetClampedCanvasY. */
s32 GetClampedCanvasX(GraphicsEditor *editor, s32 x) {
    s32 column;
    s32 margin;
    s32 width;

    column = target_021f5c98(editor, x);
    width = editor->canvasWidth;
    margin = (width - editor->imageWidth) / 2;
    ClampInt_021e4664(&column, margin, width - margin - 1);
    return column;
}

/* The y counterpart of ViewToCanvasX: (scrollY * zoom + y) / zoom. */
s32 ViewToCanvasY(GraphicsEditor *editor, s32 y) {
    s32 zoom;

    zoom = editor->zoom;
    return _s32_div_f((editor->scrollY * zoom) + y, zoom);
}
