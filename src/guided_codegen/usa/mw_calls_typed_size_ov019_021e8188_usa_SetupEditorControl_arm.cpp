/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupEditorControl_021e8188 ov019_021e8188_usa_SetupEditorControl
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowControlWithParams target_02012198
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), PlaySoundEffectAlt(u8 *, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
extern u8 gMessageBank[], target_021cad24[];
}
extern "C" void SetupEditorControl_021e8188(u8 *editor, int mode) {
  ActivateButtonAndPlaySound(editor, mode, 0, 1, 0);
  int resource = GetMessageString(gMessageBank,
                                 *(int *)(target_021cad24 + 0xb54) + 1310773);
  SizePromptToText(editor, editor + 0x299c, resource, 640, 1, 11, 12, 20);
  MemberCallbackRecord p = target_0220b5e0[224];
  p.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, p, target_020bfc00);
}
