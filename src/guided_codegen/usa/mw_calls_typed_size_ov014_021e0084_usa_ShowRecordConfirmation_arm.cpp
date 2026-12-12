/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRecordConfirmation ov014_021e0084_usa_ShowRecordConfirmation
#define CompareRecordDataMedium target_020321e8
#define ConfigurePromptActions_02038290 target_02038290
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e2c00[];
extern int target_021a2c24, target_021c5d24;
extern u8 target_021cad24[];
int CompareRecordDataMedium(u8 *, int);
}

extern "C" void ShowRecordConfirmation(u8 *scene) {
  int enabled = 1;
  if (target_021a2c24 != 1 &&
      !CompareRecordDataMedium(*(u8 **)(target_021cad24 + 0xb2c), target_021c5d24))
    enabled = 0;
  int msg = GetMessageString(gMessageBank,
                            target_021a2c24 == 1 ? 0x1a0005 : 0x1a0003);
  SizePromptToText(scene, scene + 0x2604, msg, 640, 1, 11, 12, 20);
  if (enabled) {
    MemberCallbackRecord cb = target_021e2c00[42];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(scene, 0, cb, target_020bfc00, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  } else {
    MemberCallbackRecord cb = target_021e2c00[41];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(scene, 0, cb, target_020bfc00, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
