#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02034460(u8 *, int), target_021f908c(u8 *), target_020168f8(u8 *),
    target_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}
extern "C" {
void target_021f33e4(u8 *, int, int, int), target_021f1b0c(u8 *, int, int, int),
    target_0220421c(u8 *, MemberCallbackRecord);
}

extern "C" void ov019_02204984_usa_TransitionEditorMode(u8 *s) {
  int mode = (*(int *)(s + 177968));
  if (!(mode != 64 && mode != 66 && mode != 67))
    target_021f33e4(s, 18, 21, 0);
  else
    target_021f1b0c(s, 18, 21, 0);
  MemberCallbackRecord p = target_0220b5e0[29];
  p.encodedThisAdjustment -= 112;
  target_0220421c(s, p);
}
