/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvalidateEditorListItems ov019_021fc764_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define ClearEditorActionHighlights ov019_021fd344_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define AnimateEditorSlotControlMove target_021fd270
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

void AnimateEditorSlotControlMove(void *, s32, s32);

/* Makes the list show its scroll target, then enables both list panels and
 * their controls. The loops keep the generated shape (element pointer, then
 * the counter step between load and store); plain for loops allocate
 * registers differently. */
void InvalidateEditorListItems(MicrogameEditor *editor) {
    EditorControl *control;
    s32 i;
    s32 j;
    u8 flags;

    editor->listScrollTarget = editor->listScroll;
    j = 0;
    editor->listPanelA.inputFlags = (u8) ((editor->listPanelA.inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    do {
        control = editor->listControlsA + j;
        flags = control->inputFlags;
        j += 1;
        control->inputFlags = (s8) ((flags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    } while (j < 7);
    i = 0;
    editor->listPanelB.inputFlags = (u8) ((editor->listPanelB.inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    do {
        control = editor->listControlsB + i;
        flags = control->inputFlags;
        i += 1;
        control->inputFlags = (s8) ((flags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    } while (i < 22);
}

/* Disables controls 2 and 1 of the group at 0xEDB0, animating control 1
 * back (AnimateEditorSlotControlMove(editor, 1, 3)), and the same for
 * control 0 when it is enabled. The function has no result; the u32 return
 * reproduces what is left in r0 (the enabled bit, or editor + 0xE000). */
u32 ClearEditorActionHighlights(MicrogameEditor *editor) {
    u32 enabled;

    editor->controlsEDB0[2].inputFlags = (u8) (editor->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED);
    AnimateEditorSlotControlMove(editor, 1, 3);
    editor->controlsEDB0[1].inputFlags = (u8) (editor->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED);
    /* CONTROL_ENABLED of control 0, read as a bit field. */
    enabled = (u32) (editor->controlsEDB0[0].inputFlags << 31) >> 31;
    if (enabled == 0) {
        return enabled;
    }
    AnimateEditorSlotControlMove(editor, 0, 3);
    editor->controlsEDB0[0].inputFlags = (u8) (editor->controlsEDB0[0].inputFlags & ~CONTROL_ENABLED);
    return (u32) ((u8 *) editor + 0xE000);
}
