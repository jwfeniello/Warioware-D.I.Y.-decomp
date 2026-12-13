/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsMainModeControls ov017_021ef5c4_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define gGraphicsEditColor target_021a2b78
#define SetEntryAnimation target_02011960
#define SelectRadioButton target_02011cc8
#define RefreshGraphicsCanvasControls target_021ef030
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern s16 gGraphicsEditColor; /* colour, probably */
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void SelectRadioButton(void *, s16);
void RefreshGraphicsCanvasControls(void *);

/* Controls of the main tools: runs the common control refresh, then sets
 * the active bits of the main controls and of tool buttons 3, 6 and 7 (some
 * follow subEditLarge), hides the frame panel, selects the current colour and
 * shows widget 7 of 0xD8B8 with the subEditLarge state. Bitfield stores
 * of the active bits compile in another order here, so they are written
 * with GRAPHICS_SET_ACTIVE. */
void ShowGraphicsMainModeControls(GraphicsEditor *editor) {
    s32 notLarge;

    RefreshGraphicsCanvasControls(editor);
    GRAPHICS_SET_ACTIVE(&editor->buttons[1], 0);
    GRAPHICS_SET_ACTIVE(&editor->buttons[3], 1);
    GRAPHICS_SET_ACTIVE(&editor->buttons[21], editor->subEditLarge);
    GRAPHICS_SET_ACTIVE(&editor->buttons[19], editor->subEditLarge);
    GRAPHICS_SET_ACTIVE(&editor->buttons[20], editor->subEditLarge);
    GRAPHICS_SET_ACTIVE(&editor->buttons[22], 1);
    GRAPHICS_SET_ACTIVE(&editor->buttons[23], 0);
    if (editor->subEditLarge == 0) {
        notLarge = 1;
    } else {
        notLarge = 0;
    }
    /* buttons[24].active, written as one byte offset: through the struct
     * the store compiles in another order. */
    *((u8 *) editor + 0xB1D4) = (u8) ((*((u8 *) editor + 0xB1D4) & ~1) | (notLarge & 1));
    GRAPHICS_SET_ACTIVE(&editor->toolButtons[6].widget, editor->subEditLarge);
    GRAPHICS_SET_ACTIVE(&editor->toolButtons[3].widget, editor->subEditLarge);
    GRAPHICS_SET_ACTIVE(&editor->toolButtons[7].widget, editor->subEditLarge);
    SetControlVisibility(&editor->frameList, 0);
    SelectRadioButton(&editor->colorGroup, gGraphicsEditColor);
    SetControlVisibility(&editor->toolCursors[0], 1);
    SetEntryAnimation(&editor->toolPanel[7], 0, (s32) editor->subEditLarge);
    SetControlVisibility(&editor->toolPanel[7], 1);
    SetControlVisibility(&editor->toolPanel[6], 0);
    SetControlVisibility(&editor->playerList, 0);
}
