/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneCallbacks_021e67f0 ov005_021e67f0_usa_ConfigureSceneCallbacks
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define SetTransferSelectionPreview target_02201e48
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void ConfigureTransferTransition(u8 *, MemberCallbackRecord, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord),
    SetTransferSelectionPreview(u8 *, int, int, int);
}
extern "C" void
ConfigureSceneCallbacks_021e67f0(u8 *scene,
                                           MemberCallbackRecord callback) {
  ConfigureTransferTransition(scene, callback, 0, scene[0x2620], 1);
  SetTransferPromptCallback(scene, 0, target_020bfc00);
  SetTransferSelectionPreview(scene, 0, 0, 0);
}
