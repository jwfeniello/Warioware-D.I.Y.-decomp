/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PageScrollBarAtTouch ov009_021dfaf4_usa_PageScrollBarAtTouch
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void PlaySoundEffect(u8 *, int);
}
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(u8 *);
}

extern "C" void PageScrollBarAtTouch(u8 *s, u8 *button) {
  int touchY = GetTouchPosition(gTouchInput)[1];
  short top = *(short *)(s + 0xe05e);
  short bottom = *(short *)(s + 0xe1ce);
  MemberCallbackRecord cb0, cb1, cb2;
  cb0 = target_021e1b80[23];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 116) = cb0;
  cb1 = target_021e1b80[22];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 124) = cb1;
  cb2 = target_021e1b80[2];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 92) = cb2;
  if (touchY < top) {
    (*(int *)(s + 0x11268)) -= 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    if ((*(int *)(s + 0x11268)) < 0)
      (*(int *)(s + 0x11268)) = 0;
    else
      PlaySoundEffect(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
  } else if (touchY > bottom) {
    (*(int *)(s + 0x11268)) += 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    int max = ((*(int *)(s + 0x11258)) - 7) * 19;
    if ((*(int *)(s + 0x11268)) > max)
      (*(int *)(s + 0x11268)) = max;
    else
      PlaySoundEffect(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
  }
  (*(int *)(s + 0x11274)) = 8;
  PlaySoundEffect(s + 0x120, 5);
}
