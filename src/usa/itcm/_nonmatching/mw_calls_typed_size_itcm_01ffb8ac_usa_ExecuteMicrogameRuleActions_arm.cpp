/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExecuteMicrogameRuleActions itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define _s32_div_f target_020b3f68
#define ComputeObjectVectorLength target_01ff909c
#define gMicrogameSpeeds target_020b7d28
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
// Runs the actions of one object's rule once its conditions are met.
//
// Each rule has up to six decoded actions (see
// DecodeMicrogameRulesAndInitializeObjects). This dispatcher moves objects,
// flips their switches, changes animations, ends the microgame as a loss,
// queues sounds and triggers screen effects.

#include "wwdiy/microgame.h"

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

extern "C" {
int RandomRangeInclusive_01ff80b4(RandomState *, int, int), _s32_div_f(int, int),
    target_0208f860(int, int), ComputeObjectVectorLength(int, int);
void target_01ffd5a8(MicrogameRuntime *, int, int, int, int, int, int, int),
    target_01ffd420(MicrogameRuntime *, int, int),
    target_01ffd948(MicrogameRuntime *, int);
extern int gMicrogameSpeeds[];
extern short FX_SinCosTable_[][2];
}
#define RandomRange RandomRangeInclusive_01ff80b4            // (random, low, high), inclusive
#define Divide _s32_div_f                 // CodeWarrior signed division
#define FX_Atan2 target_0208f860               // NitroSDK: atan2(y, x) in 4.12 radians
#define VectorLength ComputeObjectVectorLength
#define PlaceMicrogameObjectInRegion target_01ffd5a8
#define UpdateAttachedObjectPositions target_01ffd420
#define StartMicrogameBoundedMotion target_01ffd948
#define SpeedTable gMicrogameSpeeds             // pixels per frame (4.12) by speed setting
#define FX_SinCosTable FX_SinCosTable_         // NitroSDK: {sin, cos} per 1/4096 turn

#define FX_PI 0x3243                           // pi in 4.12 fixed point

// Converts a 20.12 fixed-point position to whole pixels.
inline int wholePixels(int fixed) {
  return (fixed + 0x10000000) / 4096 - 65536;
}

// Radians (4.12) to a 16-bit angle.
inline int angleFromRadians(int radians) {
  return Divide(radians << 15, FX_PI);
}

// Draft, not matching yet. Runs the actions of rule `ruleIndex` of object
// `objectId`, in order; see the head of this file.
extern "C" void ExecuteMicrogameRuleActions(u8 *bytes,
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
      if (object->motion == MOTION_LOCKED)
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
            direction = RandomRange(&runtime->random, 0, 7);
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
        object->motion = MOTION_TRAVELLING;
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
        object->motion = MOTION_STILL;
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
          object->motion = MOTION_ATTACHED;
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
        object->motion = MOTION_STILL;
        other->motion = MOTION_STILL;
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
        object->motion = MOTION_WANDERING;
        for (int i = 0; i < 6; ++i)
          object->movementArgs[i] = args[i];
        object->speed = args[6];
        StartMicrogameBoundedMotion(runtime, objectId);
        break;
      case FollowObject: {
        object->motion = MOTION_FOLLOWING;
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
        object->motion = MOTION_STILL;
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
        runtime->lostThisTick = 1;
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
        runtime->display->effect(action->mode, runtime->tempo);
        break;
      case 2:
        if (!runtime->onceEffectPlayed) {
          runtime->display->effect(action->mode, runtime->tempo);
          runtime->onceEffectPlayed = 1;
        }
        break;
      case 3:
        runtime->display->effect(action->mode, runtime->tempo);
        runtime->frozen = 1;
        break;
      }
      break;
    }
  } while (++slot < 6);
}
