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
int RandomRangeInclusive_01ff80b4(RandomState *, int low, int high);  // inclusive
int _s32_div_f(int, int);
int FX_Atan2(int y, int x);  // NitroSDK: in 4.12 radians
int ComputeObjectVectorLength(int, int);
void PlaceMicrogameObjectInRegion(MicrogameRuntime *, int, int, int, int, int, int, int);
void UpdateAttachedObjectPositions(MicrogameRuntime *, int, int);
void StartMicrogameBoundedMotion(MicrogameRuntime *, int);
extern int gMicrogameSpeeds[];       // pixels per frame (4.12) by speed setting
extern short FX_SinCosTable_[][2];   // NitroSDK: {sin, cos} per 1/4096 turn
}

#define FX_PI 0x3243  // pi in 4.12 fixed point

// Converts a 20.12 fixed-point position to whole pixels.
static inline int wholePixels(int fixed) {
  return (fixed + 0x10000000) / 4096 - 65536;
}

// Radians (4.12) to a 16-bit angle.
static inline int angleFromRadians(int radians) {
  return _s32_div_f(radians << 15, FX_PI);
}

#pragma always_inline on
#define OBJECT runtime->objects[objectId]

// Heads an object for the one it follows, at the distance it should keep.
static inline void StartFollowing(MicrogameRuntime *runtime, int objectId) {
  MicrogameObject *object = &runtime->objects[objectId];
  MicrogameObject *parent = &runtime->objects[object->parent];
  int speed = gMicrogameSpeeds[object->speed];
  object->angle = angleFromRadians(FX_Atan2(parent->y + object->offsetY - object->y,
                                            parent->x + object->offsetX - object->x));
  object->velocityX = speed * FX_SinCosTable_[object->angle >> 4][1] / 4096;
  object->velocityY = speed * FX_SinCosTable_[object->angle >> 4][0] / 4096;
}

// Runs the actions of rule `ruleIndex` of object `objectId`, in order; see the
// head of this file.
extern "C" void ExecuteMicrogameRuleActions(MicrogameRuntime *runtime, int objectId,
                                            int ruleIndex) {
  for (int slot = 0; slot < 6; ++slot) {
    RuleAction *action = &runtime->actions[objectId][ruleIndex][slot];
    switch (action->kind) {
    case 0:
      break;
    case MoveObject:
      if (OBJECT.motion == MOTION_LOCKED)
        break;
      switch (action->mode) {
      case Travel: {
        // Optionally jump to a start point first.
        switch (action->args[0]) {
        case 0:
          break;
        case 1: {
          int x = action->args[3], y = action->args[4];
          switch (action->args[1]) {
          case 0:  // absolute
            OBJECT.x = x << 12;
            OBJECT.y = y << 12;
            break;
          case 1: {  // relative to another object, offsets around (96, 64)
            int parentId = action->args[2];
            // Retail range-checks this object's id, not the parent's.
            if (objectId >= 0 && objectId < 15) {
              OBJECT.x = runtime->objects[parentId].x + ((x - 96) << 12);
              OBJECT.y = runtime->objects[parentId].y + ((y - 64) << 12);
            }
          } break;
          }
        } break;
        }
        // Pick the target: a compass direction (0 = up, clockwise to 7 =
        // up-left), a random direction, or a point.
        OBJECT.targetX = wholePixels(OBJECT.x);
        OBJECT.targetY = wholePixels(OBJECT.y);
        switch (action->args[5]) {
        case 0:
        case 1: {
          int direction = action->args[8];
          if (action->args[5] == 1)
            direction = RandomRangeInclusive_01ff80b4(&runtime->random, 0, 7);
          // A target 4096 pixels away stands in for "keep going".
          switch (direction) {
          case 1:
          case 2:
          case 3:
            OBJECT.targetX = wholePixels(OBJECT.x) + 4096;
            break;
          case 5:
          case 6:
          case 7:
            OBJECT.targetX = wholePixels(OBJECT.x) - 4096;
            break;
          }
          switch (direction) {
          case 3:
          case 4:
          case 5:
            OBJECT.targetY = wholePixels(OBJECT.y) + 4096;
            break;
          case 0:
          case 1:
          case 7:
            OBJECT.targetY = wholePixels(OBJECT.y) - 4096;
            break;
          }
          OBJECT.angle = direction * 8192 - 0x4000;
          break;
        }
        case 2:
          OBJECT.targetX = action->args[6];
          OBJECT.targetY = action->args[7];
          OBJECT.angle = angleFromRadians(FX_Atan2(OBJECT.targetY - wholePixels(OBJECT.y),
                                                   OBJECT.targetX - wholePixels(OBJECT.x)));
          break;
        }
        OBJECT.motion = MOTION_TRAVELLING;
        OBJECT.speed = action->args[9];
        int dx = OBJECT.targetX - wholePixels(OBJECT.x);
        int dy = OBJECT.targetY - wholePixels(OBJECT.y);
        int length = ComputeObjectVectorLength(dx, dy);
        int speed = gMicrogameSpeeds[OBJECT.speed];
        OBJECT.velocityX = _s32_div_f(dx * speed, length);
        OBJECT.velocityY = _s32_div_f(dy * speed, length);
        break;
      }
      case Place: {
        int x = action->args[4], y = action->args[5];
        int x2 = action->args[6], y2 = action->args[7];
        OBJECT.motion = MOTION_STILL;
        switch (action->args[0]) {
        case 0:
          switch (action->args[1]) {
          case 0:  // a fixed point
            OBJECT.x = x << 12;
            OBJECT.y = y << 12;
            break;
          case 1:  // a random spot inside (x, y)-(x2, y2)
            switch (action->args[2]) {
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
          int parentId = action->args[3];
          OBJECT.motion = MOTION_ATTACHED;
          OBJECT.parent = parentId;
          OBJECT.offsetX = (action->args[4] - 96) << 12;
          OBJECT.offsetY = (action->args[5] - 64) << 12;
          OBJECT.x = runtime->objects[parentId].x + OBJECT.offsetX;
          OBJECT.y = runtime->objects[parentId].y + OBJECT.offsetY;
          UpdateAttachedObjectPositions(runtime, objectId, 0);
          break;
        }
        }
        OBJECT.velocityX = 0;
        OBJECT.velocityY = 0;
        break;
      }
      case SwapPositions: {
        int otherId = action->args[0];
        OBJECT.motion = MOTION_STILL;
        runtime->objects[otherId].motion = MOTION_STILL;
        int x = OBJECT.x, y = OBJECT.y;
        OBJECT.x = runtime->objects[otherId].x;
        OBJECT.y = runtime->objects[otherId].y;
        runtime->objects[otherId].x = x;
        runtime->objects[otherId].y = y;
        OBJECT.velocityX = 0;
        OBJECT.velocityY = 0;
        runtime->objects[otherId].velocityX = 0;
        runtime->objects[otherId].velocityY = 0;
        break;
      }
      case MoveInArea:
        OBJECT.motion = MOTION_WANDERING;
        OBJECT.movementArgs[0] = action->args[0];
        OBJECT.movementArgs[1] = action->args[1];
        OBJECT.movementArgs[2] = action->args[2];
        OBJECT.movementArgs[3] = action->args[3];
        OBJECT.movementArgs[4] = action->args[4];
        OBJECT.movementArgs[5] = action->args[5];
        OBJECT.speed = action->args[6];
        StartMicrogameBoundedMotion(runtime, objectId);
        break;
      case FollowObject:
        OBJECT.motion = MOTION_FOLLOWING;
        OBJECT.parent = action->args[0];
        OBJECT.offsetX = (action->args[1] - 96) << 12;
        OBJECT.offsetY = (action->args[2] - 64) << 12;
        OBJECT.speed = action->args[3];
        StartFollowing(runtime, objectId);
        break;
      case Stop:
        OBJECT.motion = MOTION_STILL;
        OBJECT.velocityX = 0;
        OBJECT.velocityY = 0;
        break;
      }
      break;
    case SetObjectSwitch:
      switch (action->mode) {
      case 1:
        OBJECT.switchOn = 0;
        break;
      case 0:
        OBJECT.switchOn = 1;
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
        OBJECT.playback = 0;
        OBJECT.animationFlag = 0;
        OBJECT.animationEnded = 0;
        break;
      case 0:  // play an art from its first frame
        OBJECT.frame = 0;
        OBJECT.elapsed = 0;
        OBJECT.art = action->args[0];
        OBJECT.playback = action->args[1];
        OBJECT.rate = action->args[2];
        OBJECT.animationFlag = 0;
        OBJECT.animationEnded = 0;
        break;
      }
      break;
    case QueueSound: {
      // Sound number = bank (mode) * 8 + entry, clamped to 0-63, queued with
      // the object's x position.
      int sound = action->args[0] + action->mode * 8;
      if (sound < 0)
        sound = 0;
      if (sound > 63)
        sound = 63;
      int x = wholePixels(OBJECT.x);
      int index = runtime->sounds.count++ % 8;
      runtime->sounds.soundIds[index] = sound;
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
  }
}
