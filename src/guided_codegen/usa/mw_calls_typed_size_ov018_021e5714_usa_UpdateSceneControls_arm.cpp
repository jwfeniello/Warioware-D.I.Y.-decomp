#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2b3c[];
extern u8 target_02207820[];
void target_0200620c(u8 *, int, int);
void target_0200ea20(u8 *, int);
void target_020183dc(u8 *);
void target_02037cf8(u8 *, u8 *, int, int);
void target_021eb160(u8 *);
void target_021ebda8(u8 *);
}
extern "C" void ov018_021e5714_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 1, 1, 2);
  target_02037cf8(editor, control, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02207820 + 0x150);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(int *)(editor + 0x2b740) = 2;
  *(int *)(editor + 0x1aab0) = 0;
  target_0200ea20(editor + 0x1ac04, 0);
  *(u8 *)(editor + 0x6520) = (*(u8 *)(editor + 0x6520) | 4);
  *(int *)(editor + 0x65e8) = 0;
  target_021eb160(editor);
  target_021ebda8(editor);
  if (*(short *)(editor + 0x26c2) == 3) {
    target_020183dc(editor + 0x2bf78);
    target_0200620c(target_020ca010, 127, 1);
    *(u8 *)(target_021a2b3c + 0x5) = (*(u8 *)(target_021a2b3c + 0x5) & ~32);
  }
  *(u8 *)(editor + 0x2b72a) = (*(int *)(editor + 0x2b740) != 1 ? 1 : 0);
}
