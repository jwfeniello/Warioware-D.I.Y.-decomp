/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrangeSoundPreviewBank ov027_021e037c_usa_ArrangeSoundPreviewBank
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021e2968[];
extern MemberCallbackRecord gNoCallback;
void SetControlVisibility(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    SetEntryAnimation(u8 *, int, int);
}

extern "C" void ArrangeSoundPreviewBank(u8 *s) {
  int bank = *(int *)(s + 0xd1d4);
  if (!bank)
    *(short *)(s + 0xa2be) = 142;
  else
    *(short *)(s + 0xa2be) = 187 - 9 * bank;
  SetControlVisibility(s + 0xa2a8, 1);
  int current = *(int *)(s + 0xd1d4);
  for (int i = 0; i < 5; i++) {
    u8 *widget = s + 0x8d18 + (current + 10) * 0x170;
    u8 *layout = target_021e2968 + i * 64;
    MoveWidgetToAbsolutePositionAlt(widget,
                    *(short *)(((u8 *)target_021e2968 + i * 64) + 0x282),
                    *(short *)(layout + 0x284), 0, 4);
    if (++current >= 5)
      current = 0;
  }
  *(MemberCallbackRecord *)(s + 0x9c2c) = gNoCallback;
  s[0x98b8] &= ~128;
  s[0x9a28] &= ~128;
  SetEntryAnimation(s + 0x92d8, 0, *(int *)(s + 0xd1d4) * 8);
  SetEntryAnimation(s + 0x9448, 0, *(int *)(s + 0xd1d4) * 8);
  SetEntryAnimation(s + 0x95b8, 0, *(int *)(s + 0xd1d4) * 8);
  SetEntryAnimation(s + 0x9728, 0, *(int *)(s + 0xd1d4) * 8);
}
