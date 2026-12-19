/* ov017 021e53e4: touch input handling per frame (hand written from retail disassembly). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchDown ov017_021e53e4_usa_Function
#define GetCanvasClearColor target_021f5de8
#define GetClampedCanvasX target_021f5cd8
#define GetClampedCanvasY target_021f5d20
#define gKeyInput target_020c975c
#define DrawCanvasBrushLine target_02013418
#define InitCanvasFloodFill target_02014d5c
#define PlaySoundEffect target_02005ba4
#define UpdateUndoButton target_021f3434
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
#define gGraphicsEditFrame target_021a2c88
#define gTouchInput target_020c97d8
#define gPaintScreenCallbacks target_02202600
#define IsGraphicsEditLocked target_021f5f7c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SaveCanvasUndoSnapshot target_021f1a80
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define ClampToImageX target_021f5d68
#define ClampToImageY target_021f5da8
#define GetCanvasPixel target_01ff8a38
#define PlaySoundOnce target_02005bbc
#define IsCanvasPixelDifferentFromColor target_021f50a8
#define SetControlVisibility target_0200ea20
#define CommitCanvasRectFill target_021f1d0c
#define ApplyGraphicsSelection target_021f1dd4
#define PositionScrollWidget_021f34d0 target_021f34d0
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern s32 gGraphicsEditFrame; /* frame being edited */
extern u8 gTouchInput[]; /* touch history */
extern u8 gKeyInput[]; /* pad state: u32 keys at 0, valid flag at 0x78 */
extern u8 gPaintScreenCallbacks[]; /* member function pointer table */

s32 IsGraphicsEditLocked(GraphicsEditor *editor);
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);
void SaveCanvasUndoSnapshot(GraphicsEditor *editor);
u16 *GetTouchHistoryEntry(void *p, s32 idx);
s32 GetClampedCanvasX(GraphicsEditor *editor, s32 v);
s32 GetClampedCanvasY(GraphicsEditor *editor, s32 v);
s32 GetTouchYRelative_021e5dbc(GraphicsCanvasControl *control, s32 idx);
s32 ClampToImageX(GraphicsEditor *editor, s32 v);
s32 ClampToImageY(GraphicsEditor *editor, s32 v);
void DrawCanvasBrushLine(void *p, s32 a, s32 b, s32 c, s32 d, s32 e);
void InitCanvasFloodFill(void *p, s32 a, s32 b, s32 c, s32 d);
s32 GetCanvasPixel(void *p, s32 a, s32 b);
void PlaySoundOnce(GraphicsSound *p, s32 v);
void PlaySoundEffect(GraphicsSound *p, s32 v);
s32 GetCanvasClearColor(GraphicsEditor *editor);
void UpdateUndoButton(GraphicsEditor *editor);
s32 IsCanvasPixelDifferentFromColor(GraphicsEditor *editor, s32 x, s32 y);
void SetControlVisibility(void *p, s32 v);
s32 _s32_div_f(s32 a, s32 b);
void ClampInt_021e4664(s32 *p, s32 lo, s32 hi);
void CommitCanvasRectFill(GraphicsEditor *editor);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void PositionScrollWidget_021f34d0(GraphicsEditor *editor);
void ResetEditorIdleTimer(GraphicsEditor *editor);

void OnGraphicsCanvasTouchDown(GraphicsEditor *editor, GraphicsCanvasControl *control);
}

/* A callback, copied as two words (see updateCallback). */
struct Vec { s32 v[2]; };
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; };
/* Word `off` of the member function pointer table. */
#define TABLE_WORD(off) (*(s32 *)(gPaintScreenCallbacks + (off)))
/* The brush masks 021ffa28/b28/c28/d28, stored as plain numbers: the
 * retail code loads the addresses without relocations. */
#define BRUSH_MASK(address) ((const u8 *)(address))
/* The surface being drawn on. */
#define CURRENT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])
#define SOUND(sound, id) PlaySoundOnce(&editor->sound, (id))

/* Starts the rectangle (both corners) at the touch point in canvas
 * pixels, clamped to the part of the image shown around the scroll
 * position. */
#define SETUP_RECT()                                                          \
    do {                                                                      \
        s32 px = GetClampedCanvasX(editor, control->touchX);                      \
        s32 py = GetClampedCanvasY(editor, control->touchY);                      \
        s32 h, w, zoom, c;                                                      \
        editor->rectX0 = px;                                                \
        editor->rectY0 = py;                                                \
        zoom = editor->zoom;                                                \
        w = zoom * editor->imageWidth;                                            \
        h = zoom * editor->imageHeight;                                            \
        if (w > editor->viewMaxWidth)                                             \
            w = editor->viewMaxWidth;                                             \
        if (h > editor->viewMaxHeight)                                             \
            h = editor->viewMaxHeight;                                             \
        w = _s32_div_f(w, zoom);                                           \
        h = _s32_div_f(h, zoom);                                           \
        c = editor->scrollX;                                                 \
        ClampInt_021e4664(&editor->rectX0, c - w / 2, c + w / 2 - 1);            \
        c = editor->scrollY;                                                 \
        ClampInt_021e4664(&editor->rectY0, c - h / 2, c + h / 2 - 1);            \
        editor->rectX1 = editor->rectX0;                                  \
        editor->rectY1 = editor->rectY0;                                  \
    } while (0)

/* Stylus press on the canvas (probably a callback of canvasControl). Unless
 * a tool restriction or a pending step blocks it: activates main button 1
 * when flag1CDCF is set, saves an undo snapshot for tools 0-4 and 9, takes
 * the touch point in canvas pixels (snapped to 8 px while L or R is held,
 * for tools 0-3, 5-7 and 9 except option 4) and starts the tool:
 * - 0-2: a brush line at the point, step 1, stroke sound 0xB0 + tool;
 * - 9: options 0-2 pick the brush mask; option 4 fills the area under the
 *   point unless its pixel equals GetCanvasClearColor; option 3
 *   starts step 0x13 (brush mask 021ffd28, sound 0xB6); the others draw a
 *   brush line with GetCanvasClearColor's value, step 0x12;
 * - 4: fills the area under the point with 0 when its colour differs;
 * - 6 (stamp), 7 (text): remember the point (rectX1/Y1), steps 2 and 0x11;
 * - 3: remembers the point and starts step 3 (brush mask 021ffd28);
 * - 5: step 8 + shape option;
 * - 8: starts a selection rectangle (step 4), or with a selection (step 5)
 *   grabs it when the point is inside (step 6) or applies it otherwise.
 * Steps 8-16 start a rectangle at the touch point. */
void OnGraphicsCanvasTouchDown(GraphicsEditor *editor, GraphicsCanvasControl *control) {
    s32 x, y, prev, idx, mode;

    if (IsGraphicsEditLocked(editor) != 0)
        return;
    if (editor->canvasTouchEnabled == 0)
        return;
    if (FinishGraphicsToolStep_021f4ea4(editor) != 0)
        return;

    if (editor->touchSeen == 0)
        editor->touchSeen = 1;

    if (editor->flag1CDCF != 0 && editor->subEdit == 0) {
        switch (editor->toolGroup.selected) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            editor->buttons[1].active = 1;
            break;
        }
    }

    mode = editor->toolGroup.selected;
    idx = control->touchIndex;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
        if (!((Bits *)&editor->canvasControl.flags20)->b7)
            SaveCanvasUndoSnapshot(editor);
        break;
    }

    {
        s32 py = control->touchLeft;
        x = GetClampedCanvasX(editor, (s16)(*GetTouchHistoryEntry(gTouchInput, idx) - py));
    }
    y = GetClampedCanvasY(editor, GetTouchYRelative_021e5dbc(control, idx));

    switch (editor->toolGroup.selected) {
    case 9:
        if (editor->tool9OptionGroup.selected == 4)
            break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7: {
        u32 keys = gKeyInput[0x78] ? *(u32 *)gKeyInput : 0;
        if (keys & 0x300) {
            x = ClampToImageX(editor, (x + 4) & ~7);
            y = ClampToImageY(editor, (y + 4) & ~7);
        }
        break;
    }
    }

    mode = editor->toolGroup.selected;
    prev = editor->toolStep;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (prev != 1) {
            DrawCanvasBrushLine(CURRENT_CANVAS, x, y, x, y, 0);
            SOUND(strokeSound, (s16)(editor->toolGroup.selected + 0xb0));
            editor->toolStep = 1;
        }
        break;
    case 9:
        if (prev != 0x12 && prev != 0x13) {
            switch (editor->tool9OptionGroup.selected) {
            case 0:
                editor->brushMask = BRUSH_MASK(0x21ffa28);
                break;
            case 1:
                editor->brushMask = BRUSH_MASK(0x21ffb28);
                break;
            case 2:
                editor->brushMask = BRUSH_MASK(0x21ffc28);
                break;
            }
            switch (editor->tool9OptionGroup.selected) {
            case 4: {
                s32 hit = GetCanvasPixel(CURRENT_CANVAS, x, y);
                if (hit != GetCanvasClearColor(editor)) {
                    s32 v;
                    Vec p;
                    editor->effectRunning = 1;
                    v = GetCanvasClearColor(editor);
                    InitCanvasFloodFill(CURRENT_CANVAS, x, y, v, 0);
                    p.v[0] = TABLE_WORD(0x2a8);
                    p.v[1] = TABLE_WORD(0x2ac) - 0x70;
                    *(Vec *)&editor->updateCallback = p;
                    SOUND(toolSound, 0xa1);
                } else {
                    UpdateUndoButton(editor);
                    PlaySoundEffect(&editor->soundEffects, 5);
                }
                break;
            }
            case 3:
                editor->rectX1 = x;
                editor->rectY1 = y;
                editor->brushMask = BRUSH_MASK(0x21ffd28);
                editor->toolStep = 0x13;
                SOUND(toolSound, 0xb6);
                break;
            default: {
                s32 v = GetCanvasClearColor(editor);
                DrawCanvasBrushLine(CURRENT_CANVAS, x, y, x, y, v);
                SOUND(strokeSound, 0xa0);
                editor->toolStep = 0x12;
                break;
            }
            }
        }
        break;
    case 4:
        if (IsCanvasPixelDifferentFromColor(editor, x, y) != 0) {
            editor->effectRunning = 1;
            InitCanvasFloodFill(CURRENT_CANVAS, x, y, 0, 0);
            Vec p;
            p.v[0] = TABLE_WORD(0x2a0);
            p.v[1] = TABLE_WORD(0x2a4) - 0x70;
            *(Vec *)&editor->updateCallback = p;
            SOUND(toolSound, 0xa1);
        } else {
            UpdateUndoButton(editor);
            PlaySoundEffect(&editor->soundEffects, 5);
        }
        break;
    case 6:
        editor->rectX1 = x;
        editor->rectY1 = y;
        editor->toolStep = 2;
        SOUND(toolSound, 0x9e);
        SetControlVisibility(&editor->toolPanel[6], 0);
        break;
    case 7:
        editor->rectX1 = x;
        editor->rectY1 = y;
        editor->toolStep = 0x11;
        SOUND(toolSound, 0x9e);
        break;
    case 3:
        editor->rectX1 = x;
        editor->rectY1 = y;
        if (editor->toolStep != 3) {
            editor->brushMask = BRUSH_MASK(0x21ffd28);
            editor->toolStep = 3;
            SOUND(toolSound, 0xb6);
        }
        break;
    case 5: {
        switch (editor->shapeGroup.selected) {
        case 0: editor->toolStep = 8; break;
        case 1: editor->toolStep = 9; break;
        case 2: editor->toolStep = 10; break;
        case 3: editor->toolStep = 11; break;
        case 4: editor->toolStep = 12; break;
        case 5: editor->toolStep = 13; break;
        case 6: editor->toolStep = 14; break;
        case 7: editor->toolStep = 15; break;
        case 8: editor->toolStep = 16; break;
        }
        break;
    }
    }

    {
        s32 cur = editor->toolStep;
        if (cur != prev) {
            switch (cur) {
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
                SETUP_RECT();
                SOUND(toolSound, 0x2f);
                break;
            }
        }
    }

    if (editor->toolGroup.selected == 8) {
        switch (editor->toolStep) {
        case 4:
            break;
        case 5: {
            s32 lo = editor->rectX0, ylo = editor->rectY0;
            s32 hi = editor->rectX1, yhi = editor->rectY1;
            if (lo > hi) {
                s32 t = lo;
                lo = hi;
                hi = t;
            }
            if (ylo > yhi) {
                s32 t = ylo;
                ylo = yhi;
                yhi = t;
            }
            if (x >= lo && x <= hi && y >= ylo && y <= yhi) {
                editor->grabX = GetClampedCanvasX(editor, control->touchX);
                editor->grabY = GetClampedCanvasY(editor, control->touchY);
                editor->toolStep = 6;
                CommitCanvasRectFill(editor);
                editor->canvasChanged = 1;
                SOUND(toolSound, 0x32);
            } else {
                u8 *obj;
                ApplyGraphicsSelection(editor);
                obj = (u8 *)&editor->buttons[editor->subEdit ? 3 : 1];
                ((Bits *)(obj + 0x2c))->b0 = 1; /* active */
            }
            break;
        }
        case 6:
            break;
        default:
            SETUP_RECT();
            PositionScrollWidget_021f34d0(editor);
            editor->toolStep = 4;
            editor->selectionLifted = 0;
            SOUND(toolSound, 0x2f);
            break;
        }
    }

    ResetEditorIdleTimer(editor);
}
