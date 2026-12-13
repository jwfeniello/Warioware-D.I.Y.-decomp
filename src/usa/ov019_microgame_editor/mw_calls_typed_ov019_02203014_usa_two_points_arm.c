/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScrolledPanelSlideA ov019_02203014_usa_two_points
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gScreens target_020c94f4
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* Background layer settings; +0xB4 is the main-screen scroll x. */
extern int gScreens;
#define MAIN_SCROLL_X (*(s32 *)((u8 *)&gScreens + 0xb4))
/* The editor's member callbacks (8 bytes each). */
extern EditorCallback target_0220b5e0[];
extern void SetControlPositionAndRefresh(EditorPanel *, s16 x, s16 y),
    MoveWidgetToAbsolutePositionAlt(EditorPanel *, s16 x, s16 y, int, int);
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 0x70

/* Starts sliding `panel` out to the left: puts it at x = -(main-screen
 * scroll x), at the list scroll (y = -listScrollTarget x 8), and moves it
 * to x = -256 (MoveWidgetToAbsolutePositionAlt arguments 7, 2). Its
 * onUpdate becomes callback 263 and its onFinish callback 259. */
void SetupScrolledPanelSlideA(MicrogameEditor *editor, EditorPanel *panel) {
    EditorCallback onUpdate, onFinish;
    s16 x = (s16)-MAIN_SCROLL_X;
    s16 y = (s16)(-editor->listScrollTarget * 8);

    SetControlPositionAndRefresh(panel, x, y);
    MoveWidgetToAbsolutePositionAlt(panel, -256, y, 7, 2);
    onUpdate.words[0] = target_0220b5e0[263].words[0];
    onUpdate.words[1] = target_0220b5e0[263].words[1] - THIS_ADJUSTMENT;
    panel->onUpdate = onUpdate;
    onFinish.words[0] = target_0220b5e0[259].words[0];
    onFinish.words[1] = target_0220b5e0[259].words[1] - THIS_ADJUSTMENT;
    panel->onFinish = onFinish;
}
