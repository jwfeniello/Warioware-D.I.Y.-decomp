/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildAnimationContactMasks itcm_01ff93bc_usa_BuildAnimationContactMasks
/* NAMES END */
// Builds the contact mask of every frame of every art of an object, and a
// fifth mask per art that ORs the four frames together.
#include "wwdiy/microgame.h"

#define BuildFrameContactMask target_01ff9260
extern "C" void BuildFrameContactMask(MicrogameObject *, u8 *game, int art, int frame);

extern "C" void BuildAnimationContactMasks(MicrogameObject *object,
                                                             u8 *game) {
  for (int anim = 0; anim < 4; ++anim) {
    for (int frame = 0; frame < 4; ++frame)
      BuildFrameContactMask(object, game, anim, frame);
    for (int i = 0; i < 64; ++i)
      object->masks[anim][4].rows[i] = object->masks[anim][0].rows[i];
    for (int i = 0; i < 64; ++i)
      object->masks[anim][4].rows[i] |= object->masks[anim][1].rows[i];
    for (int i = 0; i < 64; ++i)
      object->masks[anim][4].rows[i] |= object->masks[anim][2].rows[i];
    for (int i = 0; i < 64; ++i)
      object->masks[anim][4].rows[i] |= object->masks[anim][3].rows[i];
  }
}
