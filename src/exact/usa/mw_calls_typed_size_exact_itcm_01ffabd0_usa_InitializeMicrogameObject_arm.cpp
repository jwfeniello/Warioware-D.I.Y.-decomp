/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeMicrogameObject itcm_01ffabd0_usa_InitializeMicrogameObject
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
// Puts one microgame object into its starting state when a microgame begins.
//
// Rule 0 of every object holds its start settings, decoded by
// DecodeMicrogameRulesAndInitializeObjects: action 0 is the starting
// animation and action 1 the starting position. This routine applies them,
// then rolls the random delays used by "after a random time" conditions.
//
// This source compiles to the exact retail bytes, so its shape is fixed; names
// are given through the macros below, which expand to the original expressions.

#include "wwdiy/microgame.h"

#define FIELD(p, n) (*(int *)((p) + (n)))

// Microgame runtime layout (offsets from the runtime base `s`):
//   0x00     u8 *game          loaded microgame data
//   0x50     objects[15]       0x2a14 bytes each (MicrogameObject in wwdiy/microgame.h)
//   0x2779c  random generator state
//   0x27804  conditions[15][6 rules][6]   decoded, 8 ints each
//   0x2bb84  actions[15][6 rules][6]      decoded, 12 ints each
#define OBJECT_SIZE sizeof(MicrogameObject)
#define CONDITIONS_PER_OBJECT sizeof(((MicrogameRuntime *)0)->conditions[0])
#define ACTIONS_PER_OBJECT sizeof(((MicrogameRuntime *)0)->actions[0])
#define RANDOM_STATE OFFSET_OF(MicrogameRuntime, random)

// Indexing the runtime by OBJECT_SIZE gives a pointer 0x50 bytes *before* the
// object, so object fields appear at (their offset + 0x50).
//   +0x50 active       +0x55 animationFlag  +0x56 animationEnded
//   +0x58 x            +0x5c y              (20.12 fixed point)
//   +0x60 offsetX      +0x64 offsetY        (from the parent when attached)
//   +0x68 motion       (0 = free, 1 = attached to a parent object)
//   +0x70 parent
//   +0xa4 art          +0xa8 playback       +0xac rate      +0xb0 frame
//   +0x2944 randomDelay[6 rules][6 conditions]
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
#define CONDITION_TIME      2  // kind: time has passed
#define TIME_RANDOM         1  // mode: a random time between low and high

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

extern "C" void InitializeMicrogameObject(u8 *s, int id) {
  int nv;
  int off = id * OBJECT_SIZE;
  (s + 0x50)[off] = 0;  // inactive unless the object exists and has a start rule
  if (id < 0 || id >= 15 || !IsObjectDefined(*(u8 **)s, id) ||
      !RuleHasActions(*(u8 **)s, id, 0))
    return;
  (s + 0x50)[off] = 1;
  u8 *obj = ((Obj *)s)[id].b;
  // Starting animation.
  FIELD(obj, 0xa4) = CFG(START_ART);
  FIELD(obj, 0xa8) = CFG(START_PLAYBACK);
  FIELD(obj, 0xac) = CFG(START_RATE);
  obj[0x55] = 0;
  obj[0x56] = 0;
  FIELD(obj, 0xb0) = 0;
  nv = off;
  // Starting position.
  switch (CFG(START_PLACEMENT)) {
  case 0: {
    int x = CFG(START_X), y = CFG(START_Y), x2 = CFG(START_X2),
        y2 = CFG(START_Y2);
    FIELD(OBJ, 0x68) = 0;
    switch (CFG(START_POSITION_KIND)) {
    case 0:
      FIELD(OBJ, 0x58) = x << 12;
      FIELD(OBJ, 0x5c) = y << 12;
      UpdateAttachedObjectPositions(s, id, 0);
      break;
    case 1:
      switch (CFG(START_RANDOM_KIND)) {
      case 0:
        PlaceMicrogameObjectInRegion(s, id, x, y, x2, y2, 1, 24);
        break;
      case 1:
        PlaceMicrogameObjectInRegion(s, id, x, y, x2, y2, 0, 24);
        break;
      }
      UpdateAttachedObjectPositions(s, id, 0);
      break;
    }
    break;
  }
  case 1:
    // Attached: the position follows the parent; offsets are stored relative
    // to (96, 64). The 0x10000000 placeholder is overwritten once the
    // position is computed from the parent.
    FIELD(obj, 0x68) = 1;
    FIELD(obj, 0x70) = CFG(START_PARENT);
    FIELD(obj, 0x58) = 0x10000000;
    FIELD(obj, 0x5c) = 0x10000000;
    FIELD(obj, 0x60) = (CFG(START_X) - 96) << 12;
    FIELD(obj, 0x64) = (CFG(START_Y) - 64) << 12;
    break;
  }
  // Roll the delay for every "after a random time" condition of rules 1-5.
  // The same delays are rolled six times over (pass); only the last roll is
  // kept, but each one advances the random generator, as in retail.
  int rule, pass;
  u8 *o = s + nv;
  u8 *bb = s + id * CONDITIONS_PER_OBJECT;
  for (rule = 1; rule < 6; ++rule) {
    if (o[0x50]) {
      u8 *tb = bb + rule * 192;
      u8 *ob = o + rule * 24;
      for (pass = 0; pass < 6; ++pass)
        for (int i = 0; i < 6; ++i) {
          u8 *t = tb + i * 32;
          switch (FIELD(t, CONDITION_KIND)) { case CONDITION_TIME: if (FIELD(t, CONDITION_MODE) == TIME_RANDOM) {
          int low = FIELD(t, CONDITION_LOW), high = FIELD(t, CONDITION_HIGH);
          // Delays cannot exceed the microgame's length (game byte 0xe605:
          // 0 = short, 1 = long).
          switch ((*(u8 **)s)[0xe605]) {
          case 0:
            if (low > 32)
              low = 32;
            if (high > 32)
              high = 32;
            break;
          case 1:
            if (low > 64)
              low = 64;
            if (high > 64)
              high = 64;
            break;
          }
          FIELD(ob + i * 4, 0x2944) =
              RandomRange(s + RANDOM_STATE, low, high); } }
        }
    }
  }
}
