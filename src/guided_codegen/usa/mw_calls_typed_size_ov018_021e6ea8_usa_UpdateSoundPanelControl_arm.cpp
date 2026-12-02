#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flag {
  unsigned char active : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_020c0544[], target_020c0588[];
u8 *target_020b6384(u8 *, u8 *, u8 *, int);
void target_021e68f0(u8 *, int);
int target_02047940(u8 *);
}
extern "C" void ov018_021e6ea8_usa_UpdateSoundPanelControl(u8 *scene,
                                                           u8 *control) {
  if (control)
    control = target_020b6384(control, target_020c0544, target_020c0588, -1);
  if ((((Flag *)(control + 0x2c))->active) && *(int *)(control + 0x24) <= 0)
    target_021e68f0(scene, 0);
  if (((Flag *)(control + 0x2c))->active)
    return;
  if (!target_02047940(control + 0x24))
    return;
  control[0x20] &= ~128;
  *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
}
