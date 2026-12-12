/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e3720 ov012_021e3720_usa_UpdateSceneControls
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ecd00[];
void MoveWidgetToAbsolutePositionAlt(u8 *, short, int, unsigned short, u8);
void RestartControlAnimation(u8 *, int);
}
extern "C" void UpdateSceneControls_021e3720(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  RestartControlAnimation(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x1e8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  MoveWidgetToAbsolutePositionAlt(editor + 0x997c, 0, 0, 8, 4);
}
