/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReplaceTransferPromptCallback ov005_021fc664_usa_ReplaceTransferPromptCallback
#define SetTransferPromptCallback target_021fc004
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
void SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
int MarkTransferPromptRequestAndCheckIdle(u8 *);
}

extern "C" int
ReplaceTransferPromptCallback(u8 *s,
                                                 MemberCallbackRecord cb) {
  int active = s[0x254e];
  MemberCallbackRecord action = cb;
  action.encodedThisAdjustment -= 112;
  SetTransferPromptCallback(s, 1, action);
  if (!active)
    return 1;
  return MarkTransferPromptRequestAndCheckIdle(s);
}
