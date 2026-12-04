enum ActionKind {
  MoveObject = 1,
  SetObjectSwitch,
  LoseMicrogame,
  SetAnimation,
  QueueSound,
  PlayEffect
};
enum MoveMode {
  Travel = 0,
  Stop,
  Place,
  SwapPositions,
  MoveInArea,
  FollowObject
};
typedef unsigned char u8;
struct Object {
  u8 active, tapped, reservedByte, switchOn, previousSwitch, animationFlag,
      animationEnded, pad;
  int x, y, offsetX, offsetY, motion, speed, parent, targetX, targetY,
      movementArgs[6];
  unsigned short angle, pad2;
  int velocityX, velocityY;
  char reserved[4];
  int animation, playback, rate, frame, elapsed;
};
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
struct Action {
  int kind, mode, args[10];
};
extern "C" {
int target_01ff80b4(u8 *, int, int), target_020b3f68(int, int),
    target_0208f860(int, int), target_01ff909c(int, int);
void target_01ffd5a8(u8 *, int, int, int, int, int, int, int),
    target_01ffd420(u8 *, int, int), target_01ffd948(u8 *, int);
extern int target_020b7d28[];
extern short target_020ba9c0[][2];
}
inline int wholePixels(int fixed) {
  return (fixed + 0x10000000) / 4096 - 65536;
}
inline Object *objectAt(u8 *runtime, int index) {
  return (Object *)(runtime + 0x50 + index * 0x2a14);
}
// Both views address the same object. The runtime header precedes object zero.
struct ObjectSlot {
  u8 prefix[0x50];
  Object state;
};

struct SoundQueue {
  int count, soundIds[8], x[8];
};

extern "C" void itcm_01ffb8ac_usa_ExecuteMicrogameRuleActions(u8 *runtime,
                                                              int objectId,
                                                              int ruleIndex) {
  Object *object;
  ObjectSlot *slotBase;
  Action *actions;
  int slot;
  Action *action;
  u8 *objects = runtime + 0x50;
  slotBase = (ObjectSlot *)(runtime + objectId * 0x2a14);
  object = (Object *)(objects + objectId * 0x2a14);
  actions =
      (Action *)(runtime + 0x2bb84 + objectId * 0x6c0 + ruleIndex * 0x120);
  slot = 0;
  do {
    action = &actions[slot];
    int *args = action->args;
    switch (action->kind) {
    case MoveObject:
      if (slotBase->state.motion == 5)
        break;
      switch (action->mode) {
      case Travel: {
        switch (args[0]) {
        case 0:
          break;
        case 1: {
          int x = args[3], y = args[4];
          switch (args[1]) {
          case 0:
            slotBase->state.x = x << 12;
            slotBase->state.y = y << 12;
            break;
          case 1: {
            int parentId = args[2];
            if (objectId >= 0 && objectId < 15) {
              Object *parent =
                  &((ObjectSlot *)(runtime + parentId * 0x2a14))->state;
              slotBase->state.x = parent->x + ((x - 96) << 12);
              slotBase->state.y = parent->y + ((y - 64) << 12);
            }
          } break;
          }
          break;
        }
        }
        slotBase->state.targetX = wholePixels(slotBase->state.x);
        slotBase->state.targetY = wholePixels(slotBase->state.y);
        switch (args[5]) {
        case 0:
        case 1: {
          int direction = args[8];
          if (args[5] == 1)
            direction = target_01ff80b4(runtime + 0x2779c, 0, 7);
          switch (direction) {
          case 1:
          case 2:
          case 3:
            slotBase->state.targetX = wholePixels(slotBase->state.x) + 4096;
            break;
          case 5:
          case 6:
          case 7:
            slotBase->state.targetX = wholePixels(slotBase->state.x) - 4096;
            break;
          }
          switch (direction) {
          case 3:
          case 4:
          case 5:
            slotBase->state.targetY = wholePixels(slotBase->state.y) + 4096;
            break;
          case 0:
          case 1:
          case 7:
            slotBase->state.targetY = wholePixels(slotBase->state.y) - 4096;
            break;
          }
          slotBase->state.angle = (direction << 13) - 0x4000;
          break;
        }
        case 2:
          slotBase->state.targetX = args[6];
          slotBase->state.targetY = args[7];
          slotBase->state.angle = target_020b3f68(
              target_0208f860(
                  slotBase->state.targetY - wholePixels(slotBase->state.y),
                  slotBase->state.targetX - wholePixels(slotBase->state.x))
                  << 15,
              0x3243);
          break;
        }
        slotBase->state.motion = 2;
        slotBase->state.speed = args[9];
        int dx = slotBase->state.targetX - wholePixels(slotBase->state.x),
            dy = slotBase->state.targetY - wholePixels(slotBase->state.y);
        int length = target_01ff909c(dx, dy),
            speed = target_020b7d28[slotBase->state.speed];
        slotBase->state.velocityX = target_020b3f68(dx * speed, length);
        slotBase->state.velocityY = target_020b3f68(dy * speed, length);
        break;
      }
      case Place: {
        int x = args[4], y = args[5], x2 = args[6], y2 = args[7];
        slotBase->state.motion = 0;
        switch (args[0]) {
        case 0:
          switch (args[1]) {
          case 0:
            slotBase->state.x = x << 12;
            slotBase->state.y = y << 12;
            break;
          case 1:
            switch (args[2]) {
            case 0:
              target_01ffd5a8(runtime, objectId, x, y, x2, y2, 1, 8);
              break;
            case 1:
              target_01ffd5a8(runtime, objectId, x, y, x2, y2, 0, 8);
              break;
            }
            break;
          }
          break;
        case 1: {
          int parentId = args[3];
          slotBase->state.motion = 1;
          slotBase->state.parent = parentId;
        }
          {
            Object *parent = objectAt(runtime, slotBase->state.parent);
            slotBase->state.offsetX = (args[4] - 96) << 12;
            slotBase->state.offsetY = (args[5] - 64) << 12;
            slotBase->state.x = parent->x + slotBase->state.offsetX;
            slotBase->state.y = parent->y + slotBase->state.offsetY;
          }
          target_01ffd420(runtime, objectId, 0);
          break;
        }
        slotBase->state.velocityX = 0;
        slotBase->state.velocityY = 0;
        break;
      }
      case SwapPositions: {
        Object *other = &((ObjectSlot *)(runtime + args[0] * 0x2a14))->state;
        slotBase->state.motion = 0;
        other->motion = 0;
        int x = slotBase->state.x, y = slotBase->state.y;
        slotBase->state.x = other->x;
        slotBase->state.y = other->y;
        other->x = x;
        other->y = y;
        slotBase->state.velocityX = 0;
        slotBase->state.velocityY = 0;
        other->velocityX = 0;
        other->velocityY = 0;
        break;
      }
      case MoveInArea:
        slotBase->state.motion = 3;
        slotBase->state.movementArgs[0] = args[0];
        slotBase->state.movementArgs[1] = args[1];
        slotBase->state.movementArgs[2] = args[2];
        slotBase->state.movementArgs[3] = args[3];
        slotBase->state.movementArgs[4] = args[4];
        slotBase->state.movementArgs[5] = args[5];
        slotBase->state.speed = args[6];
        target_01ffd948(runtime, objectId);
        break;
      case FollowObject: {
        slotBase->state.motion = 4;
        slotBase->state.parent = args[0];
        slotBase->state.offsetX = (args[1] - 96) << 12;
        slotBase->state.offsetY = (args[2] - 64) << 12;
        slotBase->state.speed = args[3];
        Object *parent = (Object *)(objects + object->parent * 0x2a14);
        int speed = target_020b7d28[object->speed];
        object->angle = target_020b3f68(
            target_0208f860(parent->y + object->offsetY - object->y,
                            parent->x + object->offsetX - object->x)
                << 15,
            0x3243);
        object->velocityX =
            speed * target_020ba9c0[object->angle >> 4][1] / 4096;
        object->velocityY =
            speed * target_020ba9c0[object->angle >> 4][0] / 4096;
        break;
      }
      case Stop:
        slotBase->state.motion = 0;
        slotBase->state.velocityX = 0;
        slotBase->state.velocityY = 0;
        break;
      }
      break;
    case SetObjectSwitch:
      switch (action->mode) {
      case 1:
        slotBase->state.switchOn = 0;
        break;
      case 0:
        slotBase->state.switchOn = 1;
        break;
      }
      break;
    case LoseMicrogame:
      if (!runtime[0x40] && !runtime[0x41]) {
        runtime[0x41] = 1;
        runtime[0x43] = 1;
      }
      break;
    case SetAnimation:
      switch (action->mode) {
      case 1:
        slotBase->state.playback = 0;
        slotBase->state.animationFlag = 0;
        slotBase->state.animationEnded = 0;
        break;
      case 0:
        slotBase->state.frame = 0;
        slotBase->state.elapsed = 0;
        slotBase->state.animation = args[0];
        slotBase->state.playback = args[1];
        slotBase->state.rate = args[2];
        slotBase->state.animationFlag = 0;
        slotBase->state.animationEnded = 0;
        break;
      }
      break;
    // Eight sound events fit in the queue. The count continues across
    // wraparound.
    case QueueSound: {
      int event = args[0] + action->mode * 8;
      int x = wholePixels(slotBase->state.x);
      int count = *(int *)(runtime + 0x277c0);
      int index = count % 8;
      if (event < 0)
        event = 0;
      if (event > 63)
        event = 63;
      ++((SoundQueue *)(runtime + 0x277c0))->count;
      *(int *)(runtime + index * 4 + 0x277c4) = event;
      *(int *)(runtime + index * 4 + 0x277e4) = x;
      break;
    }
    case PlayEffect:
      switch (action->mode) {
      case 0:
      case 1:
        (*(Display **)(runtime + 4))
            ->effect(action->mode, *(int *)(runtime + 0x3c));
        break;
      case 2:
        if (!runtime[0x29]) {
          (*(Display **)(runtime + 4))
              ->effect(action->mode, *(int *)(runtime + 0x3c));
          runtime[0x29] = 1;
        }
        break;
      case 3:
        (*(Display **)(runtime + 4))
            ->effect(action->mode, *(int *)(runtime + 0x3c));
        runtime[0x27] = 1;
        break;
      }
      break;
    }
  } while (++slot < 6);
}