/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowObjectInfoPanel ov019_02203568_usa_point_update
#define GetEditorToolbarOffset target_02203634
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The editor's member callbacks (8 bytes each). */
extern EditorCallback target_0220b5e0[];
s16 GetEditorToolbarOffset(MicrogameEditor *);
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16 x, s32 y, u16, u8);

#define INFO_PANEL_FINISH_CALLBACK 40
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 0x70

/* Shows objectInfoPanel and moves it to (256, GetEditorToolbarOffset)
 * (MoveWidgetToAbsolutePositionAlt arguments 8, 4); its onFinish becomes
 * callback 40. */
void ShowObjectInfoPanel(MicrogameEditor *editor) {
    s16 y;

    SetControlVisibility(&editor->objectInfoPanel, 1);
    y = GetEditorToolbarOffset(editor);
    MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 0x100, (s32) y, 8U, 4);
    {
        EditorCallback onFinish;
        onFinish.words[0] = target_0220b5e0[INFO_PANEL_FINISH_CALLBACK].words[0];
        onFinish.words[1] = target_0220b5e0[INFO_PANEL_FINISH_CALLBACK].words[1] - THIS_ADJUSTMENT;
        editor->objectInfoPanel.onFinish = onFinish;
    }
}
