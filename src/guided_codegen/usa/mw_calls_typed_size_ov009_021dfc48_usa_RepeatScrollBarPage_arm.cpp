/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatScrollBarPage ov009_021dfc48_usa_RepeatScrollBarPage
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

extern "C" void RepeatScrollBarPage(u8 *s) {
  if (--(*(int *)(s + 0x11274)) >= 0)
    return;
  int touchY = GetTouchPosition(gTouchInput)[1];
  short top = *(short *)(s + 0xe05e);
  short bottom = *(short *)(s + 0xe1ce);
  if (touchY < top) {
    (*(int *)(s + 0x11268)) -= 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    if ((*(int *)(s + 0x11268)) < 0)
      (*(int *)(s + 0x11268)) = 0;
    else
      PlaySoundEffect(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
    PlaySoundEffect(s + 0x120, 5);
  } else if (touchY > bottom) {
    (*(int *)(s + 0x11268)) += 133;
    (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
    int max = ((*(int *)(s + 0x11258)) - 7) * 19;
    if ((*(int *)(s + 0x11268)) > max)
      (*(int *)(s + 0x11268)) = max;
    else
      PlaySoundEffect(s + 0x120, 5);
    (*(int *)(s + 0x11270)) = 8;
    PlaySoundEffect(s + 0x120, 5);
  }
  (*(int *)(s + 0x11274)) = 8;
}
