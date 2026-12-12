/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceScenePosition ov020_021e2fb0_usa_AdvanceScenePosition
#define SetupSceneObjects target_021e32fc
#define ReadSceneScrollInput target_021e4870
#define UpdatePaletteCycleAnimation target_021e45ac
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
extern "C" void AdvanceScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  (*(int *)(self + 0x411e8)) = (*(int *)(self + 0x411e4));
  (*(int *)(self + 0x411e4)) += 0x1000;
  int pos = (*(int *)(self + 0x411e4));
  if (obj->slot75(pos) || (!target_020c94f4.active && ReadSceneScrollInput(self)))
    SetupSceneObjects(self);
}
