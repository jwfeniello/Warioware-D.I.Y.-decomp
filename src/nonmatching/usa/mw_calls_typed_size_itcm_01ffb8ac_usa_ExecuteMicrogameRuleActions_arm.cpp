// Runs the actions of one object's rule once its conditions are met.
//
// Each rule has up to six decoded actions (see
// DecodeMicrogameRulesAndInitializeObjects). This dispatcher moves objects,
// flips their switches, changes animations, ends the microgame as a loss,
// queues sounds and triggers screen effects.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long MaskRow;

enum ActionKind {
  MoveObject = 1,
  SetObjectSwitch,
  LoseMicrogame,
  SetAnimation,
  QueueSound,
  PlayEffect
};

// Modes of MoveObject.
enum MoveMode {
  Travel = 0,     // head in a direction or toward a point
  Stop,
  Place,          // jump to a point, a random spot, or attach to an object
  SwapPositions,  // trade places with another object
  MoveInArea,     // wander inside a rectangle
  FollowObject    // chase another object
};

// Values of MicrogameObject::motion.
enum Motion {
  Still = 0,
  Attached,
  Travelling,
  Wandering,
  Following,
  Locked = 5      // ignores MoveObject actions
};

struct ContactMask {
  MaskRow rows[64];
};

// One microgame object (0x2a14 bytes). Positions are 20.12 fixed point.
struct MicrogameObject {
  u8 active, tapped, reserved2, switchOn, previousSwitch, animationFlag,
      animationEnded, reserved7;
  int x, y;                    // 0x08: centre
  int offsetX, offsetY;        // 0x10: from the parent when attached/following
  int motion;                  // 0x18: see Motion
  int speed;                   // 0x1c: index into the speed table
  int parent;                  // 0x20
  int targetX, targetY;        // 0x24: whole pixels
  int movementArgs[6];         // 0x2c: MoveInArea arguments
  u16 angle, reserved46;       // 0x44: 0x10000 = full turn
  int velocityX, velocityY;    // 0x48
  int index;                   // 0x50: object number (0-14)
  int art, playback, rate, frame, elapsed;  // 0x54: animation state
  u8 animationTiming[0x88];
  ContactMask masks[4][5];
  u8 reserved28f0[4];
  int randomDelay[6][6];
  u8 reserved2984[0x90];
};

// A decoded action: kind, mode plus up to ten arguments.
struct RuleAction {
  int kind, mode, args[10];
};

// The screen object that plays effects; only the slot used here is named.
struct Display {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void slot17();
  virtual void effect(int, int);
};

// Eight sound events fit in the queue. The count keeps rising and wraps
// around the slots.
struct SoundQueue {
  int count, soundIds[8], x[8];
};

// The state of a running microgame (only the parts used here are named).
struct MicrogameRuntime {
  u8 *game;                          // 0x00
  Display *display;                  // 0x04
  u8 reserved08[0x1f];
  u8 effectShown;                    // 0x27: set by effect 3
  u8 reserved28;
  u8 onceEffectPlayed;               // 0x29: effect 2 plays only once
  u8 reserved2a[0x12];
  int effectArgument;                // 0x3c
  u8 won, lost, reserved42, loseRequested;  // 0x40
  u8 reserved44[0xc];
  MicrogameObject objects[15];       // 0x50
  u8 reserved2777c[0x20];
  u8 random[0x24];                   // 0x2779c
  SoundQueue sounds;                 // 0x277c0
  u8 conditions[15][6][6][32];       // 0x27804
  RuleAction actions[15][6][6];      // 0x2bb84: [object][rule][slot]
};

#define OFFSET_OF(type, field) ((int)&((type *)0)->field)
typedef char CheckObjectSize[sizeof(MicrogameObject) == 0x2a14 ? 1 : -1];
typedef char CheckLost[OFFSET_OF(MicrogameRuntime, lost) == 0x41 ? 1 : -1];
typedef char CheckSounds[OFFSET_OF(MicrogameRuntime, sounds) == 0x277c0 ? 1 : -1];
typedef char CheckActions[OFFSET_OF(MicrogameRuntime, actions) == 0x2bb84 ? 1 : -1];

extern "C" {
int target_01ff80b4(u8 *, int, int), target_020b3f68(int, int),
    target_0208f860(int, int), target_01ff909c(int, int);
void target_01ffd5a8(MicrogameRuntime *, int, int, int, int, int, int, int),
    target_01ffd420(MicrogameRuntime *, int, int),
    target_01ffd948(MicrogameRuntime *, int);
extern int target_020b7d28[];
extern short target_020ba9c0[][2];
}
#define RandomRange target_01ff80b4            // (random, low, high), inclusive
#define Divide target_020b3f68                 // CodeWarrior signed division
#define FX_Atan2 target_0208f860               // NitroSDK: atan2(y, x) in 4.12 radians
#define VectorLength target_01ff909c
#define PlaceMicrogameObjectInRegion target_01ffd5a8
#define UpdateAttachedObjectPositions target_01ffd420
#define StartMicrogameBoundedMotion target_01ffd948
#define SpeedTable target_020b7d28             // pixels per frame (4.12) by speed setting
#define FX_SinCosTable target_020ba9c0         // NitroSDK: {sin, cos} per 1/4096 turn

#define FX_PI 0x3243                           // pi in 4.12 fixed point

// Converts a 20.12 fixed-point position to whole pixels.
inline int wholePixels(int fixed) {
  return (fixed + 0x10000000) / 4096 - 65536;
}

// Radians (4.12) to a 16-bit angle.
inline int angleFromRadians(int radians) {
  return Divide(radians << 15, FX_PI);
}

extern "C" void itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions(u8 *bytes,
                                                              int objectId,
                                                              int ruleIndex) {
  MicrogameRuntime *runtime = (MicrogameRuntime *)bytes;
  MicrogameObject *object = &runtime->objects[objectId];
  RuleAction *actions = runtime->actions[objectId][ruleIndex];
  int slot = 0;
  do {
    RuleAction *action = &actions[slot];
    int *args = action->args;
    switch (action->kind) {
    case MoveObject:
      if (object->motion == Locked)
        break;
      switch (action->mode) {
      case Travel: {
        // Optionally jump to a start point first.
        switch (args[0]) {
        case 0:
          break;
        case 1: {
          int x = args[3], y = args[4];
          switch (args[1]) {
          case 0:  // absolute
            object->x = x << 12;
            object->y = y << 12;
            break;
          case 1: {  // relative to another object, offsets around (96, 64)
            int parentId = args[2];
            // Retail range-checks this object's id, not the parent's.
            if (objectId >= 0 && objectId < 15) {
              MicrogameObject *parent = &runtime->objects[parentId];
              object->x = parent->x + ((x - 96) << 12);
              object->y = parent->y + ((y - 64) << 12);
            }
          } break;
          }
          break;
        }
        }
        // Pick the target: a compass direction (0 = up, clockwise to 7 =
        // up-left), a random direction, or a point.
        object->targetX = wholePixels(object->x);
        object->targetY = wholePixels(object->y);
        switch (args[5]) {
        case 0:
        case 1: {
          int direction = args[8];
          if (args[5] == 1)
            direction = RandomRange(runtime->random, 0, 7);
          // A target 4096 pixels away stands in for "keep going".
          switch (direction) {
          case 1:
          case 2:
          case 3:
            object->targetX = wholePixels(object->x) + 4096;
            break;
          case 5:
          case 6:
          case 7:
            object->targetX = wholePixels(object->x) - 4096;
            break;
          }
          switch (direction) {
          case 3:
          case 4:
          case 5:
            object->targetY = wholePixels(object->y) + 4096;
            break;
          case 0:
          case 1:
          case 7:
            object->targetY = wholePixels(object->y) - 4096;
            break;
          }
          object->angle = (direction << 13) - 0x4000;
          break;
        }
        case 2:
          object->targetX = args[6];
          object->targetY = args[7];
          object->angle = angleFromRadians(
              FX_Atan2(object->targetY - wholePixels(object->y),
                       object->targetX - wholePixels(object->x)));
          break;
        }
        object->motion = Travelling;
        object->speed = args[9];
        int dx = object->targetX - wholePixels(object->x),
            dy = object->targetY - wholePixels(object->y);
        int length = VectorLength(dx, dy), speed = SpeedTable[object->speed];
        object->velocityX = Divide(dx * speed, length);
        object->velocityY = Divide(dy * speed, length);
        break;
      }
      case Place: {
        int x = args[4], y = args[5], x2 = args[6], y2 = args[7];
        object->motion = Still;
        switch (args[0]) {
        case 0:
          switch (args[1]) {
          case 0:  // a fixed point
            object->x = x << 12;
            object->y = y << 12;
            break;
          case 1:  // a random spot inside (x, y)-(x2, y2)
            switch (args[2]) {
            case 0:
              PlaceMicrogameObjectInRegion(runtime, objectId, x, y, x2, y2, 1, 8);
              break;
            case 1:
              PlaceMicrogameObjectInRegion(runtime, objectId, x, y, x2, y2, 0, 8);
              break;
            }
            break;
          }
          break;
        case 1: {  // attach to another object
          object->motion = Attached;
          object->parent = args[3];
          MicrogameObject *parent = &runtime->objects[object->parent];
          object->offsetX = (args[4] - 96) << 12;
          object->offsetY = (args[5] - 64) << 12;
          object->x = parent->x + object->offsetX;
          object->y = parent->y + object->offsetY;
          UpdateAttachedObjectPositions(runtime, objectId, 0);
          break;
        }
        }
        object->velocityX = 0;
        object->velocityY = 0;
        break;
      }
      case SwapPositions: {
        MicrogameObject *other = &runtime->objects[args[0]];
        object->motion = Still;
        other->motion = Still;
        int x = object->x, y = object->y;
        object->x = other->x;
        object->y = other->y;
        other->x = x;
        other->y = y;
        object->velocityX = 0;
        object->velocityY = 0;
        other->velocityX = 0;
        other->velocityY = 0;
        break;
      }
      case MoveInArea:
        object->motion = Wandering;
        for (int i = 0; i < 6; ++i)
          object->movementArgs[i] = args[i];
        object->speed = args[6];
        StartMicrogameBoundedMotion(runtime, objectId);
        break;
      case FollowObject: {
        object->motion = Following;
        object->parent = args[0];
        object->offsetX = (args[1] - 96) << 12;
        object->offsetY = (args[2] - 64) << 12;
        object->speed = args[3];
        MicrogameObject *parent = &runtime->objects[object->parent];
        int speed = SpeedTable[object->speed];
        object->angle = angleFromRadians(
            FX_Atan2(parent->y + object->offsetY - object->y,
                     parent->x + object->offsetX - object->x));
        object->velocityX = speed * FX_SinCosTable[object->angle >> 4][1] / 4096;
        object->velocityY = speed * FX_SinCosTable[object->angle >> 4][0] / 4096;
        break;
      }
      case Stop:
        object->motion = Still;
        object->velocityX = 0;
        object->velocityY = 0;
        break;
      }
      break;
    case SetObjectSwitch:
      switch (action->mode) {
      case 1:
        object->switchOn = 0;
        break;
      case 0:
        object->switchOn = 1;
        break;
      }
      break;
    case LoseMicrogame:
      if (!runtime->won && !runtime->lost) {
        runtime->lost = 1;
        runtime->loseRequested = 1;
      }
      break;
    case SetAnimation:
      switch (action->mode) {
      case 1:  // stop
        object->playback = 0;
        object->animationFlag = 0;
        object->animationEnded = 0;
        break;
      case 0:  // play an art from its first frame
        object->frame = 0;
        object->elapsed = 0;
        object->art = args[0];
        object->playback = args[1];
        object->rate = args[2];
        object->animationFlag = 0;
        object->animationEnded = 0;
        break;
      }
      break;
    case QueueSound: {
      // Sound number = bank (mode) * 8 + entry, clamped to 0-63, queued with
      // the object's x position.
      int event = args[0] + action->mode * 8;
      int x = wholePixels(object->x);
      int index = runtime->sounds.count % 8;
      if (event < 0)
        event = 0;
      if (event > 63)
        event = 63;
      ++runtime->sounds.count;
      runtime->sounds.soundIds[index] = event;
      runtime->sounds.x[index] = x;
      break;
    }
    case PlayEffect:
      switch (action->mode) {
      case 0:
      case 1:
        runtime->display->effect(action->mode, runtime->effectArgument);
        break;
      case 2:
        if (!runtime->onceEffectPlayed) {
          runtime->display->effect(action->mode, runtime->effectArgument);
          runtime->onceEffectPlayed = 1;
        }
        break;
      case 3:
        runtime->display->effect(action->mode, runtime->effectArgument);
        runtime->effectShown = 1;
        break;
      }
      break;
    }
  } while (++slot < 6);
}
