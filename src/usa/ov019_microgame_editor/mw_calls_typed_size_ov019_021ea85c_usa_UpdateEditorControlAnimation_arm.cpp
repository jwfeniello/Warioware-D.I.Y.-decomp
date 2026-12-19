/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorControlAnimation_021ea85c ov019_021ea85c_usa_UpdateEditorControlAnimation
#define gMicrogameEditorCallbacks target_0220b5e0
#define CopyTilemapRectangle target_0200906c
#define FillTileRect_02008ec0 target_02008ec0
#define SetControlVisibility target_0200ea20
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
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    FillTileRect_02008ec0(u8 *, int, int, int, int, int), SetControlVisibility(EditorPanel *, int);
}

/* Preview step run from panelF7E8's onUpdate: for 20 ticks (20.12) it
 * flashes the 24 x 16 tile area at (4, 7) of the layer, switching between
 * tilemaps[0] and [1] every 4 ticks. Then it clears the area; in state 24
 * with pickedValue 0 or 2 it sets imageF4 of controlsF8C0[2]. Shows
 * panelF7E8, resets its time, makes callback 87 the next step (this
 * adjustment reduced by 112) and calls the panel's slot 3. */
extern "C" void UpdateEditorControlAnimation_021ea85c(MicrogameEditor *editor) {
  CopyTilemapRectangle(target_021a0b20, 4, 7, 24, 16,
                       (((editor->panelF7E8.time / 4096) >> 2) & 1)
                           ? editor->tilemaps[0]
                           : editor->tilemaps[1],
                       0, 0);
  if (editor->panelF7E8.time >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    if (editor->state.current == EDITOR_SWITCH_TEST &&
        (editor->pickedValue == 0 || editor->pickedValue == 2))
      editor->controlsF8C0[2].imageF4 = 1;
    SetControlVisibility(&editor->panelF7E8, 1);
    editor->panelF7E8.time = 0;
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[87].functionAddress,
                              gMicrogameEditorCallbacks[87].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->panelF7E8.onUpdate = p;
    ((PanelObject *)&editor->panelF7E8)->slot3(0);
  }
}
