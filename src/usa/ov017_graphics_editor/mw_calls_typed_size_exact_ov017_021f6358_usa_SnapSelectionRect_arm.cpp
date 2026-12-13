/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapSelectionRect ov017_021f6358_usa_SnapSelectionRect
#define gKeyInput target_020c975c
#define ClampToImageX target_021f5d68
#define ClampToImageY target_021f5da8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/graphics_editor.h"

/* The pad input record gKeyInput: held keys, valid while +0x78 is
 * set. */
struct PadInput {
    u32 keys;
    u8 pad[0x78 - 4];
    u8 valid;
};

extern "C" {
extern PadInput gKeyInput;
s32 ClampToImageX(GraphicsEditor *editor, s32 x);
s32 ClampToImageY(GraphicsEditor *editor, s32 y);
}

#define PAD_R 0x100
#define PAD_L 0x200

/* Rounds to the nearest multiple of 8. */
#define SNAP(v) (((v) + 4) & ~7)

/* Snaps both corners so that the rectangle covers whole 8 px cells. */
#define ORDER(a, b)                  \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else {                         \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }
#define ORDER_STRICT(a, b)           \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else if ((a) > (b)) {          \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }

/* While L or R is held, snaps the dragged rectangle (rectX0..rectY1) to
 * the 8 px grid. Steps 4 (selection) and 11-16 get cell-covering corners;
 * steps 2 (stamp) and 17 (text) snap the points; steps 8-10 (shape options
 * 0-2, probably lines) snap the points, make them cell-covering where they
 * differ and clamp them to the image. */
extern "C" void SnapSelectionRect(GraphicsEditor *editor)
{
    u32 keys = gKeyInput.valid != 0 ? gKeyInput.keys : 0;
    if (!(keys & (PAD_R | PAD_L))) return;

    /* toolStep is compared unsigned here (the signed form compiles
     * differently) except in the last test. */
    switch ((u32)editor->toolStep) {
    case GRAPHICS_STEP_SELECTION_DRAG:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        ORDER(editor->rectX0, editor->rectX1);
        ORDER(editor->rectY0, editor->rectY1);
        break;
    case 2:
    case 17:
        editor->rectX0 = SNAP(editor->rectX0);
        editor->rectY0 = SNAP(editor->rectY0);
        editor->rectX1 = SNAP(editor->rectX1);
        editor->rectY1 = SNAP(editor->rectY1);
        break;
    case 8:
    case 9:
    case 10:
        editor->rectX0 = SNAP(editor->rectX0);
        editor->rectX1 = SNAP(editor->rectX1);
        editor->rectY0 = SNAP(editor->rectY0);
        editor->rectY1 = SNAP(editor->rectY1);
        ORDER_STRICT(editor->rectX0, editor->rectX1);
        ORDER_STRICT(editor->rectY0, editor->rectY1);
        break;
    }

    if ((u32)editor->toolStep == 8 || (u32)editor->toolStep == 9 || editor->toolStep == 10) {
        editor->rectX0 = ClampToImageX(editor, editor->rectX0);
        editor->rectY0 = ClampToImageY(editor, editor->rectY0);
        editor->rectX1 = ClampToImageX(editor, editor->rectX1);
        editor->rectY1 = ClampToImageY(editor, editor->rectY1);
    }
}
