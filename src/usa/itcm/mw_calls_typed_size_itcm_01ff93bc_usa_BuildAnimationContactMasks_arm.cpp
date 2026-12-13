/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildAnimationContactMasks itcm_01ff93bc_usa_BuildAnimationContactMasks
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define BuildFrameContactMask target_01ff9260
extern "C" void BuildFrameContactMask(MicrogameObject *, u8 *game, int art, int frame);

// Builds the contact mask of every frame of every art of an object, and a
// fifth mask per art (masks[art][MICROGAME_ART_FRAMES]) that ORs the four
// frames together.
extern "C" void BuildAnimationContactMasks(MicrogameObject *object, u8 *game) {
  for (int anim = 0; anim < MICROGAME_ARTS; ++anim) {
    for (int frame = 0; frame < MICROGAME_ART_FRAMES; ++frame)
      BuildFrameContactMask(object, game, anim, frame);
    for (int i = 0; i < MICROGAME_MASK_ROWS; ++i)
      object->masks[anim][MICROGAME_ART_FRAMES].rows[i] = object->masks[anim][0].rows[i];
    for (int i = 0; i < MICROGAME_MASK_ROWS; ++i)
      object->masks[anim][MICROGAME_ART_FRAMES].rows[i] |= object->masks[anim][1].rows[i];
    for (int i = 0; i < MICROGAME_MASK_ROWS; ++i)
      object->masks[anim][MICROGAME_ART_FRAMES].rows[i] |= object->masks[anim][2].rows[i];
    for (int i = 0; i < MICROGAME_MASK_ROWS; ++i)
      object->masks[anim][MICROGAME_ART_FRAMES].rows[i] |= object->masks[anim][3].rows[i];
  }
}
