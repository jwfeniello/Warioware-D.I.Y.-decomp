/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreGraphicsSelectionPanel ov017_021fb87c_usa_RestoreGraphicsSelectionPanel
#define CloseControlIfOpen target_0200e4a4
#define SetTextEditorModeClamped target_0203b2b8
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define ShowGraphicsFrameEditorPanel_021fd698 target_021fd698
#define GetObjectNameString target_02031018
#define SetAnimationActive target_0200ee2c
#define SetScrollValueBottom_021fb984 target_021fb984
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" {
void SetTextEditorModeClamped(u8 *, int), ResetTextEditorState(u8 *),
    OpenTextInputEditor(u8 *, int), CloseControlIfOpen(u8 *),
    ShowGraphicsFrameEditorPanel_021fd698(u8 *, int);
int GetObjectNameString(int, int, int);
}
extern "C" void RestoreGraphicsSelectionPanel(u8 *self) {
  self[0x58] &= ~128;
  SetTextEditorModeClamped(self + 0xfbd8, 0);
  ResetTextEditorState(self + 0xfbd8);
  SetScrollValueBottom_021fb984(self + 0xfbd8, 2);
  CloseControlIfOpen(self + 0x1a808);
  CloseControlIfOpen(self + 0x1a978);
  SetAnimationActive(self + 0x1a808, 1);
  SetAnimationActive(self + 0x1a978, 1);
  OpenTextInputEditor(self + 0xfbd8,
                  GetObjectNameString(target_021cad24.cursor, target_021a2ba4,
                                  *(int *)(self + 0xfbd0)));
  {
    MemberCallbackRecord p = {target_02205524[94].functionAddress,
                              target_02205524[94].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b208) = p;
  }
  {
    MemberCallbackRecord p = {target_02205524[44].functionAddress,
                              target_02205524[44].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b210) = p;
  }
  ShowGraphicsFrameEditorPanel_021fd698(self, 0);
}
