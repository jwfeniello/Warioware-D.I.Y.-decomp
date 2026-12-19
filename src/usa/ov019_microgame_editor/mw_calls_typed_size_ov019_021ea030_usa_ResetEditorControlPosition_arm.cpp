/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorControlPosition ov019_021ea030_usa_ResetEditorControlPosition
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
}
/* An EditorPanel seen through its vtable; slot 3 is called with 0 when a
 * preview step restarts (meaning unknown). */
class PanelObject {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};

/* Preview step run from panelF370's onUpdate: clears spriteF5B8's elapsed;
 * once the panel's time reaches 8 ticks (20.12) it resets the time, makes
 * callback 201 the next step (this adjustment reduced by 112), calls the
 * panel's slot 3 with 0 and clears spriteF6D0's started. */
extern "C" void ResetEditorControlPosition(MicrogameEditor *editor) {
  editor->spriteF5B8.elapsed = 0;
  if (editor->panelF370.time >= 0x8000) {
    editor->panelF370.time = 0;
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[201].functionAddress,
                              gMicrogameEditorCallbacks[201].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->panelF370.onUpdate = p;
    ((PanelObject *)&editor->panelF370)->slot3(0);
    editor->spriteF6D0.started = 0;
  }
}
