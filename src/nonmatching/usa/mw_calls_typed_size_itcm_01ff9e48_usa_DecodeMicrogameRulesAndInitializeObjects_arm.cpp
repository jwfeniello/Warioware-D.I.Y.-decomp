// Starts a microgame: unpacks every object's rules from the saved microgame
// data into fixed-size tables, then puts the objects in their start state.
//
// In the microgame data each of the 15 objects owns 720 bytes: six rules of
// 120 bytes. A rule packs six conditions (8 bytes each) followed by six
// actions (12 bytes each) as little-endian bit fields. Rule 0 is special: it
// has no conditions and holds the object's starting animation and position.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long MaskRow;

struct ContactMask {
    MaskRow rows[64];
};

// One microgame object (0x2a14 bytes). Positions are 20.12 fixed point.
struct MicrogameObject {
    u8 active, tapped, reserved2, switchOn, previousSwitch, animationFlag,
        animationEnded, reserved7;
    int x, y;                      // 0x08: centre
    int offsetX, offsetY;          // 0x10: from the parent when attached
    int motion;                    // 0x18: 0 still, 1 attached, 2 travelling, ...
    int speed, parent, targetX, targetY;
    int movementArgs[6];
    u16 angle, reserved46;
    int velocityX, velocityY;
    int index;                     // 0x50: object number (0-14)
    int art, playback, rate, frame, elapsed;
    u8 animationTiming[0x88];
    ContactMask masks[4][5];       // 0xf0: [art][frame]; frame 4 is all frames ORed
    u8 reserved28f0[4];
    int randomDelay[6][6];         // 0x28f4: rolled delay per rule and condition
    u8 reserved2984[0x90];
};

// A decoded condition: kind plus up to seven arguments.
struct RuleCondition {
    int kind;
    int args[7];
};

// A decoded action: kind, mode plus up to ten arguments.
struct RuleAction {
    int kind;
    int mode;
    int args[10];
};

// Six (a, b) pairs per group, unpacked from game bytes 0xe5b9-0xe5dc.
struct NibblePair {
    int low, high;
};

struct SoundQueue {
    int count, soundIds[8], x[8];
};

// The state of a running microgame.
struct MicrogameRuntime {
    u8 *game;                                // 0x00: loaded microgame data
    void *display;
    int clock[2];                            // 0x08: timer passed to ResetMicrogameTimer
    u8 reserved10[0x40];
    MicrogameObject objects[15];             // 0x50
    u8 reserved2777c[0x20];
    u8 random[0x24];                         // 0x2779c: random generator state
    SoundQueue sounds;                       // 0x277c0
    RuleCondition conditions[15][6][6];      // 0x27804: [object][rule][slot]
    RuleAction actions[15][6][6];            // 0x2bb84: [object][rule][slot]
    NibblePair pairs[6][6];                  // 0x320c4
};

#define OFFSET_OF(type, field) ((int)&((type *)0)->field)
typedef char CheckObjectSize[sizeof(MicrogameObject) == 0x2a14 ? 1 : -1];
typedef char CheckConditions[OFFSET_OF(MicrogameRuntime, conditions) == 0x27804 ? 1 : -1];
typedef char CheckActions[OFFSET_OF(MicrogameRuntime, actions) == 0x2bb84 ? 1 : -1];
typedef char CheckPairs[OFFSET_OF(MicrogameRuntime, pairs) == 0x320c4 ? 1 : -1];

// Where each object's rules live in the microgame data.
#define GAME_RULES 0xbb89
#define GAME_RULES_PER_OBJECT 720
#define GAME_RULE_SIZE 120
#define GAME_PAIRS 0xe5b9
#define GAME_TIMER_SETTING 0xb95a

extern "C" {
int target_0202d690(u8 *, int, int), target_0202d6f8(u8 *, int, int),
    target_0202de40(u8 *), target_020322b0(int, int, int);
unsigned target_01ff8024(u8 *);
void target_020346e8(int *, int), target_0209561c(void *, int, int),
    target_01ff90e4(MicrogameObject *), target_01ff93bc(MicrogameObject *, u8 *),
    target_01ff94c8(MicrogameObject *, u8 *), target_01ffabd0(MicrogameRuntime *, int),
    target_01ffd420(MicrogameRuntime *, int, u8 *);
}
#define ReadRuleBits target_0202d690           // (data, bitOffset, bitCount), unsigned
#define ReadSignedRuleBits target_0202d6f8     // (data, bitOffset, bitCount)
#define CountRuleActions target_0202de40       // leading non-empty actions of a rule
#define ClampUnsigned target_020322b0          // (value, low, high)
#define NextRandom target_01ff8024
#define ResetMicrogameTimer target_020346e8
#define MI_CpuFill8 target_0209561c
#define ResetMicrogameObjectState target_01ff90e4
#define BuildAnimationContactMasks target_01ff93bc
#define FindAnimationContactBounds target_01ff94c8
#define InitializeMicrogameObject target_01ffabd0
#define UpdateAttachedObjectPositions target_01ffd420

// Reads an unsigned field and clamps it to [0, high].
#define FIELD(bits, offset, width, high) \
    ClampUnsigned(ReadRuleBits(bits, offset, width), 0U, high)
#define SIGNED(bits, offset, width) ((int)(short)ReadSignedRuleBits(bits, offset, width))

extern "C" void
itcm_01ff9e48_usa_DecodeMicrogameRulesAndInitializeObjects(u8 *bytes) {
  MicrogameRuntime *runtime = (MicrogameRuntime *)bytes;
  if (!runtime->game)
    return;
  u8 *game = runtime->game;
  u8 deferred[15];
  int order[15];
  runtime->clock[1] = game[GAME_TIMER_SETTING];
  ResetMicrogameTimer(runtime->clock, 0);
  for (int i = 0; i < 15; ++i)
    deferred[i] = 0;
  MI_CpuFill8(runtime->conditions, 0, sizeof(runtime->conditions));
  MI_CpuFill8(runtime->actions, 0, sizeof(runtime->actions));
  // Retail clears 0x120 bytes at the actions again rather than `pairs`;
  // the pairs are all overwritten below anyway.
  MI_CpuFill8(runtime->actions, 0, sizeof(runtime->pairs));

  for (int object = 0; object < 15; ++object) {
    u8 *objectRules = game + GAME_RULES + object * GAME_RULES_PER_OBJECT;
    if (!CountRuleActions(objectRules))
      continue;  // no start rule: the object is unused
    for (int rule = 0; rule < 6; ++rule) {
      u8 *record = objectRules + rule * GAME_RULE_SIZE;

      // Conditions: 8 bytes each. Bits 52-53 set to 1 end the list early.
      RuleCondition *conditions = runtime->conditions[object][rule];
      for (int i = 0; i < 6; ++i) {
        u8 *packed = record + i * 8;
        if (ClampUnsigned(ReadRuleBits(packed, 52, 2), 0, 2) == 1) {
          conditions[0].kind = 0;
          break;
        }
        int *fields = &conditions[i].kind;
        int kind = ClampUnsigned(ReadRuleBits(packed, 0, 4), 0, 6);
        fields[0] = kind;
        switch (kind) {
        default:
          break;
        case 1:
          fields[1] = FIELD(packed, 4, 2, 1U);
          break;
        case 2:  // time: exact or random between args[1] and args[2]
          fields[1] = FIELD(packed, 4, 8, 1U);
          fields[2] = ReadSignedRuleBits(packed, 0xC, 8);
          fields[3] = ReadSignedRuleBits(packed, 0x14, 8);
          break;
        case 3:  // object in or touching an area
          fields[1] = FIELD(packed, 4, 2, 1U);
          fields[2] = FIELD(packed, 6, 4, 0xEU);
          fields[3] = SIGNED(packed, 0xA, 0xA);
          fields[4] = SIGNED(packed, 0x14, 0xA);
          fields[5] = SIGNED(packed, 0x1E, 0xA);
          fields[6] = SIGNED(packed, 0x28, 0xA);
          fields[7] = FIELD(packed, 0x32, 2, 1U);
          break;
        case 4:
          fields[1] = FIELD(packed, 0xC, 4, 0xEU);
          fields[2] = FIELD(packed, 0x10, 8, 3U);
          break;
        case 5:
          fields[1] = FIELD(packed, 4, 8, 1U);
          fields[2] = FIELD(packed, 0xC, 8, 3U);
          break;
        case 6:
          fields[1] = FIELD(packed, 4, 8, 5U);
          break;
        }
      }

      // Actions: 12 bytes each, after the conditions. Disabled actions
      // (bits 68-69 = 1, rules 1-5 only) are skipped and the rest packed
      // together; an empty action ends the list.
      int kept = 0;
      for (int slot = 0; slot < 6; ++slot) {
        u8 *packed = record + 48 + slot * 12;
        if (rule && ClampUnsigned(ReadRuleBits(packed, 68, 2), 0, 2) == 1)
          continue;
        int *fields = &runtime->actions[object][rule][kept].kind;
        int kind = ClampUnsigned(ReadRuleBits(packed, 0, 4), 0, 7);
        fields[0] = kind;
        int motion;
        switch (kind) {
        case 3:  // lose the microgame: no arguments
          break;
        default:
        case 0:
          slot = 5;
          break;
        case 1:  // move the object
          motion = FIELD(packed, 4, 4, 5U);
          fields[1] = motion;
          switch (motion) {
          default:
            break;
          case 0:
            fields[2] = FIELD(packed, 8, 2, 1U);
            fields[3] = FIELD(packed, 0xA, 2, 1U);
            fields[4] = FIELD(packed, 0xC, 4, 0xEU);
            fields[5] = (unsigned)(short)ReadSignedRuleBits(packed, 0x10, 0xA);
            fields[6] = SIGNED(packed, 0x1A, 0xA);
            fields[7] = FIELD(packed, 0x24, 2, 2U);
            fields[8] = (unsigned)(short)ReadSignedRuleBits(packed, 0x26, 0xA);
            fields[9] = SIGNED(packed, 0x30, 0xA);
            fields[10] = FIELD(packed, 0x3A, 4, 7U);
            fields[11] = FIELD(packed, 0x3E, 3, 4U);
            break;
          case 1:
          case 2:
            fields[2] = FIELD(packed, 8, 4, 1U);
            fields[3] = FIELD(packed, 0xC, 3, 1U);
            fields[4] = FIELD(packed, 0xF, 3, 1U);
            fields[5] = FIELD(packed, 0x12, 4, 0xEU);
            fields[6] = SIGNED(packed, 0x16, 0xA);
            fields[7] = (unsigned)(short)ReadSignedRuleBits(packed, 0x20, 0xA);
            fields[8] = (unsigned)(short)ReadSignedRuleBits(packed, 0x2A, 0xA);
            fields[9] = SIGNED(packed, 0x34, 0xA);
            break;
          case 3:
            fields[2] = FIELD(packed, 8, 4, 0xEU);
            break;
          case 4:
            fields[2] = FIELD(packed, 8, 4, 3U);
            fields[3] = FIELD(packed, 0xC, 3, 1U);
            fields[4] = (unsigned)(short)ReadSignedRuleBits(packed, 0xF, 0xA);
            fields[5] = (unsigned)(short)ReadSignedRuleBits(packed, 0x19, 0xA);
            fields[6] = SIGNED(packed, 0x23, 0xA);
            fields[7] = (unsigned)(short)ReadSignedRuleBits(packed, 0x2D, 0xA);
            fields[8] = FIELD(packed, 0x37, 3, 4U);
            break;
          case 5:
            fields[2] = FIELD(packed, 8, 4, 0xEU);
            fields[3] = (unsigned)(short)ReadSignedRuleBits(packed, 0xC, 0xA);
            fields[4] = (unsigned)(short)ReadSignedRuleBits(packed, 0x16, 0xA);
            fields[5] = FIELD(packed, 0x20, 0xA, 4U);
            break;
          }
          break;
        case 2:  // set the object's switch
          fields[1] = FIELD(packed, 4, 8, 1U);
          break;
        case 4:  // change animation
          fields[1] = FIELD(packed, 4, 8, 1U);
          fields[2] = FIELD(packed, 0xC, 8, 3U);
          fields[3] = FIELD(packed, 0x14, 8, 2U);
          fields[4] = FIELD(packed, 0x1C, 8, 4U);
          break;
        case 5:  // queue a sound
          fields[1] = FIELD(packed, 4, 8, 7U);
          fields[2] = FIELD(packed, 0xC, 8, 7U);
          break;
        case 6:  // screen effect
          fields[1] = FIELD(packed, 4, 8, 3U);
          break;
        case 7:
          fields[1] = FIELD(packed, 4, 3, 1U);
          fields[2] = FIELD(packed, 7, 3, 1U);
          fields[3] = FIELD(packed, 0xA, 3, 1U);
          fields[4] = FIELD(packed, 0xD, 4, 0xEU);
          fields[5] = (unsigned)(short)ReadSignedRuleBits(packed, 0x11, 0xA);
          fields[6] = SIGNED(packed, 0x1B, 0xA);
          fields[7] = (unsigned)(short)ReadSignedRuleBits(packed, 0x25, 0xA);
          fields[8] = (unsigned)(short)ReadSignedRuleBits(packed, 0x2F, 0xA);
          break;
        }
        ++kept;
      }
    }
    // Objects that start at a random spot of the second random style
    // (action 1: mode 0, args 1, 1) are started after all the others.
    RuleAction *start = &runtime->actions[object][0][1];
    if (!start->mode && start->args[0] == 1 && start->args[1] == 1)
      deferred[object] = 1;
  }

  for (int group = 0; group < 6; ++group)
    for (int i = 0; i < 6; ++i) {
      NibblePair *out = &runtime->pairs[group][i];
      u8 *record = game + GAME_PAIRS + group * 6 + i;
      out->low = ReadRuleBits(record, 0, 4);
      out->high = ReadRuleBits(record, 4, 4);
    }

  for (int i = 0; i < 15; ++i) {
    MicrogameObject *object = &runtime->objects[i];
    ResetMicrogameObjectState(object);
    object->index = i;
    BuildAnimationContactMasks(object, runtime->game);
    FindAnimationContactBounds(object, runtime->game);
  }

  // Start the objects in a random order (Fisher-Yates shuffle).
  for (int i = 0; i < 15; ++i)
    order[i] = i;
  for (int i = 14; i > 0; --i) {
    int j = NextRandom(runtime->random) % (i + 1);
    int tmp = order[i];
    order[i] = order[j];
    order[j] = tmp;
  }
  for (int i = 0; i < 15; ++i)
    if (!deferred[order[i]])
      InitializeMicrogameObject(runtime, order[i]);
  for (int i = 0; i < 15; ++i)
    if (deferred[order[i]])
      InitializeMicrogameObject(runtime, order[i]);
  for (int i = 0; i < 15; ++i) {
    MicrogameObject *object = &runtime->objects[i];
    if (object->active && !object->motion)
      UpdateAttachedObjectPositions(runtime, i, 0);
  }
}
