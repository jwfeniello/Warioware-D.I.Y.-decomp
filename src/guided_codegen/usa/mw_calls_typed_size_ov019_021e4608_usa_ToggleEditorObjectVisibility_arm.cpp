/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorObjectVisibility ov019_021e4608_usa_ToggleEditorObjectVisibility
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ResetEditorIdleTimer target_02039d3c
#define IsObjectRuleSlotUsed target_02030a34
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* EditorControl.flags as bit fields: bit 3 is CONTROL_VISIBLE. */
struct Flags {
  u8 low : 3, focus : 1, rest : 4;
};
extern "C" {
extern u8 gSaveManagerHigh[];
void ActivateButtonAndPlaySound(MicrogameEditor *, void *, int, int, int),
    AnimatePromptTextFromTable(MicrogameEditor *, void *, int, int), SetControlVisibility(EditorControl *, int),
    ResetEditorIdleTimer(MicrogameEditor *);
int IsObjectRuleSlotUsed(u8 *, int, int);
}

/* toggle2B74C, read unsigned: the signed field compiles differently. */
#define SHOW_OBJECTS (*(u8 *)&editor->toggle2B74C)

/* Button that flips toggle2B74C (probably "show the object markers"):
 * animates the button (pressed while off) and its prompt text, then for
 * each object shows controls9468[i] when the toggle is on and the object
 * exists (rule 0 is used), and controls7ED8[i] when the preview is paused
 * or controls9468[i] is shown. Resets the idle timer. The flags byte is
 * addressed as control + 32 so the control's address is reused;
 * &controls9468[i].flags compiles differently. */
extern "C" void ToggleEditorObjectVisibility(MicrogameEditor *editor,
                                             void *button) {
  SHOW_OBJECTS = !SHOW_OBJECTS;
  ActivateButtonAndPlaySound(editor, button, !SHOW_OBJECTS, 1, 0);
  AnimatePromptTextFromTable(editor, button, SHOW_OBJECTS, 0);
  for (int i = 0; i < EDITOR_OBJECTS; ++i) {
    bool visible =
        SHOW_OBJECTS && IsObjectRuleSlotUsed(*(u8 **)(gSaveManagerHigh + 0xb2c), i, 0);
    SetControlVisibility(&editor->controls9468[i], visible);
    SetControlVisibility(
        &editor->controls7ED8[i],
        editor->runtime.paused ||
            ((Flags *)((u8 *)&editor->controls9468[i] + 32))->focus);
  }
  ResetEditorIdleTimer(editor);
}
