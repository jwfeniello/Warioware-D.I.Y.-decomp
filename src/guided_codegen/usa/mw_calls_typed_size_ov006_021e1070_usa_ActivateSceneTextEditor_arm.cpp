/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSceneTextEditor ov006_021e1070_usa_ActivateSceneTextEditor
#define SetControlVisibility target_0200ea20
#define SetTextEditorModeClamped target_0203b2b8
#define ResetTextEditorState target_0203b330
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
void SetControlVisibility(u8 *, int), SetTextEditorModeClamped(u8 *, int),
    ResetTextEditorState(u8 *);
}

extern "C" void ActivateSceneTextEditor(u8 *s) {
  SetTextEditorModeClamped(s + 0x5514, 0);
  MemberCallbackRecord cb0 = target_021e17a0[20];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68420) = cb0;
  MemberCallbackRecord cb1 = target_021e17a0[10];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68428) = cb1;
  MemberCallbackRecord cb2 = target_021e17a0[5];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 68436) = cb2;
  SetControlVisibility(s + 0x5514, 1);
  ResetTextEditorState(s + 0x5514);
}
