/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferRecordScrolling ov005_021f2d08_usa_IsTransferRecordScrolling
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define Abs_020a7c48 target_020a7c48
#define GetTransferScrollDirection target_021f5d6c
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
int MarkTransferPromptRequestAndCheckIdle(u8 *), target_021f2d08(u8 *), Abs_020a7c48(int),
    GetTransferScrollDirection(u8 *), target_021f478c(u8 *, int, int),
    TryOpenTransferPrompt(u8 *, CB, CB);
void PositionTransferScrollRows(u8 *), UpdateTransferRecordDigits_021f5654(u8 *), target_021f2db0(u8 *, int);
}

extern "C" int IsTransferRecordScrolling(u8 *) {
  int result = 0;
  State *p = target_021a2b90;
  int active = 1;
  if (p->to == p->from && !p->frame)
    active = 0;
  if (active && !p->lock)
    result = 1;
  return result;
}
