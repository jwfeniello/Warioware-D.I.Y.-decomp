#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e3440[];
void target_021e0828(u8 *, u8 *);
}

struct ConfirmationWidget {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void setState(int);
};

extern "C" void ov013_021e0430_usa_ShowSceneConfirmation(u8 *s, u8 *w) {
  target_02037bd4(s, w, 0, 1, 0);
  if (s[0x18628]) {
    target_021e0828(s, s + 0x54b8);
    if (*(int *)(s + 0x18624))
      ((ConfirmationWidget *)(s + 0x54b8))->setState(0x8000);
  }
  int msg = target_0200c3cc(target_021a2760, 0xc0005);
  target_020388fc(s, s + 0x2500, msg, 512, 1, 11, 12, 20);
  MemberCallbackRecord cb = target_021e3440[40];
  cb.encodedThisAdjustment -= 112;
  target_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
