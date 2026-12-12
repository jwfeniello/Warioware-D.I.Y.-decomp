/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTextPreviewEditor ov016_021e3dec_usa_OpenTextPreviewEditor
#define SetControlVisibility target_0200ea20
#define UpdateStorageNotificationState target_021e419c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define DrawPromptText target_02038bbc
#define CloseControlIfOpen target_0200e4a4
#define ClearTopScreenTilemap target_02038c68
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define DrawTwoLineTextPreview target_020416b0
#define ConfigureSceneControlText target_0204128c
#define SetEntryPointFromTableB target_020423f4
#define StartWidgetFadeOutAnimation target_02042694
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
struct Flags {
  unsigned char active : 1;
};
extern "C" {
extern u8 target_021e6108[], target_020c94f4[], UpdateStorageNotificationState[],
    target_021a0ad0[];
extern MemberCallbackRecord target_021e53f0[];
void LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    SetSceneControlsVisibility_021e2e78(u8 *), DrawPromptText(u8 *, u8 *, int),
    CloseControlIfOpen(u8 *), ClearTopScreenTilemap(u8 *), SetControlVisibility(u8 *, int),
    ResetTextEditorState(u8 *), OpenTextInputEditor(u8 *, u8 *),
    DrawTwoLineTextPreview(u8 *, u8 *, int), ConfigureSceneControlText(u8 *, u8 *),
    SetEntryPointFromTableB(u8 *), StartWidgetFadeOutAnimation(u8 *);
}

extern "C" void OpenTextPreviewEditor(u8 *s) {
  u8 *volatile *asset = (u8 *volatile *)(UpdateStorageNotificationState + 0x7c);
  LoadTwoResources(target_021e6108);
  *(volatile unsigned *)(target_020c94f4 + 312) =
      (*(volatile unsigned *)(target_020c94f4 + 312) & ~8) | 1;
  *(volatile unsigned *)(target_020c94f4 + 16) =
      (*(volatile unsigned *)(target_020c94f4 + 16) & ~8) | 4;
  LoadScreenTilemap(target_021a0ad0, *asset, 0, 0);
  SetSceneControlsVisibility_021e2e78(s);
  DrawPromptText(s, s + 0x24e8, GetMessageString(target_021a2760, 0x90004));
  CloseControlIfOpen(s + 0xc84);
  ((Flags *)(s + 0xcb0))->active = 1;
  ClearTopScreenTilemap(s);
  MemberCallbackRecord cb0 = target_021e53f0[42];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97572) = cb0;
  MemberCallbackRecord cb1 = target_021e53f0[57];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97580) = cb1;
  MemberCallbackRecord cb2 = target_021e53f0[56];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97588) = cb2;
  SetControlVisibility(s + 0xc6f4, 1);
  ResetTextEditorState(s + 0xc6f4);
  u8 *data = *(u8 **)(s + 0xc6bc);
  if (data) {
    data[0xa3] = 0;
    OpenTextInputEditor(s + 0xc6f4, data + 0x5b);
  }
  SetControlVisibility(s + 0x94d8, 1);
  data = *(u8 **)(s + 0xc6bc);
  data[0xa3] = 0;
  DrawTwoLineTextPreview(s + 0x94d8, data + 0x5b, 1);
  ConfigureSceneControlText(s + 0x94d8, *(u8 **)(s + 0xc6bc));
  SetEntryPointFromTableB(s + 0x94d8);
  StartWidgetFadeOutAnimation(s + 0x94d8);
}
