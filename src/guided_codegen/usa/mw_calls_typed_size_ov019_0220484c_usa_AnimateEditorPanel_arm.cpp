/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorPanel ov019_0220484c_usa_AnimateEditorPanel
#define StartWidgetMotionDefault target_0200d75c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTilemap_021f7c94 target_021f7c94
#define SnapWidgetToAbsolutePosition target_0200ef04
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void LoadEditorPanelTiles_Surface25A0(u8 *, int, int, int, int);
void LoadEditorPanelTilemap_021f7c94(u8 *);
void SnapWidgetToAbsolutePosition(u8 *);
void StartWidgetMotionDefault(u8 *, int, int, int, int, int);
}
extern "C" void AnimateEditorPanel(u8 *editor) {
  LoadEditorPanelTiles_Surface25A0(editor, 23, 1, *(int *)(editor + 0x2b858) + 11, 21);
  LoadEditorPanelTilemap_021f7c94(editor);
  editor[0xec2c] &= ~1;
  SnapWidgetToAbsolutePosition(editor + 0xec00);
  short y = *(short *)(editor + 0xec3a);
  StartWidgetMotionDefault(editor + 0xec24, 0, -1, *(short *)(editor + 0xec38), y, 4);
  StartWidgetMotionDefault(editor + 0xec24, 8, -1, -12, y, 4);
  StartWidgetMotionDefault(editor + 0xec24, 16, -1, -12, 56, 0);
  StartWidgetMotionDefault(editor + 0xec24, 28, -1, -12, 56, 0);
  {
    MemberCallbackRecord p = {target_0220b5e0[30].functionAddress,
                              target_0220b5e0[30].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xecb4) = p;
  }
  editor[0x2b854] = !editor[0x2b854];
}
