/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov015_021e2ecc ov015_021e2ecc_usa_InitializeSceneEventTables
#define RefreshScenePaletteWidgets target_021e3684
#define FocusSelectedMenuSlot target_021e3584
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_021e3040[];
extern MemberCallbackRecord target_021e3204[];
extern MemberCallbackRecord FocusSelectedMenuSlot[];
extern MemberCallbackRecord RefreshScenePaletteWidgets[];
}

extern "C" void __sinit_ov015_021e2ecc() {
  MemberCallbackRecord cb0;
  MemberCallbackRecord cb1;
  MemberCallbackRecord cb2;
  MemberCallbackRecord cb3;
  MemberCallbackRecord cb4;
  MemberCallbackRecord cb5;
  MemberCallbackRecord cb6;
  MemberCallbackRecord cb7;
  MemberCallbackRecord cb8;
  MemberCallbackRecord cb9;
  MemberCallbackRecord cb10;
  cb0 = target_021e3040[36];
  cb0.encodedThisAdjustment -= 112;
  FocusSelectedMenuSlot[3] = cb0;
  cb1 = target_021e3040[13];
  cb1.encodedThisAdjustment -= 112;
  FocusSelectedMenuSlot[11] = cb1;
  cb2 = target_021e3040[22];
  cb2.encodedThisAdjustment -= 112;
  FocusSelectedMenuSlot[19] = cb2;
  cb3 = target_021e3040[32];
  cb3.encodedThisAdjustment -= 112;
  FocusSelectedMenuSlot[27] = cb3;
  cb4 = target_021e3040[0];
  cb4.encodedThisAdjustment -= 112;
  RefreshScenePaletteWidgets[11] = cb4;
  cb5 = target_021e3040[34];
  cb5.encodedThisAdjustment -= 112;
  RefreshScenePaletteWidgets[19] = cb5;
  cb6 = target_021e3040[1];
  cb6.encodedThisAdjustment -= 112;
  RefreshScenePaletteWidgets[27] = cb6;
  cb7 = target_021e3040[25];
  cb7.encodedThisAdjustment -= 112;
  target_021e3204[3] = cb7;
  cb8 = target_021e3040[35];
  cb8.encodedThisAdjustment -= 112;
  RefreshScenePaletteWidgets[35] = cb8;
  cb9 = target_021e3040[24];
  cb9.encodedThisAdjustment -= 112;
  RefreshScenePaletteWidgets[43] = cb9;
  cb10 = target_021e3040[26];
  cb10.encodedThisAdjustment -= 112;
  target_021e3204[11] = cb10;
}