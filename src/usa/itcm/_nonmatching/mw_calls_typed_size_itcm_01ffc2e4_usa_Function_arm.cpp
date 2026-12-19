/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameObjectMotion itcm_01ffc2e4_usa_Function
#define Abs_020a7c48 target_020a7c48
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define _s32_div_f target_020b3f68
#define FindMicrogameObjectContact target_01ffd500
#define FX_SinCosTable_ target_020ba9c0
#define gMicrogameSpeeds target_020b7d28
#define NextMicrogameRandomValue target_01ff8024
#define FX_Atan2 target_0208f860
#define ComputeObjectVectorLength target_01ff909c
#define GetObjectSize target_02030fec
#define IsObjectSlotUsed target_02030964
#define TestMicrogameObjectOverlap target_01ff97f0
#define WaitSqrtResult target_02032284
#define gRoamTurnRange target_020b7d18
/* NAMES END */
// Draft: not byte-matched yet.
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
int Abs_020a7c48(int v);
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

// One tick of an object's motion: sets its velocity from what it is doing
// (MicrogameObject.motion). ApplyMicrogameObjectVelocity then moves it.
extern "C" void UpdateMicrogameObjectMotion(MicrogameRuntime *runtime, int idx)
{
    MicrogameObject *o = &runtime->objects[idx];

    if (!o->active)
        return;

    switch (o->motion) {
    case MOTION_STILL:
        o->velocityX = 0;
        o->velocityY = 0;
        return;
    case MOTION_TRAVELLING:
    case MOTION_LOCKED: {  // towards the target, stopping on it
        int dx = o->targetX - MICROGAME_WHOLE_PIXELS(o->x);
        int dy = o->targetY - MICROGAME_WHOLE_PIXELS(o->y);
        int d = ComputeObjectVectorLength(dx, dy);
        int spd = gMicrogameSpeeds[o->speed];
        if (spd >= (d << 12)) {
            o->velocityX = 0;
            o->velocityY = 0;
            o->x = o->targetX << 12;
            o->y = o->targetY << 12;
            o->motion = MOTION_STILL;
        } else {
            o->velocityX = _s32_div_f(dx * spd, d);
            o->velocityY = _s32_div_f(dy * spd, d);
        }
        return;
    }
    case MOTION_WANDERING:
        break;
    case MOTION_FOLLOWING: {  // towards a point beside the other object
        MicrogameObject *t = &runtime->objects[o->parent];
        int tx = t->x + o->offsetX;
        int ty = t->y + o->offsetY;
        int dx = tx - o->x;
        int dy = ty - o->y;
        int spd = gMicrogameSpeeds[o->speed];
        int ang = _s32_div_f(FX_Atan2(dy, dx) << 15, PI_FX);
        long long dist2 = (long long)dy * dy + (long long)dx * dx;
        long long s2 = (s32)(spd * spd);
        o->angle = (u16)ang;
        if (s2 >= dist2) {
            o->velocityX = 0;
            o->velocityY = 0;
            o->x = tx;
            o->y = ty;
        } else {
            SET_VEL(spd);
        }
        return;
    }
    default:
        return;
    }

    // Roaming inside the area.
    {
        int half = MICROGAME_ART_SIZE(GetObjectSize(runtime->game, idx)) / 2;
        // The area for the object's centre: shrunk by half the art, less its
        // empty margins. xhi < xlo when the art is larger than the area.
        int xhi = o->movementArgs[MOVE_AREA_RIGHT] - half + o->contactRight[o->art] + 1;
        int xlo = o->movementArgs[MOVE_AREA_LEFT] + half - o->contactLeft[o->art];
        int ignoreOthers = (o->movementArgs[MOVE_AVOID_OVERLAP] == 0);
        int yhi = o->movementArgs[MOVE_AREA_BOTTOM] - half + o->contactBottom[o->art] + 1;
        int ylo = o->movementArgs[MOVE_AREA_TOP] + half - o->contactTop[o->art];
        int spd = gMicrogameSpeeds[o->speed];
        int x = o->x;
        int y = o->y;
        int oldAng = o->angle;
        int outside = (x < (xlo << 12) || x > (xhi << 12) || y < (ylo << 12) || y > (yhi << 12));
        int away = 0;  // the direction away from the objects it overlaps

        if (!ignoreOthers) {
            int sumY = 0;
            int j;
            for (j = 0; j < MICROGAME_OBJECTS; j++) {
                MicrogameObject *p;
                if (idx == j)
                    continue;
                if (!IsObjectSlotUsed(runtime->game, j))
                    continue;
                p = &runtime->objects[j];
                if (p->x == OFF_SCREEN || p->y == OFF_SCREEN)
                    continue;
                if (!TestMicrogameObjectOverlap(o, runtime->game, p, 0))
                    continue;
                {
                    int ddx = (o->contactLeft[o->art] - o->contactRight[o->art]) / 2 -
                              (FIXED_TO_INT(p->x + MICROGAME_PIXEL_BIAS) + (p->contactLeft[p->art] - p->contactRight[p->art]) / 2) +
                              FIXED_TO_INT(o->x + MICROGAME_PIXEL_BIAS);
                    int ddy = (o->contactTop[o->art] - o->contactBottom[o->art]) / 2 -
                              (FIXED_TO_INT(p->y + MICROGAME_PIXEL_BIAS) + (p->contactTop[p->art] - p->contactBottom[p->art]) / 2) +
                              FIXED_TO_INT(o->y + MICROGAME_PIXEL_BIAS);
                    if (ddx == 0 && ddy == 0) {
                        away += 0xfff - (NextMicrogameRandomValue(RNG) & 0x1fff);
                        sumY += 0xfff - (NextMicrogameRandomValue(RNG) & 0x1fff);
                    } else {
                        away += ddx;
                        sumY += ddy;
                    }
                }
            }
            away = ANGLE(sumY, away);
        }

        switch (o->movementArgs[MOVE_ROAM_STYLE]) {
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
            return;

        case ROAM_REFLECT: {
            // hitX, hitY: the area is too small for the art on that axis and
            // the object is on its centre line, where it stays.
            int hitX = 0, hitY = 0;
            int hitIdx = 0;
            int h = o->angle;
            int cx = ((xlo + xhi) / 2) << 12;
            int cy = ((ylo + yhi) / 2) << 12;
            int nx = x + spd * FX_SinCosTable_[(h >> 4) * 2 + 1] / 4096;
            int ny = y + spd * FX_SinCosTable_[(h >> 4) * 2] / 4096;

            if (xhi <= xlo) {
                if ((x < cx && h >= 0x4000 && h <= 0xc000) ||
                    (x > cx && (h <= 0x4000 || h >= 0xc000)))
                    o->angle = (u16)(-0x8000 - h);
                if ((x >= cx - 0x1000 && x <= cx + 0x1000) ||
                    (x <= cx && nx >= cx) || (x >= cx && nx <= cx))
                    hitX = 1;
            }
            if (yhi <= ylo) {
                if ((y < cy && y < (ylo << 12) && o->angle >= 0x8000) ||
                    (y > cy && y > (yhi << 12) && o->angle <= 0x8000))
                    o->angle = (u16)(-o->angle);
                if ((y >= cy - 0x1000 && y <= cy + 0x1000) ||
                    (y <= cy && ny >= cy) || (y >= cy && ny <= cy))
                    hitY = 1;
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
            return;
        }

        case ROAM_BOUNCE: {
            int hitIdx = 0;
            int leftOut = x < (xlo << 12);
            int rightOut = x > (xhi << 12);
            int below = y > (yhi << 12);
            int cx = ((xlo + xhi) / 2) << 12;
            int vx = o->velocityX;
            int nx = x + vx;

            if (xhi <= xlo) {
                if ((x >= cx - 0x1000 && x <= cx + 0x1000) ||
                    (x <= cx && nx >= cx) || (x >= cx && nx <= cx)) {
                    o->x = cx;
                    o->velocityX = 0;
                } else if (x < cx) {
                    o->velocityX = Abs_020a7c48(vx);
                } else if (x > cx) {
                    o->velocityX = -Abs_020a7c48(vx);
                }
            } else if (leftOut) {
                o->velocityX = Abs_020a7c48(vx);
            } else if (rightOut) {
                o->velocityX = -Abs_020a7c48(vx);
            }

            // Off the ground: jump so that it rises to the top of the area.
            if (below) {
                int t = FIXED_TO_INT(o->y) - ylo;
                if (t < 0)
                    t = 0;
                JUMP(t);
                return;
            }
            if (!ignoreOthers && FindMicrogameObjectContact(runtime, idx, &hitIdx)) {
                SET_HIT(hitIdx);
                if (away >= 0x6000 && away <= 0xa000) {
                    o->velocityX = -Abs_020a7c48(o->velocityX);
                    return;
                }
                if (away >= 0xe000 || away <= 0x2000) {
                    o->velocityX = Abs_020a7c48(o->velocityX);
                    return;
                }
                if (away >= 0xa000 && away <= 0xe000) {
                    int t = yhi - ylo;
                    if (t < 0)
                        t = 0;
                    JUMP(t);
                    return;
                }
                if (away >= 0x2000 && away <= 0x6000) {
                    if (o->velocityY < 0)
                        o->velocityY = -o->velocityY;
                }
                return;
            }
            o->velocityY += spd / 16;  // gravity
            return;
        }
        default:
            return;
        }
    }
}
