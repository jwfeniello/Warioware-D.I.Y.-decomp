/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceLoopingScenePosition ov020_021e2f4c_usa_AdvanceLoopingScenePosition
#define UpdatePaletteCycleAnimation target_021e45ac
#define SetupSceneObjects target_021e32fc
#define ReadSceneScrollInput target_021e4870
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"

typedef unsigned char u8;
extern "C" {
struct DisplayState {
  int reserved[3];
  int active;
};
extern DisplayState target_020c94f4;
void SetupSceneObjects(void *), UpdatePaletteCycleAnimation(void *, int);
int ReadSceneScrollInput(void *);
}
extern "C" void
AdvanceLoopingScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  (*(int *)(self + 0x411e4)) += 0x1000;
  if ((*(int *)(self + 0x411e4)) > 0xf0000)
    (*(int *)(self + 0x411e4)) -= 0xf0000;
  obj->slot73((*(int *)(self + 0x411e4)));
  int offset = (*(int **)self)[-3];
  UpdatePaletteCycleAnimation(self, *(int *)(self + offset + 0x1c));
}
