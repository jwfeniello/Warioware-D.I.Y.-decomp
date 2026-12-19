/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov015_021e2ecc ov015_021e2ecc_usa_InitializeSceneEventTables
#define gJobEditorCallbacks target_021e3040
/* NAMES END */
#include "generated/member_callback.h"
extern "C" {
extern MemberCallbackRecord gJobEditorCallbacks[];
extern MemberCallbackRecord target_021e3204[];
extern MemberCallbackRecord target_021e3584[];
extern MemberCallbackRecord target_021e3684[];
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the job editor's buttons in their layout records. They are members of the
 * scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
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
  cb0 = gJobEditorCallbacks[36];
  cb0.encodedThisAdjustment -= 112;
  target_021e3584[3] = cb0;
  cb1 = gJobEditorCallbacks[13];
  cb1.encodedThisAdjustment -= 112;
  target_021e3584[11] = cb1;
  cb2 = gJobEditorCallbacks[22];
  cb2.encodedThisAdjustment -= 112;
  target_021e3584[19] = cb2;
  cb3 = gJobEditorCallbacks[32];
  cb3.encodedThisAdjustment -= 112;
  target_021e3584[27] = cb3;
  cb4 = gJobEditorCallbacks[0];
  cb4.encodedThisAdjustment -= 112;
  target_021e3684[11] = cb4;
  cb5 = gJobEditorCallbacks[34];
  cb5.encodedThisAdjustment -= 112;
  target_021e3684[19] = cb5;
  cb6 = gJobEditorCallbacks[1];
  cb6.encodedThisAdjustment -= 112;
  target_021e3684[27] = cb6;
  cb7 = gJobEditorCallbacks[25];
  cb7.encodedThisAdjustment -= 112;
  target_021e3204[3] = cb7;
  cb8 = gJobEditorCallbacks[35];
  cb8.encodedThisAdjustment -= 112;
  target_021e3684[35] = cb8;
  cb9 = gJobEditorCallbacks[24];
  cb9.encodedThisAdjustment -= 112;
  target_021e3684[43] = cb9;
  cb10 = gJobEditorCallbacks[26];
  cb10.encodedThisAdjustment -= 112;
  target_021e3204[11] = cb10;
}