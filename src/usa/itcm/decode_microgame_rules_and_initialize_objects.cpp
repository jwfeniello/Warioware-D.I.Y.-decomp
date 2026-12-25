// Starts a microgame: unpacks every object's rules from the saved microgame
// data into fixed-size tables, then puts the objects in their start state.
//
// In the microgame data each of the 15 objects owns 720 bytes: six rules of
// 120 bytes. A rule packs six conditions (8 bytes each) followed by six
// actions (12 bytes each) as little-endian bit fields. Rule 0 is special: it
// has no conditions and holds the object's starting animation and position.

#include "wwdiy/microgame.h"

extern "C" {
unsigned ReadRuleBits(const void *data, int bitOffset, int bitCount);
int ReadSignedRuleBits(const void *data, int bitOffset, int bitCount);
int CountRuleActions(void *objectRules);  // leading non-empty actions of rule 0
int ClampDecodedRuleField(int value, int low, int high);
unsigned NextMicrogameRandomValue(RandomState *);
void InitTempoTiming(int *, int);
void MI_CpuFill8(void *, int value, int size);
void ResetMicrogameObjectState(MicrogameObject *);
void BuildAnimationContactMasks(MicrogameObject *, u8 *game);
void FindAnimationContactBounds(MicrogameObject *, u8 *game);
void InitializeMicrogameObject(MicrogameRuntime *, int objectId);
void UpdateAttachedObjectPositions(MicrogameRuntime *, int objectId, int);
}

// Reads an unsigned field and clamps it to [0, high].
#define FIELD(bits, offset, width, high) \
    ClampDecodedRuleField(ReadRuleBits(bits, offset, width), 0, high)
// Coordinates are signed 10-bit fields.
#define COORDINATE(bits, offset) ((short)ReadSignedRuleBits(bits, offset, 10))

#define SAVED_RULES ((SavedRules *)(runtime->game + GAME_RULES))
#define SAVED_WIN_CONDITIONS \
    ((SavedWinConditionGroup *)(runtime->game + GAME_WIN_CONDITIONS))
#define CONDITION runtime->conditions[object][rule][i]
#define ACTION runtime->actions[object][rule][kept]

// Does what the head of this file says for the game runtime->game; nothing
// without one.
extern "C" void DecodeMicrogameRulesAndInitializeObjects(MicrogameRuntime *runtime) {
  if (!runtime->game)
    return;
  u8 deferred[15];
  int order[15];
  runtime->clock[1] = runtime->game[GAME_TIMER_SETTING];
  InitTempoTiming(runtime->clock, 0);
  for (int i = 0; i < 15; ++i)
    deferred[i] = 0;
  MI_CpuFill8(runtime->conditions, 0, sizeof(runtime->conditions));
  MI_CpuFill8(runtime->actions, 0, sizeof(runtime->actions));
  // Clears the start of the actions again rather than the win conditions; those
  // are all overwritten below anyway.
  MI_CpuFill8(runtime->actions, 0, sizeof(runtime->winConditions));

  for (int object = 0; object < 15; ++object) {
    if (!CountRuleActions(&SAVED_RULES->objects[object]))
      continue;  // no start rule: the object is unused
    for (int rule = 0; rule < 6; ++rule) {
      SavedRule *saved = &SAVED_RULES->objects[object].rules[rule];

      // Conditions: 8 bytes each. Bits 52-53 set to 1 end the list early.
      for (int i = 0; i < 6; ++i) {
        SavedCondition *packed = &saved->conditions[i];
        if (FIELD(packed, 52, 2, 2) == 1) {
          runtime->conditions[object][rule][0].kind = 0;
          break;
        }
        int kind = FIELD(packed, 0, 4, 6);
        CONDITION.kind = kind;
        switch (kind) {
        case 0:
          break;
        case 1:
          CONDITION.args[0] = FIELD(packed, 4, 2, 1);
          break;
        case 2:  // time: exact or random between args[1] and args[2]
          CONDITION.args[0] = FIELD(packed, 4, 8, 1);
          CONDITION.args[1] = ReadSignedRuleBits(packed, 12, 8);
          CONDITION.args[2] = ReadSignedRuleBits(packed, 20, 8);
          break;
        case 3:  // object in or touching an area
          CONDITION.args[0] = FIELD(packed, 4, 2, 1);
          CONDITION.args[1] = FIELD(packed, 6, 4, 14);
          CONDITION.args[2] = COORDINATE(packed, 10);
          CONDITION.args[3] = COORDINATE(packed, 20);
          CONDITION.args[4] = COORDINATE(packed, 30);
          CONDITION.args[5] = COORDINATE(packed, 40);
          CONDITION.args[6] = FIELD(packed, 50, 2, 1);
          break;
        case 4:
          CONDITION.args[0] = FIELD(packed, 12, 4, 14);
          CONDITION.args[1] = FIELD(packed, 16, 8, 3);
          break;
        case 5:
          CONDITION.args[0] = FIELD(packed, 4, 8, 1);
          CONDITION.args[1] = FIELD(packed, 12, 8, 3);
          break;
        case 6:
          CONDITION.args[0] = FIELD(packed, 4, 8, 5);
          break;
        }
      }

      // Actions: 12 bytes each, after the conditions. Disabled actions
      // (bits 68-69 = 1, rules 1-5 only) are skipped and the rest packed
      // together; an empty action ends the list.
      int slot = 0;
      int kept = 0;
      for (; slot < 6; ++slot) {
        SavedAction *packed = &saved->actions[slot];
        if (rule != 0 && FIELD(packed, 68, 2, 2) == 1)
          continue;
        int kind = FIELD(packed, 0, 4, 7);
        ACTION.kind = kind;
        switch (kind) {
        case 1: {  // move the object
          int mode = FIELD(packed, 4, 4, 5);
          ACTION.mode = mode;
          switch (mode) {
          case 0:
            ACTION.args[0] = FIELD(packed, 8, 2, 1);
            ACTION.args[1] = FIELD(packed, 10, 2, 1);
            ACTION.args[2] = FIELD(packed, 12, 4, 14);
            ACTION.args[3] = COORDINATE(packed, 16);
            ACTION.args[4] = COORDINATE(packed, 26);
            ACTION.args[5] = FIELD(packed, 36, 2, 2);
            ACTION.args[6] = COORDINATE(packed, 38);
            ACTION.args[7] = COORDINATE(packed, 48);
            ACTION.args[8] = FIELD(packed, 58, 4, 7);
            ACTION.args[9] = FIELD(packed, 62, 3, 4);
            break;
          case 1:
          case 2:
            ACTION.args[0] = FIELD(packed, 8, 4, 1);
            ACTION.args[1] = FIELD(packed, 12, 3, 1);
            ACTION.args[2] = FIELD(packed, 15, 3, 1);
            ACTION.args[3] = FIELD(packed, 18, 4, 14);
            ACTION.args[4] = COORDINATE(packed, 22);
            ACTION.args[5] = COORDINATE(packed, 32);
            ACTION.args[6] = COORDINATE(packed, 42);
            ACTION.args[7] = COORDINATE(packed, 52);
            break;
          case 3:
            ACTION.args[0] = FIELD(packed, 8, 4, 14);
            break;
          case 4:
            ACTION.args[0] = FIELD(packed, 8, 4, 3);
            ACTION.args[1] = FIELD(packed, 12, 3, 1);
            ACTION.args[2] = COORDINATE(packed, 15);
            ACTION.args[3] = COORDINATE(packed, 25);
            ACTION.args[4] = COORDINATE(packed, 35);
            ACTION.args[5] = COORDINATE(packed, 45);
            ACTION.args[6] = FIELD(packed, 55, 3, 4);
            break;
          case 5:
            ACTION.args[0] = FIELD(packed, 8, 4, 14);
            ACTION.args[1] = COORDINATE(packed, 12);
            ACTION.args[2] = COORDINATE(packed, 22);
            ACTION.args[3] = FIELD(packed, 32, 10, 4);
            break;
          }
          break;
        }
        case 2:  // set the object's switch
          ACTION.mode = FIELD(packed, 4, 8, 1);
          break;
        case 4:  // change animation
          ACTION.mode = FIELD(packed, 4, 8, 1);
          ACTION.args[0] = FIELD(packed, 12, 8, 3);
          ACTION.args[1] = FIELD(packed, 20, 8, 2);
          ACTION.args[2] = FIELD(packed, 28, 8, 4);
          break;
        case 5:  // queue a sound
          ACTION.mode = FIELD(packed, 4, 8, 7);
          ACTION.args[0] = FIELD(packed, 12, 8, 7);
          break;
        case 6:  // screen effect
          ACTION.mode = FIELD(packed, 4, 8, 3);
          break;
        case 7:
          ACTION.mode = FIELD(packed, 4, 3, 1);
          ACTION.args[0] = FIELD(packed, 7, 3, 1);
          ACTION.args[1] = FIELD(packed, 10, 3, 1);
          ACTION.args[2] = FIELD(packed, 13, 4, 14);
          ACTION.args[3] = COORDINATE(packed, 17);
          ACTION.args[4] = COORDINATE(packed, 27);
          ACTION.args[5] = COORDINATE(packed, 37);
          ACTION.args[6] = COORDINATE(packed, 47);
          break;
        case 3:  // lose the microgame: no arguments
          break;
        case 0:
        default:  // the end of the list
          slot = 5;
          break;
        }
        ++kept;
      }
    }
    // Objects that start at a random spot of the second random style
    // (action 1: mode 0, args 1, 1) are started after all the others.
    if (runtime->actions[object][0][1].mode == 0 &&
        runtime->actions[object][0][1].args[0] == 1 &&
        runtime->actions[object][0][1].args[1] == 1)
      deferred[object] = 1;
  }

  for (int group = 0; group < 6; ++group)
    for (int i = 0; i < 6; ++i) {
      runtime->winConditions[group][i].kind =
          ReadRuleBits(&SAVED_WIN_CONDITIONS[group].conditions[i], 0, 4);
      runtime->winConditions[group][i].object =
          ReadRuleBits(&SAVED_WIN_CONDITIONS[group].conditions[i], 4, 4);
    }

  for (int i = 0; i < 15; ++i) {
    ResetMicrogameObjectState(&runtime->objects[i]);
    runtime->objects[i].index = i;
    BuildAnimationContactMasks(&runtime->objects[i], runtime->game);
    FindAnimationContactBounds(&runtime->objects[i], runtime->game);
  }

  // Start the objects in a random order (Fisher-Yates shuffle).
  for (int i = 0; i < 15; ++i)
    order[i] = i;
  for (int i = 14; i > 0; --i) {
    int j = NextMicrogameRandomValue(&runtime->random) % (i + 1);
    int swapped = order[i];
    order[i] = order[j];
    order[j] = swapped;
  }
  for (int i = 0; i < 15; ++i)
    if (!deferred[order[i]])
      InitializeMicrogameObject(runtime, order[i]);
  for (int i = 0; i < 15; ++i)
    if (deferred[order[i]])
      InitializeMicrogameObject(runtime, order[i]);
  for (int i = 0; i < 15; ++i)
    if (runtime->objects[i].active && runtime->objects[i].motion == 0)
      UpdateAttachedObjectPositions(runtime, i, 0);
}
