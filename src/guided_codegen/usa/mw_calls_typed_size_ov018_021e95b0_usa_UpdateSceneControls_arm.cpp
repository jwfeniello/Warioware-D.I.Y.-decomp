#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02207820[];
void target_02005ba4(u8 *, int);
void target_02037cf8(u8 *, u8 *, int, int);
void target_021dee6c(u8 *, u8 *);
void target_021def24(u8 *);
void target_021e977c(u8 *);
void target_021e97b8(u8 *);
void target_021e97f8(u8 *);
void target_021ea7ec(u8 *);
void target_021eac94(u8 *);
void target_021eae58(u8 *, int);
void target_021eaeac(u8 *, int);
}
extern "C" void ov018_021e95b0_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02207820 + 0x60);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0xa4) = callback;
  }
  if (*(u8 *)(editor + 0x2b761) != 0) {
    target_02037cf8(editor, control, 1, 0);
    target_021e97b8(editor);
    target_021e977c(editor);
  } else {
    target_02037cf8(editor, control, 2, 0);
    target_021e97f8(editor);
  }
  target_021dee6c(editor + 0x234b4, editor + 0x359c);
  target_021def24(editor + 0x234b4);
  target_021ea7ec(editor);
  target_021eac94(editor);
  target_021eae58(editor, 0);
  target_021eaeac(editor, 0);
  target_02005ba4(editor + 0x2347c, (*(u8 *)(editor + 0x2b761) != 0 ? 15 : 16));
}
