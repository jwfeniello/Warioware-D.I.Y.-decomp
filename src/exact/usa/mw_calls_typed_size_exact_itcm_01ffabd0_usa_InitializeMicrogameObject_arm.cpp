/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeMicrogameObject itcm_01ffabd0_usa_InitializeMicrogameObject
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define FIELD(p, n) (*(int *)((p) + (n)))

// `s` is the MicrogameRuntime (wwdiy/microgame.h), addressed in bytes.
#define OBJECT_SIZE sizeof(MicrogameObject)
#define CONDITIONS_PER_OBJECT sizeof(((MicrogameRuntime *)0)->conditions[0])
#define ACTIONS_PER_OBJECT sizeof(((MicrogameRuntime *)0)->actions[0])
#define RANDOM_STATE OFFSET_OF(MicrogameRuntime, random)

// Indexing the runtime by OBJECT_SIZE gives a pointer 0x50 bytes *before* the
// object (MICROGAME_SHIFTED_BASE); its fields are read through
// MICROGAME_SHIFTED_OBJECT.
#define OBJ (s + off)
struct Obj { u8 b[OBJECT_SIZE]; };

// Rule 0 of this object, read as ints at runtime offsets.
#define CFG(n) FIELD(((u8 *)s + id * ACTIONS_PER_OBJECT), n)
// Rule 0 of object 0 as runtime offsets; CFG() adds the object.
#define START_ACTION(slot, member) OFFSET_OF(MicrogameRuntime, actions[0][0][slot].member)
#define START_ART           START_ACTION(0, args[0])  // action 0 args[0]
#define START_PLAYBACK      START_ACTION(0, args[1])  // action 0 args[1]
#define START_RATE          START_ACTION(0, args[2])  // action 0 args[2]
#define START_PLACEMENT     START_ACTION(1, mode)  // action 1 mode: 0 = placed, 1 = attached
#define START_POSITION_KIND START_ACTION(1, args[0])  // 0 = fixed point, 1 = random in an area
#define START_RANDOM_KIND   START_ACTION(1, args[1])  // which random placement style
#define START_PARENT        START_ACTION(1, args[2])
#define START_X             START_ACTION(1, args[3])
#define START_Y             START_ACTION(1, args[4])
#define START_X2            START_ACTION(1, args[5])
#define START_Y2            START_ACTION(1, args[6])

// Condition fields (conditions[id][rule][i], at runtime offsets).
#define CONDITION_KIND      OFFSET_OF(MicrogameRuntime, conditions[0][0][0].kind)
#define CONDITION_MODE      OFFSET_OF(MicrogameRuntime, conditions[0][0][0].args[0])
#define CONDITION_LOW       OFFSET_OF(MicrogameRuntime, conditions[0][0][0].args[1])
#define CONDITION_HIGH      OFFSET_OF(MicrogameRuntime, conditions[0][0][0].args[2])

extern "C" {
int IsObjectSlotUsed(u8 *, int), IsObjectRuleSlotUsed(u8 *, int, int),
    RandomRangeInclusive_01ff80b4(u8 *, int, int);
void target_01ffd420(u8 *, int, int),
    target_01ffd5a8(u8 *, int, int, int, int, int, int, int);
}
#define IsObjectDefined IsObjectSlotUsed          // (game, object)
#define RuleHasActions IsObjectRuleSlotUsed           // (game, object, rule)
#define RandomRange RandomRangeInclusive_01ff80b4              // (random, low, high), inclusive
#define UpdateAttachedObjectPositions target_01ffd420
#define PlaceMicrogameObjectInRegion target_01ffd5a8

// Puts one microgame object into its starting state when a microgame begins.
//
// Rule 0 of every object holds its start settings, decoded by
// DecodeMicrogameRulesAndInitializeObjects: action 0 is the starting
// animation and action 1 the starting position. This routine applies them,
// then rolls the random delays used by "after a random time" conditions.
//
// This source compiles to the exact retail bytes, so its shape is fixed; names
// are given through the macros above, which expand to the original expressions.
extern "C" void InitializeMicrogameObject(u8 *s, int id) {
  int nv;
  int off = id * OBJECT_SIZE;
  // active: written as a byte offset, as the struct form compiles differently.
  (s + OFFSET_OF(MicrogameRuntime, objects[0].active))[off] = 0;  // inactive unless the object exists and has a start rule
  if (id < 0 || id >= 15 || !IsObjectDefined(*(u8 **)s, id) ||
      !RuleHasActions(*(u8 **)s, id, 0))
    return;
  (s + OFFSET_OF(MicrogameRuntime, objects[0].active))[off] = 1;
  u8 *obj = ((Obj *)s)[id].b;
  // Starting animation.
  MICROGAME_SHIFTED_OBJECT(obj)->art = CFG(START_ART);
  MICROGAME_SHIFTED_OBJECT(obj)->playback = CFG(START_PLAYBACK);
  MICROGAME_SHIFTED_OBJECT(obj)->rate = CFG(START_RATE);
  MICROGAME_SHIFTED_OBJECT(obj)->animationFlag = 0;
  MICROGAME_SHIFTED_OBJECT(obj)->animationEnded = 0;
  MICROGAME_SHIFTED_OBJECT(obj)->frame = 0;
  nv = off;
  // Starting position.
  switch (CFG(START_PLACEMENT)) {
  case 0: {
    int x = CFG(START_X), y = CFG(START_Y), x2 = CFG(START_X2),
        y2 = CFG(START_Y2);
    MICROGAME_SHIFTED_OBJECT(OBJ)->motion = MOTION_STILL;
    switch (CFG(START_POSITION_KIND)) {
    case 0:
      MICROGAME_SHIFTED_OBJECT(OBJ)->x = x << 12;
      MICROGAME_SHIFTED_OBJECT(OBJ)->y = y << 12;
      UpdateAttachedObjectPositions(s, id, 0);
      break;
    case 1:
      switch (CFG(START_RANDOM_KIND)) {
      case 0:
        PlaceMicrogameObjectInRegion(s, id, x, y, x2, y2, 1, MICROGAME_START_PLACE_ATTEMPTS);
        break;
      case 1:
        PlaceMicrogameObjectInRegion(s, id, x, y, x2, y2, 0, MICROGAME_START_PLACE_ATTEMPTS);
        break;
      }
      UpdateAttachedObjectPositions(s, id, 0);
      break;
    }
    break;
  }
  case 1:
    // Attached: the position follows the parent; offsets are stored relative
    // to the centre (96, 64). The OFF_SCREEN placeholder is overwritten once
    // the position is computed from the parent.
    MICROGAME_SHIFTED_OBJECT(obj)->motion = MOTION_ATTACHED;
    MICROGAME_SHIFTED_OBJECT(obj)->parent = CFG(START_PARENT);
    MICROGAME_SHIFTED_OBJECT(obj)->x = OFF_SCREEN;
    MICROGAME_SHIFTED_OBJECT(obj)->y = OFF_SCREEN;
    MICROGAME_SHIFTED_OBJECT(obj)->offsetX = (CFG(START_X) - MICROGAME_CENTRE_X) << 12;
    MICROGAME_SHIFTED_OBJECT(obj)->offsetY = (CFG(START_Y) - MICROGAME_CENTRE_Y) << 12;
    break;
  }
  // Roll the delay for every "after a random time" condition of rules 1-5.
  // The same delays are rolled six times over (pass); only the last roll is
  // kept, but each one advances the random generator, as in retail.
  int rule, pass;
  u8 *o = s + nv;
  u8 *bb = s + id * CONDITIONS_PER_OBJECT;
  for (rule = 1; rule < 6; ++rule) {
    if (MICROGAME_SHIFTED_OBJECT(o)->active) {
      u8 *tb = bb + rule * 192;
      u8 *ob = o + rule * 24;
      for (pass = 0; pass < 6; ++pass)
        for (int i = 0; i < 6; ++i) {
          u8 *t = tb + i * 32;
          switch (FIELD(t, CONDITION_KIND)) { case CONDITION_TIME: if (FIELD(t, CONDITION_MODE) == TIME_RANDOM_STEP) {
          int low = FIELD(t, CONDITION_LOW), high = FIELD(t, CONDITION_HIGH);
          // Delays cannot exceed the microgame's length.
          switch ((*(u8 **)s)[GAME_LENGTH_SETTING]) {
          case MICROGAME_LENGTH_SHORT:
            if (low > MICROGAME_SHORT_STEPS)
              low = MICROGAME_SHORT_STEPS;
            if (high > MICROGAME_SHORT_STEPS)
              high = MICROGAME_SHORT_STEPS;
            break;
          case MICROGAME_LENGTH_LONG:
            if (low > MICROGAME_LONG_STEPS)
              low = MICROGAME_LONG_STEPS;
            if (high > MICROGAME_LONG_STEPS)
              high = MICROGAME_LONG_STEPS;
            break;
          }
          FIELD(ob + i * 4, OFFSET_OF(MicrogameRuntime, objects[0].randomDelay)) =
              RandomRange(s + RANDOM_STATE, low, high); } }
        }
    }
  }
}
