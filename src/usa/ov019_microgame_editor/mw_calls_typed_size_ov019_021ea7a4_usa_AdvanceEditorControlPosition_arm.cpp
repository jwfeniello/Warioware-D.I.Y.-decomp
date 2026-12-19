/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorControlPosition ov019_021ea7a4_usa_AdvanceEditorControlPosition
#define gMicrogameEditorCallbacks target_0220b5e0
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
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
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern u8 target_021a0b20[];  /* a tile layer, probably on the sub screen */
void FillTileRect_02008ec0(u8 *, int, int, int, int, int);
}

/* Preview step run from panelF7E8's onUpdate: after 20 ticks (20.12) it
 * clears the 24 x 16 tile area at (4, 7) of the layer; in state 24 with
 * pickedValue 0 or 2 it sets imageF4 of controlsF8C0[2] (which lets
 * ToggleEditorControlPosition blink spriteFD10). Then resets the panel's
 * time, makes callback 192 the next step (this adjustment reduced by 112)
 * and calls the panel's slot 3. */
extern "C" void AdvanceEditorControlPosition(MicrogameEditor *editor) {
  if (editor->panelF7E8.time >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    if (editor->state.current == EDITOR_SWITCH_TEST &&
        (editor->pickedValue == 0 || editor->pickedValue == 2))
      editor->controlsF8C0[2].imageF4 = 1;
    editor->panelF7E8.time = 0;
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[192].functionAddress,
                              gMicrogameEditorCallbacks[192].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->panelF7E8.onUpdate = p;
    ((PanelObject *)&editor->panelF7E8)->slot3(0);
  }
}
