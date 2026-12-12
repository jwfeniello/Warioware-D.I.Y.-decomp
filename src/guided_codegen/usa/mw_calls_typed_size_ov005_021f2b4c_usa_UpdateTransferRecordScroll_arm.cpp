/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRecordScroll ov005_021f2b4c_usa_UpdateTransferRecordScroll
#define GetTransferScrollDirection target_021f5d6c
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferRecordScrolling target_021f2d08
#define Abs_020a7c48 target_020a7c48
#define TryOpenTransferPrompt target_022005a0
#define PositionTransferScrollRows target_021f6f20
#define UpdateTransferRecordDigits_021f5654 target_021f5654
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct State {
  u8 pad[0xf64];
  int mode, visible, from, to, reserved, offset, frame;
  u8 rest[0x1034 - 0xf80];
  int lock;
};
extern "C" {
extern State *target_021a2b90;
extern CB target_02204fa0[], target_02205b28;
int MarkTransferPromptRequestAndCheckIdle(u8 *), IsTransferRecordScrolling(u8 *), Abs_020a7c48(int),
    GetTransferScrollDirection(u8 *), target_021f478c(u8 *, int, int),
    TryOpenTransferPrompt(u8 *, CB, CB);
void PositionTransferScrollRows(u8 *), UpdateTransferRecordDigits_021f5654(u8 *), target_021f2db0(u8 *, int);
}

extern "C" void UpdateTransferRecordScroll(u8 *s) {
  long value;
  if (!MarkTransferPromptRequestAndCheckIdle(s))
    return;
  int active = IsTransferRecordScrolling(s);
  if (active) {
    value = (long)target_021a2b90;
    int duration = 5;
    if (Abs_020a7c48(((State *)value)->to - ((State *)value)->from) >= 2)
      duration *= 2;
    s[0x25dc] = 1;
    ++((State *)value)->frame;
    ((State *)value)->offset =
        ((State *)value)->frame *
        ((((State *)value)->to - ((State *)value)->from) * 40) / duration;
    ((State *)value)->visible = ((State *)value)->from;
    while (GetTransferScrollDirection(s) == 1 && ((State *)value)->offset < 0) {
      ((State *)value)->offset += 40;
      --((State *)value)->visible;
    }
    while (GetTransferScrollDirection(s) == 2 && ((State *)value)->offset >= 40) {
      ((State *)value)->offset -= 40;
      ++((State *)value)->visible;
    }
    if (((State *)value)->frame == duration) {
      ((State *)value)->from = ((State *)value)->to;
      ((State *)value)->offset = 0;
      ((State *)value)->frame = 0;
      s[0x264c] &= ~128;
    }
    PositionTransferScrollRows(s);
  }
  if (target_021a2b90->mode == 2)
    UpdateTransferRecordDigits_021f5654(s);
  value = (long)target_021f478c(s, 1, 0);
  if (!TryOpenTransferPrompt(s, target_02205b28, target_02204fa0[376]) && !active &&
      !value)
    target_021f2db0(s, 0);
}
