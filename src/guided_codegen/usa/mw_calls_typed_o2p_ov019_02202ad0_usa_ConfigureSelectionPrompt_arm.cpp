/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_02202ad0 ov019_02202ad0_usa_ConfigureSelectionPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
#define PositionEditorList target_02203818
#define SeekControlAnimationToEnd target_0200e360
#define SetEditorPanelInputDisabled target_021e31d0
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void PositionEditorList(u8 *), SeekControlAnimationToEnd(u8 *), SetEditorPanelInputDisabled(u8 *, int);
}
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220b5e0[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" void ConfigureSelectionPrompt_02202ad0(u8 *editor) {
  PositionEditorList(editor);
  editor[0x2f44] &= ~1;
  editor[0x4084] &= ~1;
  editor[0x41f4] &= ~1;
  editor[0x4364] &= ~1;
  editor[0x44d4] &= ~1;
  SeekControlAnimationToEnd(editor + 0x4058);
  editor[0x58] &= ~0x80;
  SetEditorPanelInputDisabled(editor, 1);
  SizePromptToText(editor, editor + 0x29c4,
                  GetMessageString(gMessageBank, 0x140055), 640, 0, 11, 12,
                  20);
  ConfigurePromptActions_02038290(editor, 0, panelCallback(63), panelCallback(62),
                  target_020bfc00, panelCallback(139), panelCallback(60));
}
