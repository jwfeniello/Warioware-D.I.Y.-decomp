/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021ed10c ov002_021ed10c_usa_UpdateSceneControls
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ef7c0[];
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021ed10c(u8 *editor) {
  *(int *)(editor + 0x22154) = 16;
  ShowControlWithParams(editor + 0x2208c, 2, 16, 8, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ef7c0 + 0x3a8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x22140) = callback;
  }
  *(u8 *)(editor + 0x2dc53) = (*(u8 *)(editor + 0x2dc53) | 4);
}
