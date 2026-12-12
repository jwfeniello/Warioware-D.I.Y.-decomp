/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021e25f0 ov016_021e25f0_usa_UpdateControlCallbacks
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define HideTransferPromptControls target_020387d4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021e53f0[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
void HideTransferPromptControls(u8 *);
}
extern "C" void UpdateControlCallbacks_021e25f0(u8 *editor,
                                                          u8 *control) {
  HideTransferPromptControls(editor);
  *(MemberCallbackRecord *)(control + 0x5c) = gNoCallback;
  *(MemberCallbackRecord *)(control + 0xb4) = gNoCallback;
  ShowControlWithParams(editor + 0xc2d4, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e53f0 + 0x1e0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc388) = callback;
  }
  ResetMenuSoundState(target_020ca010, 16);
}
