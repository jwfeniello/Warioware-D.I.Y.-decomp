/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorControlPosition ov019_021ea970_usa_ToggleEditorControlPosition
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/microgame_editor.h"
/* An EditorPanel seen through its vtable; slot 3 is called with 0 when a
 * preview step restarts (meaning unknown). */
class PanelObject {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};
extern "C" {
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
}

/* Preview step run from panelF7E8's onUpdate: every 16 ticks (20.12),
 * while controlsF8C0[2] has imageF4 set, flips spriteFD10's switchOn
 * (probably the switch shown blinking), makes callback 189 the next step (this adjustment
 * reduced by 112) and calls the panel's slot 3. */
extern "C" void ToggleEditorControlPosition(MicrogameEditor *editor) {
  if (editor->panelF7E8.time >= 0x10000 && editor->controlsF8C0[2].imageF4) {
    editor->spriteFD10.switchOn = !editor->spriteFD10.switchOn;
    MemberCallbackRecord p = {target_0220b5e0[189].functionAddress,
                              target_0220b5e0[189].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->panelF7E8.onUpdate = p;
    ((PanelObject *)&editor->panelF7E8)->slot3(0);
  }
}
