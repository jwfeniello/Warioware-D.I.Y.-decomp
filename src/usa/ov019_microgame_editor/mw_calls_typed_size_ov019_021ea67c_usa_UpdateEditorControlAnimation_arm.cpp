/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorControlAnimation_021ea67c ov019_021ea67c_usa_UpdateEditorControlAnimation
#define gMicrogameEditorCallbacks target_0220b5e0
#define CopyTilemapRectangle target_0200906c
#define FillTileRect_02008ec0 target_02008ec0
#define RestartSpriteImageAnimation target_02011910
#define SetMotionOffset target_0200e560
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
    FillTileRect_02008ec0(u8 *, int, int, int, int, int), RestartSpriteImageAnimation(EditorControl *),
    SetMotionOffset(EditorSprite *, short, short), SetControlVisibility(EditorPanel *, int);
}

/* Preview step run from panelF370's onUpdate, like
 * UpdateEditorControlAnimation_021ea530 but showing tilemaps[3] in the
 * 24 x 16 tile area at (4, 7) without flashing. After 20 ticks (20.12) it
 * clears the area, puts the preview position back to (0, 0) and
 * spriteF5B8 there, updates the animation of controlF448, shows
 * panelF370, resets its time, makes callback 194 the next step and calls
 * the panel's slot 3. */
extern "C" void UpdateEditorControlAnimation_021ea67c(MicrogameEditor *editor) {
  CopyTilemapRectangle(target_021a0b20, 4, 7, 24, 16, editor->tilemaps[3], 0, 0);
  if (editor->panelF370.time >= 0x14000) {
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    editor->previewX = 0;
    editor->previewY = 0;
    RestartSpriteImageAnimation(&editor->controlF448);
    SetMotionOffset(&editor->spriteF5B8, (short)(editor->previewX / 4096),
                      (short)(editor->previewY / 4096));
    SetControlVisibility(&editor->panelF370, 1);
    editor->panelF370.time = 0;
    MemberCallbackRecord p = {gMicrogameEditorCallbacks[194].functionAddress,
                              gMicrogameEditorCallbacks[194].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->panelF370.onUpdate = p;
    ((PanelObject *)&editor->panelF370)->slot3(0);
  }
}
