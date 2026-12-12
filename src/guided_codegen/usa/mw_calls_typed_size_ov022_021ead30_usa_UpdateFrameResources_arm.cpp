/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameResources_021ead30 ov022_021ead30_usa_UpdateFrameResources
#define SetTransferMenuCallbacks_021eba48 target_021eba48
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
#include "src/guided_codegen/usa/ov022_animation_step.h"

extern "C" {
extern AnimationStep SetTransferMenuCallbacks_021eba48[];
}
extern "C" void UpdateFrameResources_021ead30(u8 *scene, int time) {
  int frame = time >> 12;
  int layer, image;
  for (int i = 0; i < 21; ++i) {
    if (frame <= SetTransferMenuCallbacks_021eba48[i].end) {
      layer = SetTransferMenuCallbacks_021eba48[i].layer;
      image = SetTransferMenuCallbacks_021eba48[i].frame;
      break;
    }
  }
  SetPrimarySceneFrame(scene, layer);
  SetSecondarySceneFrame(scene, image, 1, 0);
}
