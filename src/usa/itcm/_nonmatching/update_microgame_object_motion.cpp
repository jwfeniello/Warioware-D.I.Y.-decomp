// Draft: not byte-matched yet. Only the order of 16 instructions differs, all
// of them in the block that sets up the wandering case (edges, angle, speed,
// flags). hitX and hitY have to be bools.
#include "wwdiy/microgame_engine.h"
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
int ComputeObjectVectorLength(int dx, int dy);
int _s32_div_f(int num, int den);
int GetObjectSize(u8 *game, int idx);
int IsObjectSlotUsed(u8 *game, int idx);
int TestMicrogameObjectOverlap(MicrogameObject *a, u8 *game, MicrogameObject *b, int d);
int NextMicrogameRandomValue(RandomState *rng);
int RandomRangeInclusive_01ff80b4(RandomState *rng, int lo, int hi);
int FX_Atan2(int y, int x);
int FindMicrogameObjectContact(MicrogameRuntime *runtime, int idx, int *out);
int abs(int v);
int WaitSqrtResult(void);

extern s32 gMicrogameSpeeds[];   // 20.12 pixels per tick, by speed setting
extern s32 gRoamTurnRange[];     // widest turn per 20.12 pixel of speed: wiggle, insect
extern s16 FX_SinCosTable_[];    // {sin, cos} per 1/4096 turn
}

#define PI_FX 0x3243  // pi in 4.12
#define RNG (&runtime->random)
#define FIXED_TO_INT(v) ((v) / 4096)
// The direction of (x, y) as an angle, 0x10000 to a turn.
#define ANGLE(y, x) ((u16)_s32_div_f(FX_Atan2((y), (x)) << 15, PI_FX))

// Velocity `spd` in the direction of o->angle.
#define SET_VEL(spd)                                                              \
    o->velocityX = (spd) * FX_SinCosTable_[(o->angle >> 4) * 2 + 1] / 4096;       \
    o->velocityY = (spd) * FX_SinCosTable_[(o->angle >> 4) * 2] / 4096

// Records that this object and object n hit each other (contact conditions).
#define SET_HIT(n)                                                                \
    o->hitFlags = (u16)(1 << (n));                                                \
    runtime->objects[n].hitFlags = (u16)(1 << idx)

// Upward speed that rises t pixels against the gravity of spd / 16 a tick:
// sqrt(2 * gravity * t), from the DS square root unit.
#define JUMP(t)                                                                   \
    *(volatile u16 *)0x040002b0 = 0;            /* SQRTCNT: 32-bit */             \
    *(volatile u32 *)0x040002b8 = (u32)((t) * spd) >> 3;  /* SQRT_PARAM */        \
    o->velocityY = (-WaitSqrtResult() << 6) - 1

#pragma always_inline on
static inline int WholePixels(int fixed) { return MICROGAME_WHOLE_PIXELS(fixed); }
static inline MicrogameObject *ObjectAt(MicrogameRuntime *runtime, int idx) { return &runtime->objects[idx]; }
static inline int GetObjectX(const MicrogameRuntime *runtime, int idx) { return runtime->objects[idx].x; }
static inline int GetObjectY(const MicrogameRuntime *runtime, int idx) { return runtime->objects[idx].y; }
static inline int GetObjectMotion(const MicrogameRuntime *runtime, int idx) { return runtime->objects[idx].motion; }
// How far the middle of the contact area is from the object's position.
static inline int ContactOffsetX(MicrogameObject *o) { return (o->contactLeft[o->art] - o->contactRight[o->art]) / 2; }
static inline int ContactOffsetY(MicrogameObject *o) { return (o->contactTop[o->art] - o->contactBottom[o->art]) / 2; }
#define OBJECT runtime->objects[idx]

// One tick of an object's motion: sets its velocity from what it is doing
// (MicrogameObject.motion). ApplyMicrogameObjectVelocity then moves it.
extern "C" void UpdateMicrogameObjectMotion(MicrogameRuntime *runtime, int idx)
{
    MicrogameObject *o = ObjectAt(runtime, idx);

    if (!OBJECT.active)
        return;
    switch (GetObjectMotion(runtime, idx)) {
    case MOTION_TRAVELLING:
    case MOTION_LOCKED: {  // towards the target, stopping on it
        int dx = OBJECT.targetX - WholePixels(GetObjectX(runtime, idx));
        int dy = OBJECT.targetY - WholePixels(GetObjectY(runtime, idx));
        int length = ComputeObjectVectorLength(dx, dy);
        int speed = gMicrogameSpeeds[OBJECT.speed];
        if (speed >= length << 12) {
            OBJECT.velocityX = 0;
            OBJECT.velocityY = 0;
            OBJECT.x = OBJECT.targetX << 12;
            OBJECT.y = OBJECT.targetY << 12;
            OBJECT.motion = MOTION_STILL;
        } else {
            OBJECT.velocityX = _s32_div_f(dx * speed, length);
            OBJECT.velocityY = _s32_div_f(dy * speed, length);
        }
        break;
    }
    case MOTION_STILL:
        OBJECT.velocityX = 0;
        OBJECT.velocityY = 0;
        break;
    case MOTION_WANDERING: {  // roaming inside the area
        int half = MICROGAME_ART_SIZE(GetObjectSize(runtime->game, idx)) / 2;
        // The area for the object's centre: shrunk by half the art, less its
        // empty margins. xhi < xlo when the art is larger than the area.
        int xlo = o->movementArgs[MOVE_AREA_LEFT] + half - o->contactLeft[o->art];
        int xhi = o->movementArgs[MOVE_AREA_RIGHT] - half + o->contactRight[o->art] + 1;
        int ylo = o->movementArgs[MOVE_AREA_TOP] + half - o->contactTop[o->art];
        int yhi = o->movementArgs[MOVE_AREA_BOTTOM] - half + o->contactBottom[o->art] + 1;
        u16 oldAng = o->angle;
        int spd = gMicrogameSpeeds[o->speed];
        bool ignoreOthers = o->movementArgs[MOVE_AVOID_OVERLAP] == 0;
        int x = o->x;
        int y = o->y;
        bool outside = (x < (xlo << 12) || x > (xhi << 12) || y < (ylo << 12) || y > (yhi << 12));
        u16 away = 0;  // the direction away from the objects it overlaps

        if (!ignoreOthers) {
            int sumX = 0;
            int sumY = 0;
            int j;
            for (j = 0; j < MICROGAME_OBJECTS; j++) {
                if (idx == j)
                    continue;
                if (!IsObjectSlotUsed(runtime->game, j))
                    continue;
                MicrogameObject *p = ObjectAt(runtime, j);
                if (p->x == OFF_SCREEN || p->y == OFF_SCREEN)
                    continue;
                if (!TestMicrogameObjectOverlap(o, runtime->game, p, 0))
                    continue;
                int ddx = WholePixels(o->x) + ContactOffsetX(o) - (WholePixels(p->x) + ContactOffsetX(p));
                int ddy = WholePixels(o->y) + ContactOffsetY(o) - (WholePixels(p->y) + ContactOffsetY(p));
                if (ddx != 0 || ddy != 0) {
                    sumX += ddx;
                    sumY += ddy;
                } else {
                    sumX += 0xfff - (NextMicrogameRandomValue(RNG) & 0x1fff);
                    sumY += 0xfff - (NextMicrogameRandomValue(RNG) & 0x1fff);
                }
            }
            away = ANGLE(sumY, sumX);
        }

        switch (o->movementArgs[MOVE_ROAM_STYLE]) {
            int middle;  // of the area, for bouncing
        case ROAM_WIGGLE:
        case ROAM_INSECT:
            if (outside) {
                // Turn halfway towards a random spot of the area.
                int rx, ry, a;
                if (xlo <= xhi)
                    rx = RandomRangeInclusive_01ff80b4(RNG, xlo, xhi);
                else
                    rx = RandomRangeInclusive_01ff80b4(RNG, xhi, xlo);
                if (ylo <= yhi)
                    ry = RandomRangeInclusive_01ff80b4(RNG, ylo, yhi);
                else
                    ry = RandomRangeInclusive_01ff80b4(RNG, yhi, ylo);
                a = ANGLE(ry - FIXED_TO_INT(y), rx - FIXED_TO_INT(x));
                o->angle = (u16)(oldAng + (s16)(a - oldAng) / 2);
            } else {
                // Turn at random; when that would touch an object, try up to
                // three wider turns and then head away from it.
                int range = spd * gRoamTurnRange[o->movementArgs[MOVE_ROAM_STYLE]] / 4096;
                int k;
                for (k = 0; k < 4; k++) {
                    o->angle = (u16)(oldAng + (u16)RandomRangeInclusive_01ff80b4(RNG, -range, range));
                    if (ignoreOthers)
                        break;
                    if (!FindMicrogameObjectContact(runtime, idx, 0))
                        break;
                    range = 0x4000;
                    if (k == 3) {
                        int h = o->angle;
                        o->angle = (u16)(h + (s16)(away - h) / 2);
                    }
                }
            }
            SET_VEL(spd);
            break;

        case ROAM_REFLECT: {
            // hitX, hitY: the area is too small for the art on that axis and
            // the object is on its centre line, where it stays.
            bool hitX = false;
            bool hitY = false;
            int hitIdx = 0;
            int cx = ((xlo + xhi) / 2) << 12;
            int cy = ((ylo + yhi) / 2) << 12;
            int nx = x + spd * FX_SinCosTable_[(o->angle >> 4) * 2 + 1] / 4096;
            int ny = y + spd * FX_SinCosTable_[(o->angle >> 4) * 2] / 4096;

            if (xhi <= xlo) {
                if ((x < cx && o->angle >= 0x4000 && o->angle <= 0xc000) ||
                    (x > cx && (o->angle <= 0x4000 || o->angle >= 0xc000)))
                o->angle = (u16)(-0x8000 - o->angle);
                if ((x >= cx - 0x1000 && x <= cx + 0x1000) ||
                    (x <= cx && nx >= cx) || (x >= cx && nx <= cx))
                hitX = true;
            }
            if (yhi <= ylo) {
                if ((y < cy && y < (ylo << 12) && o->angle >= 0x8000) ||
                    (y > cy && y > (yhi << 12) && o->angle <= 0x8000))
                o->angle = (u16)(-o->angle);
                if ((y >= cy - 0x1000 && y <= cy + 0x1000) ||
                    (y <= cy && ny >= cy) || (y >= cy && ny <= cy))
                hitY = true;
            }
            if (hitX) {
                x = cx;
                if (y < (ylo << 12))
                    o->angle = 0x4000;
                else if (y > (yhi << 12))
                    o->angle = 0xc000;
                else
                    o->angle = (o->angle < 0x8000) ? 0x4000 : 0xc000;
            }
            if (hitY) {
                y = cy;
                if (x < (xlo << 12))
                    o->angle = 0;
                else if (x > (xhi << 12))
                    o->angle = 0x8000;
                else
                    o->angle = ((u16)(o->angle + 0x4000) < 0x8000) ? 0 : 0x8000;
            }
            if (hitX && hitY) {
                spd = 0;
                o->angle = 0;
            }
            if (outside) {
                if (xhi > xlo) {
                    if ((x < (xlo << 12) && o->angle >= 0x4000 && o->angle <= 0xc000) ||
                        (x > (xhi << 12) && (o->angle <= 0x4000 || o->angle >= 0xc000)))
                    o->angle = (u16)(-0x8000 - o->angle);
                }
                if (yhi > ylo) {
                    if ((y < (ylo << 12) && o->angle >= 0x8000) ||
                        (y > (yhi << 12) && o->angle <= 0x8000))
                    o->angle = (u16)(-o->angle);
                }
                if (!ignoreOthers && FindMicrogameObjectContact(runtime, idx, &hitIdx)) {
                    if (!(hitX && hitY)) {
                        if (hitX) {
                            o->angle = (away < 0x8000) ? 0x4000 : 0xc000;
                            SET_HIT(hitIdx);
                        } else if (hitY) {
                            o->angle = ((u16)(away + 0x4000) < 0x8000) ? 0 : 0x8000;
                            SET_HIT(hitIdx);
                        }
                    }
                }
            } else {
                if (!ignoreOthers && FindMicrogameObjectContact(runtime, idx, &hitIdx)) {
                    o->angle = (u16)away;
                    SET_HIT(hitIdx);
                }
            }
            o->x = x;
            o->y = y;
            SET_VEL(spd);
            break;
        }

        case ROAM_BOUNCE: {
            int leftOut = x < (xlo << 12);
            int rightOut = x > (xhi << 12);
            int below = y > (yhi << 12);
            int hitIdx = 0;
            int nx = x + o->velocityX;
            middle = ((xlo + xhi) / 2) << 12;

            if (xhi <= xlo) {
                if ((x >= middle - 0x1000 && x <= middle + 0x1000) ||
                    (x <= middle && nx >= middle) || (x >= middle && nx <= middle)) {
                    o->x = middle;
                    o->velocityX = 0;
                } else if (x < middle) {
                    o->velocityX = abs(o->velocityX);
                } else if (x > middle) {
                    o->velocityX = -abs(o->velocityX);
                }
            } else if (leftOut) {
                o->velocityX = abs(o->velocityX);
            } else if (rightOut) {
                o->velocityX = -abs(o->velocityX);
            }

            // Off the ground: jump so that it rises to the top of the area.
            if (below) {
                int t = FIXED_TO_INT(o->y) - ylo;
                if (t < 0)
                    t = 0;
                JUMP(t);
                break;
            }
            if (!ignoreOthers && FindMicrogameObjectContact(runtime, idx, &hitIdx)) {
                SET_HIT(hitIdx);
                if (away >= 0x6000 && away <= 0xa000) {
                    o->velocityX = -abs(o->velocityX);
                    break;
                }
                if (away >= 0xe000 || away <= 0x2000) {
                    o->velocityX = abs(o->velocityX);
                    break;
                }
                if (away >= 0xa000 && away <= 0xe000) {
                    int t = yhi - ylo;
                    if (t < 0)
                        t = 0;
                    JUMP(t);
                    break;
                }
                if (away >= 0x2000 && away <= 0x6000) {
                    if (o->velocityY < 0)
                        o->velocityY = -o->velocityY;
                }
                break;
            }
            o->velocityY += spd / 16;  // gravity
            break;
        }
        default:
            break;
        }
        break;
    }
    case MOTION_FOLLOWING: {  // towards a point beside the other object
        MicrogameObject *t = &runtime->objects[o->parent];
        int tx = t->x + o->offsetX;
        int ty = t->y + o->offsetY;
        int spd;
        int dx = tx - o->x;
        int dy = ty - o->y;
        spd = gMicrogameSpeeds[o->speed];
        int ang = _s32_div_f(FX_Atan2(dy, dx) << 15, PI_FX);
        long long dist2 = (long long)dx * dx + (long long)dy * dy;
        o->angle = (u16)ang;
        if (dist2 <= spd * spd) {
            o->velocityX = 0;
            o->velocityY = 0;
            o->x = tx;
            o->y = ty;
        } else {
            SET_VEL(spd);
        }
        break;
    }
    }
}
