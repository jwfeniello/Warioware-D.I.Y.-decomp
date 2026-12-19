/* WarioWare D.I.Y., ARM946E-S. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishEditorListScroll ov019_02204ce8_usa_point_update
#define SetEntryAnimation target_02011960
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The editor's member callbacks (8 bytes each). */
extern EditorCallback gMicrogameEditorCallbacks[];
void SetEntryAnimation(EditorControl *, s32, s32 animation);

#define SCROLL_ARROW_ACTIVE 0
#define SCROLL_ARROW_INACTIVE 2
#define LIST_PANEL_CALLBACK 25
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 0x70

/* Clears CONTROL_BUSY on the scene control; gives both scroll arrows
 * (listControlsB[9] and [15]) animation 0 while the list can scroll
 * (GetEditorRemainingSpace > 0), 2 when it cannot; resets listControlsA[6]
 * to animation 0, sets imageF4 on control118C8 and control11B10 and makes
 * callback 25 listPanelA's onUpdate. */
void FinishEditorListScroll(MicrogameEditor *editor) {
    s32 remaining;
    s32 animation;
    s32 animation2;

    editor->control.flags &= ~CONTROL_BUSY;
    remaining = editor->listRows - (editor->listRowOffset + editor->listVisibleRows);
    if (remaining >= 1) {
        animation = SCROLL_ARROW_ACTIVE;
    } else {
        animation = SCROLL_ARROW_INACTIVE;
    }
    SetEntryAnimation(&editor->listControlsB[9], 0, animation);
    if (remaining >= 1) {
        animation2 = SCROLL_ARROW_ACTIVE;
    } else {
        animation2 = SCROLL_ARROW_INACTIVE;
    }
    SetEntryAnimation(&editor->listControlsB[15], 0, animation2);
    SetEntryAnimation(&editor->listControlsA[6], 0, 0);
    editor->control118C8.imageF4 = 1;
    editor->control11B10.imageF4 = 1;
    {
        EditorCallback callback;
        callback.words[0] = gMicrogameEditorCallbacks[LIST_PANEL_CALLBACK].words[0];
        callback.words[1] = gMicrogameEditorCallbacks[LIST_PANEL_CALLBACK].words[1] - THIS_ADJUSTMENT;
        editor->listPanelA.onUpdate = callback;
    }
}
