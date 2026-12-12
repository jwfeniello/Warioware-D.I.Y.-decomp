/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollBarDrag ov009_021dfe80_usa_UpdateScrollBarDrag
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffectAlt target_02005bb0
#define SetEntryAnimation target_02011960
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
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
extern "C" {
void SetEntryAnimation(u8 *, int, int), PlaySoundEffectAlt(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
extern u8 target_021a5855[], target_021a58d5[], gSaveManagerHigh[];
}

extern "C" void UpdateScrollBarDrag(u8 *s) {
  int touch = GetTouchPosition(gTouchInput)[1];
  int y = (*(int *)(s + 0x11280)) + (touch - (*(int *)(s + 0x1127c)));
  int lo = (*(int *)(s + 0x11288));
  int hi = lo + (*(int *)(s + 0x11284));
  if (y < lo)
    y = lo;
  if (y > hi)
    y = hi;
  int last = (*(int *)(s + 0x11268));
  int ratio = (y - lo) * 4096 / (*(int *)(s + 0x11284));
  int current = ratio * (((*(int *)(s + 0x11258)) - 7) * 19) / 4096;
  (*(int *)(s + 0x11264)) = current;
  (*(int *)(s + 0x11268)) = current;
  if (!s[0x112b4]) {
    if (last == (*(int *)(s + 0x11268))) {
      PlaySoundEffectAlt(s + 0x120, 1);
      s[0x112b4] = 1;
    }
  } else if (last != (*(int *)(s + 0x11268))) {
    PlaySoundEffect(s + 0x120, 46);
    s[0x112b4] = 0;
  }
}
