/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissSoundPanelControls ov018_021e6db8_usa_DismissSoundPanelControls
#define DynamicCast target_020b6384
#define IsAnimationFinished target_02047940
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ToggleSoundSubPanel target_021e68f0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flag {
  unsigned char active : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_020c0544[], target_020c0588[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int);
void ToggleSoundSubPanel(u8 *, int);
int IsAnimationFinished(u8 *);
}
extern "C" {
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int);
}

extern "C" void DismissSoundPanelControls(u8 *scene,
                                                             u8 *control) {
  if (control)
    control = DynamicCast(control, target_020c0544, target_020c0588, -1);
  if ((((Flag *)(control + 0x2c))->active) && *(int *)(control + 0x24) <= 0) {
    SetSpriteAnimationIndex(scene + 0x5084, 264);
    SetControlVisibility(scene + 0x4cdc, 0);
    *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
    scene[0x35bc] &= ~128;
    scene[0x372c] &= ~128;
    scene[0x389c] &= ~128;
  }
  if (((Flag *)(control + 0x2c))->active)
    return;
  if (!IsAnimationFinished(control + 0x24))
    return;
  control[0x20] &= ~128;
  *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
}
