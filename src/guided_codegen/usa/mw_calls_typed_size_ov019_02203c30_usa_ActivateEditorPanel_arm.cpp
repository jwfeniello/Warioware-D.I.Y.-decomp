/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEditorPanel_02203c30 ov019_02203c30_usa_ActivateEditorPanel
#define SetControlVisibility target_0200ea20
#define LoadEditorPanelTilemaps_021f7a04 target_021f7a04
#define LoadEditorComparisonPreview target_021f920c
#define SetEditorListControlsVisibility target_02034430
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void LoadEditorPanelTilemaps_021f7a04(u8 *);
void LoadEditorComparisonPreview(u8 *);
}
extern "C" void ActivateEditorPanel_02203c30(u8 *editor) {
  SetEditorListControlsVisibility(editor + 0x5ed08, 0);
  SetControlVisibility(editor + 0xf370, 1);
  SetControlVisibility(editor + 0xf7e8, 0);
  SetControlVisibility(editor + 0xfe28, 0);
  SetControlVisibility(editor + 0x10fe8, 0);
  SetControlVisibility(editor + 0x117f0, 0);
  LoadEditorPanelTilemaps_021f7a04(editor);
  LoadEditorComparisonPreview(editor);
  PositionEditorPanel_02204164(editor, target_020bfc00);
  {
    MemberCallbackRecord p = {target_0220b5e0[86].functionAddress,
                              target_0220b5e0[86].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  SetControlVisibility(editor + 0xec00, 1);
}
