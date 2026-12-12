/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneTransitionMode ov002_021e8fe4_usa_SetSceneTransitionMode
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuActionButtons target_021e9c2c
#define RefreshMenuEntryAndChildren target_021ea6d4
#define SetMenuMessageTextExpanded target_02043ae4
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 target_021cc990[], gMessageBank[];
extern int target_021a2c7c;
void SetMenuPanelControlsVisibility(u8 *),
    SetMenuActionButtons(u8 *, int, int, MemberCallbackRecord),
    RefreshMenuEntryAndChildren(u8 *, u8 *), SetMenuMessageTextExpanded(u8 *, int);
int IsTutorialScriptDone(u8 *), GetMessageString(u8 *, int);
}

extern "C" void SetSceneTransitionMode(u8 *scene, int next) {
  SetMenuPanelControlsVisibility(scene);
  SetMenuActionButtons(scene, 1, 6, gNoCallback);
  RefreshMenuEntryAndChildren(scene, scene + 0x1062c);
  if (IsTutorialScriptDone(target_021cc990))
    SetMenuMessageTextExpanded(scene + 0x23e8, GetMessageString(gMessageBank, 0x50005));
  target_021a2c7c = next;
}
