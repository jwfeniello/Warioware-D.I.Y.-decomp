#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
void target_021fc004(u8 *, int, MemberCallbackRecord);
int target_021fc1d8(u8 *);
}

extern "C" int
ov005_021fc664_usa_ReplaceTransferPromptCallback(u8 *s,
                                                 MemberCallbackRecord cb) {
  int active = s[0x254e];
  MemberCallbackRecord action = cb;
  action.encodedThisAdjustment -= 112;
  target_021fc004(s, 1, action);
  if (!active)
    return 1;
  return target_021fc1d8(s);
}
