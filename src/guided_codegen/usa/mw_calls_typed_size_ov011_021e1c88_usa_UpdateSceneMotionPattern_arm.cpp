/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveLoneTarget ov011_021e1c88_usa_UpdateSceneMotionPattern
#define gRandom target_01ffe200
#define FX_SinCosTable_ target_020ba9c0
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
extern unsigned char gRandom[];
extern short FX_SinCosTable_[];
int RandomRangeInclusive_01ff80b4(unsigned char *, int, int);
}

#define FULL_TURN 0x10000

/* Moves the lone target i while it stays (not freed yet) by its motion
 * (StaffRoll.lone): bouncing off the area's edges, wandering with a
 * random turn (reversing at an edge) or jumping to a random place every
 * STAFF_LONE_JUMP_FRAMES until the last STAFF_LEAVE_WARNING frames. The
 * area's top keeps the creature, which is drawn above the name, on the
 * screen. The name's rest position follows. */
extern "C" void MoveLoneTarget(StaffRoll *scene, int i) {
  StaffTarget *target = &scene->targets[i];
  int top = STAFF_LONE_TOP - gStaffCreatureOffsets[target->kind];
  if (target->kind == STAFF_KIND_GUARDED)
    top += 32;
  switch (scene->lone.motion) {
  case STAFF_LONE_STILL:
  case 5: /* not set by the matched code */
  default:
    break;
  case STAFF_LONE_BOUNCE:
  case STAFF_LONE_BOUNCE_ANGLE:
    scene->lone.x += scene->lone.vx;
    if (scene->lone.x < STAFF_FX(STAFF_LONE_LEFT)) {
      scene->lone.x = STAFF_FX(STAFF_LONE_LEFT);
      scene->lone.vx *= -1;
    }
    if (scene->lone.x > STAFF_FX(STAFF_LONE_RIGHT)) {
      scene->lone.x = STAFF_FX(STAFF_LONE_RIGHT);
      scene->lone.vx *= -1;
    }
    scene->lone.y += scene->lone.vy;
    if (scene->lone.y < STAFF_FX(top)) {
      scene->lone.y = STAFF_FX(top);
      scene->lone.vy *= -1;
    }
    if (scene->lone.y > STAFF_FX(STAFF_LONE_BOTTOM)) {
      scene->lone.y = STAFF_FX(STAFF_LONE_BOTTOM);
      scene->lone.vy *= -1;
    }
    break;
  case STAFF_LONE_WANDER: {
    scene->lone.turn += RandomRangeInclusive_01ff80b4(gRandom, -128, 128);
    scene->lone.angle += scene->lone.turn;
    while (scene->lone.angle > FULL_TURN - 1)
      scene->lone.angle -= FULL_TURN;
    while (scene->lone.angle < 0)
      scene->lone.angle += FULL_TURN;
    int bounced = 0;
    /* FX_SinCosTable_ holds sine, cosine pairs */
    scene->lone.x += 2 * FX_SinCosTable_[(scene->lone.angle >> 4) * 2 + 1];
    if (scene->lone.x < STAFF_FX(STAFF_LONE_LEFT)) {
      scene->lone.x = STAFF_FX(STAFF_LONE_LEFT);
      bounced = 1;
    }
    if (scene->lone.x > STAFF_FX(STAFF_LONE_RIGHT)) {
      scene->lone.x = STAFF_FX(STAFF_LONE_RIGHT);
      bounced = 1;
    }
    scene->lone.y += 2 * FX_SinCosTable_[(scene->lone.angle >> 4) * 2];
    if (scene->lone.y < STAFF_FX(top)) {
      scene->lone.y = STAFF_FX(top);
      bounced = 1;
    }
    if (scene->lone.y > STAFF_FX(STAFF_LONE_BOTTOM)) {
      scene->lone.y = STAFF_FX(STAFF_LONE_BOTTOM);
      bounced = 1;
    }
    if (bounced) {
      scene->lone.angle += FULL_TURN / 2;
      scene->lone.turn *= -1;
    }
    break;
  }
  case STAFF_LONE_JUMP:
    if (target->timer < target->stayFrames - STAFF_LEAVE_WARNING &&
        target->timer % STAFF_LONE_JUMP_FRAMES == 0) {
      int x = RandomRangeInclusive_01ff80b4(gRandom, STAFF_LONE_LEFT, STAFF_LONE_RIGHT);
      int y = RandomRangeInclusive_01ff80b4(gRandom, top, STAFF_LONE_BOTTOM);
      scene->lone.x = STAFF_FX(x);
      scene->lone.y = STAFF_FX(y);
    }
    break;
  }
  target->x = scene->lone.x >> 12;
  target->y = scene->lone.y >> 12;
  target->restX = target->x;
  target->restY = target->y;
}
