/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferSpriteAnimation ov005_021ed248_usa_FinishTransferSpriteAnimation
#define SetTransferPromptCallback target_021fc004
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define GetArrayElement16 target_02088374
#define UpdateTransferEntrySprites target_022026c4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Frame {
  unsigned short index, data, duration, reserved;
};
struct Sequence {
  unsigned short count, pad;
  int reserved[2];
  Frame *frames;
};
struct Sprite {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback;
extern int target_021a2b80, target_021a2bd0;
int MarkTransferPromptRequestAndCheckIdle(u8 *);
Sequence *GetArrayElement16(void *, int);
void SetTransferPromptCallback(u8 *, int, MemberCallbackRecord),
    UpdateTransferEntrySprites(u8 *, Sprite *);
}

extern "C" void FinishTransferSpriteAnimation(u8 *s) {
  if (!MarkTransferPromptRequestAndCheckIdle(s))
    return;
  u8 *selected = ((Sprite *)(s + 0x6e74))[14].data;
  Sequence *seq = GetArrayElement16(*(void **)(selected + 0xe4),
                                  *(unsigned short *)(selected + 0x140));
  unsigned total = 0;
  unsigned i = 0;
  unsigned n = seq->count;
  for (; i < n; i++)
    total += seq->frames[i].duration;
  if (*(unsigned *)(s + 0x2534) < total)
    return;
  SetTransferPromptCallback(s, 0, gNoCallback);
  s[0x264c] &= ~128;
  UpdateTransferEntrySprites(s, ((Sprite *)(s + 0x6e74)) +
                         ((target_021a2b80 + 14) + target_021a2bd0 * 3));
  MemberCallbackRecord action = target_02204fa0[271];
  action.encodedThisAdjustment -= 112;
  SetTransferPromptCallback(s, 1, action);
}
