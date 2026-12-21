typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void SetControlVisibility(EditorControl *, int), DrawEditorExampleCaption(MicrogameEditor *, int);
/* Per example: the tick its caption starts, and the tick it ends. */
extern const u8 gExampleCaptionStartTicks[];
extern const unsigned short gExampleEndTicks[];
}

/* Update step of the example animation (`example`) on examplePanel: types
 * out its caption, one character every 2 ticks from the example's start
 * tick. When the panel's time reaches the example's end tick it resets
 * examplePanel's time, makes callback 183 the next step (this adjustment
 * reduced by 112), hides the five example controls and clears the
 * caption. */
extern "C" void UpdateEditorExample(MicrogameEditor *editor,
                                         EditorPanel *panel) {
  int index = editor->example;
  DrawEditorExampleCaption(editor,
                            (panel->time / 4096 - gExampleCaptionStartTicks[index]) / 2);
  if (panel->time >= (gExampleEndTicks[editor->example] << 12)) {
    editor->examplePanel.time = 0;
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[183].functionAddress,
                              gMicrogameEditorCallbacks[183].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->examplePanel.onUpdate = p;
    SetControlVisibility(&editor->exampleControls[0], 0);
    SetControlVisibility(&editor->exampleControls[1], 0);
    SetControlVisibility(&editor->exampleControls[2], 0);
    SetControlVisibility(&editor->exampleControls[3], 0);
    SetControlVisibility(&editor->exampleControls[4], 0);
    DrawEditorExampleCaption(editor, 0);
  }
}
