/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchDrag ov017_021e675c_usa_variable_lifetimes
#define PlaySoundOnce target_02005bbc
#define DrawCanvasBrushLine target_02013418
#define gKeyInput target_020c975c
#define gTouchInput target_020c97d8
#define gGraphicsEditFrame target_021a2c88
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define GetClampedCanvasX target_021f5cd8
#define GetClampedCanvasY target_021f5d20
#define ClampToImageX target_021f5d68
#define ClampToImageY target_021f5da8
#define GetCanvasClearColor target_021f5de8
#define GetTouchHistoryEntry target_02005950
#define ResetEditorIdleTimer target_02039d3c
#define IsGraphicsEditLocked target_021f5f7c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Declared without parameters, as in the matched source. */
int PlaySoundOnce();
int DrawCanvasBrushLine();
int ResetEditorIdleTimer();
int target_021e69cc(); /* drag edge scrolling and the rectangle steps */
extern u8 gKeyInput[]; /* pad state: u32 keys at 0, valid flag at 0x78 */
extern u8 gTouchInput[]; /* touch history */
extern s32 gGraphicsEditFrame;  /* frame being edited */
s16 GetTouchYRelative_021e5dbc();
s32 GetClampedCanvasX();
s32 GetClampedCanvasY();
s32 ClampToImageX();
s32 ClampToImageY();
s32 GetCanvasClearColor();
s32 IsGraphicsEditLocked();
u16 * GetTouchHistoryEntry();

/* L or R held: positions snap to the 8 px grid. */
#define KEYS_L_R 0x300

/* Stylus drag on the canvas (probably a callback of canvasControl). Unless
 * a tool restriction blocks it and while canvasTouchEnabled is set: takes
 * the previous and the current touch point in canvas pixels (snapped to
 * 8 px while L or R is held) and, for tools 0-2 in step 1 or tool 9
 * (options other than 3 and 4) in step 0x12, draws a brush line between
 * them with the stroke sound. Then runs 021e69cc. */
void OnGraphicsCanvasTouchDrag(GraphicsEditor *editor, GraphicsCanvasControl *control) {
    s16 option;
    s16 tool;
    s16 left;

    s32 keys;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u8 index;

    if ((IsGraphicsEditLocked() == 0) && (editor->canvasTouchEnabled != 0)) {
        index = control->touchIndex;
        left = control->touchLeft;
        x0 = GetClampedCanvasX(editor, (s16) (*GetTouchHistoryEntry(gTouchInput, index + 1) - left));
        y0 = GetClampedCanvasY(editor, GetTouchYRelative_021e5dbc(control, index + 1));
        left = control->touchLeft;
        x1 = GetClampedCanvasX(editor, (s16) (*GetTouchHistoryEntry(gTouchInput, index) - left));
        y1 = GetClampedCanvasY(editor, GetTouchYRelative_021e5dbc(control, index));
        if (*(u8 *)(gKeyInput + 0x78) != 0) {
            keys = *(s32 *)gKeyInput;
        } else {
            keys = 0;
        }
        if (keys & KEYS_L_R) {
            x0 = ClampToImageX(editor, (x0 + 4) & ~7);
            y0 = ClampToImageY(editor, (y0 + 4) & ~7);
            x1 = ClampToImageX(editor, (x1 + 4) & ~7);
            y1 = ClampToImageY(editor, (y1 + 4) & ~7);
        }
        tool = editor->toolGroup.selected;
        switch (tool) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            if (editor->toolStep == 1) {
                PlaySoundOnce(&editor->strokeSound, (s16) (tool + 0xB0));
                DrawCanvasBrushLine(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer], x0, y0, x1, y1, GetCanvasClearColor(editor));
            }
            break;
        case 9:
            option = editor->tool9OptionGroup.selected;
            if ((option != 3) && (option != 4)) {
                if (editor->toolStep == 0x12) {
                    PlaySoundOnce(&editor->strokeSound, 0xA0);
                    DrawCanvasBrushLine(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer], x0, y0, x1, y1, GetCanvasClearColor(editor));
                }
            }
            break;
        }
        ResetEditorIdleTimer(editor);
        target_021e69cc(editor, control);
    }
}
