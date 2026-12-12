/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PageTransferScrollAtTouch ov005_021f76a4_usa_PageTransferScrollAtTouch
#define SelectTransferScrollTarget target_021f37a0
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PositionTransferScrollRows target_021f6f20
#define ClampInt_021f384c target_021f384c
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define IsTransferRecordScrolling target_021f2d08
/* NAMES END */
typedef unsigned char u8;
struct Scroll {
  int mode, visible, from, to, item, offset, frame, repeat;
  u8 pad[0x34 - 32];
  int count, total;
  u8 rest[0xa0 - 0x3c];
  int size, segments, origins[9], range, x, y, origin;
  u8 idle;
};
struct State {
  u8 pad[0xf64];
  Scroll list;
};
extern "C" {
extern State *target_021a2b90;
extern signed char target_02203af0[];
void PositionTransferScrollRows(u8 *);
}
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void ClampInt_021f384c(int *, int, int), PlaySoundEffect(void *, int),
    PlaySoundEffectAlt(void *, int);
}
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[];
extern signed char target_02203af8[];
int IsTransferRecordScrolling(u8 *), SelectTransferScrollTarget(u8 *, void *, int);
}

extern "C" void PageTransferScrollAtTouch(u8 *s, u8 *w) {
  State *state = target_021a2b90;
  Scroll *p = &state->list;
  int y = GetTouchPosition(gTouchInput)[1];
  int top = *(short *)(s + 0x13b82), bottom = *(short *)(s + 0x13cf2);
  {
    CB cb = target_02204fa0[159];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x74) = cb;
  }
  {
    CB cb = target_02204fa0[41];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x7c) = cb;
  }
  {
    CB cb = target_02204fa0[157];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x5c) = cb;
  }
  int step = target_02203af8[state->list.mode];
  if (y < top)
    SelectTransferScrollTarget(s, 0, p->visible - step);
  else if (y > bottom)
    SelectTransferScrollTarget(s, 0, p->visible + step);
  p->repeat = 16;
}
