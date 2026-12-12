/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissScenePanel ov006_021e0c5c_usa_DismissScenePanel
#define gSaveManager target_021a2d24
#define HideTransferPromptControls target_020387d4
#define UpdateSaveDayAndMacCheck target_0202b1b0
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], gSaveManager[], target_020ca010[];
extern MemberCallbackRecord target_021e17a0;
void HideTransferPromptControls(u8 *), UpdateSaveDayAndMacCheck(u8 *),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

extern "C" void DismissScenePanel(u8 *s) {
  HideTransferPromptControls(s);
  target_0219f010[0xd3] = 0;
  UpdateSaveDayAndMacCheck(gSaveManager);
  ShowControlWithParams(s + 0x5438, 2, 16, 1, 1);
  MemberCallbackRecord cb = target_021e17a0;
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x54ec) = cb;
  ResetMenuSoundState(target_020ca010, 16);
}
