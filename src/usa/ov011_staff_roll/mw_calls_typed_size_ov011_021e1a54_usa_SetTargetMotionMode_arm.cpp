/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLoneTargetMotion ov011_021e1a54_usa_SetTargetMotionMode
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
extern unsigned char gRandom[];
extern const short FX_SinCosTable_[];
int RandomRangeInclusive_01ff80b4(unsigned char *, int, int);
}

/* Starts the lone target i moving once it has come in: still in the first
 * three sections, bouncing along one axis until section 13, then
 * bouncing or jumping at random; a guarded creature stays still (and
 * marks the section as guarded). The motion starts at the target's
 * position. STAFF_LONE_BOUNCE_ANGLE and STAFF_LONE_WANDER are set up here
 * but never chosen. */
extern "C" void StartLoneTargetMotion(StaffRoll *scene, int i) {
  StaffTarget *target = &scene->targets[i];
  int section = scene->section;
  if (section < 3)
    scene->lone.motion = STAFF_LONE_STILL;
  else if (section < 13)
    scene->lone.motion = STAFF_LONE_BOUNCE;
  else
    scene->lone.motion = RandomRangeInclusive_01ff80b4(gRandom, STAFF_LONE_BOUNCE, STAFF_LONE_JUMP);
  if (target->kind == STAFF_KIND_GUARDED) {
    scene->lone.motion = STAFF_LONE_STILL;
    scene->guardedSection = 1;
  }
  switch (scene->lone.motion) {
  case STAFF_LONE_STILL:
    scene->lone.x = target->x << 12;
    scene->lone.y = target->y << 12;
    scene->lone.vx = 0;
    scene->lone.vy = 0;
    break;
  case STAFF_LONE_BOUNCE:
    scene->lone.x = target->x << 12;
    scene->lone.y = target->y << 12;
    scene->lone.vx = 0;
    scene->lone.vy = 0;
    switch (RandomRangeInclusive_01ff80b4(gRandom, 0, 3)) {
    case 0:
      scene->lone.vx = STAFF_LONE_SPEED;
      break;
    case 1:
      scene->lone.vx = -STAFF_LONE_SPEED;
      break;
    case 2:
      scene->lone.vy = STAFF_LONE_SPEED;
      break;
    default:
      scene->lone.vy = -STAFF_LONE_SPEED;
      break;
    }
    break;
  case STAFF_LONE_BOUNCE_ANGLE: {
    scene->lone.x = target->x << 12;
    scene->lone.y = target->y << 12;
    int angle = RandomRangeInclusive_01ff80b4(gRandom, 0, 0xFFFF);
    int index = (angle >> 4) * 2; /* FX_SinCosTable_: sine, cosine pairs */
    scene->lone.vx = FX_SinCosTable_[index + 1] * 3;
    scene->lone.vy = FX_SinCosTable_[index] * 3;
    break;
  }
  case STAFF_LONE_WANDER:
    scene->lone.x = target->x << 12;
    scene->lone.y = target->y << 12;
    scene->lone.angle = RandomRangeInclusive_01ff80b4(gRandom, 0, 0xFFFF);
    scene->lone.turn = RandomRangeInclusive_01ff80b4(gRandom, -128, 128);
    break;
  case STAFF_LONE_JUMP:
    scene->lone.x = target->x << 12;
    scene->lone.y = target->y << 12;
    break;
  }
}
