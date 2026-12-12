/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneConfirmation_021e0430 ov013_021e0430_usa_ShowSceneConfirmation
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ResetSceneControls_021e0828 target_021e0828
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
void ResetSceneControls_021e0828(u8 *, u8 *);
}

struct ConfirmationWidget {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void setState(int);
};

extern "C" void ShowSceneConfirmation_021e0430(u8 *s, u8 *w) {
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  if (s[0x18628]) {
    ResetSceneControls_021e0828(s, s + 0x54b8);
    if (*(int *)(s + 0x18624))
      ((ConfirmationWidget *)(s + 0x54b8))->setState(0x8000);
  }
  int msg = GetMessageString(target_021a2760, 0xc0005);
  SizePromptToText(s, s + 0x2500, msg, 512, 1, 11, 12, 20);
  MemberCallbackRecord cb = SceneThunk_CallMember38Virtual08_021e3440[40];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
