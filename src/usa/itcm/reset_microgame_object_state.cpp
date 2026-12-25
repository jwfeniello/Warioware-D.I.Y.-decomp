#include "wwdiy/microgame.h"

/* A delay of a rule, a class of its own in the original: it is copied whole. */
struct RuleDelay {
  int value;
};
extern "C" const RuleDelay ResetMicrogameObjectState_data_020b7d08;

/* The two tables of delays in a MicrogameObject, [rule][condition]; what the
 * second one (reserved2984) is for is not known. */
struct ObjectDelays {
  u8 before[OFFSET_OF(MicrogameObject, randomDelay)];
  RuleDelay delays[6][6];
  RuleDelay delays2984[6][6];
};

/* Puts an object of a running microgame in its state before the rules are
 * read: parked off the screen, not moving, first art, no contacts, and every
 * contact mask and rule state empty. */
extern "C" void ResetMicrogameObjectState(MicrogameObject *object) {
  object->active = 0;
  object->tapped = 0;
  object->reserved2 = 0;
  object->switchOn = 0;
  object->previousSwitch = 0;
  object->animationFlag = 0;
  object->animationEnded = 0;
  object->x = OFF_SCREEN;
  object->y = OFF_SCREEN;
  object->offsetX = -0x200000;
  object->offsetY = -0x200000;
  object->motion = 0;
  object->speed = 2;
  object->velocityX = 0;
  object->velocityY = 0;
  object->parent = 0;
  object->targetX = 0;
  object->targetY = 0;
  object->movementArgs[0] = 0;
  object->movementArgs[1] = 0;
  object->movementArgs[2] = 0;
  object->movementArgs[3] = 0;
  object->movementArgs[4] = 0;
  object->movementArgs[5] = 0;
  object->angle = 0;
  object->index = 0;
  object->art = 0;
  object->playback = 1;
  object->rate = 2;
  object->frame = 0;
  object->elapsed = 0;
  for (int art = 0; art < 4; ++art) {
    object->contactRight[art] = 0;
    object->contactLeft[art] = 0;
    object->contactTop[art] = 0;
    object->contactBottom[art] = 0;
    for (int frame = 0; frame < 5; ++frame)
      for (int row = 0; row < 64; ++row)
        object->masks[art][frame].rows[row] = 0;
  }
  RuleDelay initial = ResetMicrogameObjectState_data_020b7d08;
  object->hitFlags = 0;
  for (int rule = 0; rule < 6; ++rule) {
    for (int i = 0; i < 6; ++i) {
      ((ObjectDelays *)object)->delays[rule][i] = initial;
      object->touching[rule][i] = 0;
      object->touchStarted[rule][i] = 0;
    }
    for (int i = 0; i < 6; ++i)
      ((ObjectDelays *)object)->delays2984[rule][i] = initial;
  }
}
