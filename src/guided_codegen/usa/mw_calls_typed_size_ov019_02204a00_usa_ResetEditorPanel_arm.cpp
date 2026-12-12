/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorPanel ov019_02204a00_usa_ResetEditorPanel
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorPanelTilemap_021f7c94 target_021f7c94
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define SnapWidgetToAbsolutePosition target_0200ef04
#define SetEditorListControlsVisibility target_02034430
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
struct Display {
  u8 pad[0x188];
  int mode;
};
extern "C" {
extern Display target_020c94f4;
void LoadEditorPanelTiles_Surface25A0(u8 *, int, int, int, int);
void LoadEditorPanelTiles_Surface25C8(u8 *, int, int, int, int);
void LoadEditorPanelTilemap_021f7c94(u8 *);
void LoadEditorListTilemap_021f7bf8(u8 *);
void SnapWidgetToAbsolutePosition(u8 *);
void StartWidgetMotionDefault(u8 *, int, int, int, int, int);
}
extern "C" void ResetEditorPanel(u8 *editor) {
  target_020c94f4.mode = 5;
  *(MemberCallbackRecord *)(editor + 0xf3cc) = target_020bfc00;
  *(MemberCallbackRecord *)(editor + 0xf844) = target_020bfc00;
  *(MemberCallbackRecord *)(editor + 0x11044) = target_020bfc00;
  SetEditorListControlsVisibility(editor + 0x5ed08, 0);
  SetControlVisibility(editor + 0xf370, 0);
  SetControlVisibility(editor + 0xf7e8, 0);
  SetControlVisibility(editor + 0xfe28, 0);
  SetControlVisibility(editor + 0x10fe8, 0);
  SetControlVisibility(editor + 0x117f0, 1);
  LoadEditorPanelTiles_Surface25A0(editor, 23, 1, *(int *)(editor + 0x2b858) + 18, 21);
  LoadEditorPanelTiles_Surface25C8(editor, 39, 1, *(int *)(editor + 0x2b858), 18);
  LoadEditorPanelTilemap_021f7c94(editor);
  LoadEditorListTilemap_021f7bf8(editor);
  SnapWidgetToAbsolutePosition(editor + 0xec00);
  StartWidgetMotionDefault(editor + 0xec24, 0, -1, -12, 147, 4);
  StartWidgetMotionDefault(editor + 0xec24, 8, -1, -12, 0, 0);
  StartWidgetMotionDefault(editor + 0xec24, 20, -1, -12, 0, 0);
  {
    MemberCallbackRecord p = {target_0220b5e0[8].functionAddress,
                              target_0220b5e0[8].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xecb4) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[157].functionAddress,
                              target_0220b5e0[157].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  editor[0x2b854] = !editor[0x2b854];
}
