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
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int ComputeObjectVectorLength(int dx, int dy);
int _s32_div_f(int num, int den);
int GetObjectSize(u32 a, int idx);
int IsObjectSlotUsed(u32 a, int idx);
int TestMicrogameObjectOverlap(u8 *a, u32 b, u8 *c, int d);
int NextMicrogameRandomValue(void *rng);
int RandomRangeInclusive_01ff80b4(void *rng, int lo, int hi);
int FX_Atan2(int y, int x);
int FindMicrogameObjectContact(u8 *eng, int idx, int *out);
int Abs_020a7c48(int v);
int WaitSqrtResult(void);

extern s32 gMicrogameSpeeds[];
extern s32 target_020b7d18[];
extern s16 FX_SinCosTable_[];
}

#define OBJ_SIZE 0x2a14
#define O32(off) (*(s32 *)(o + (off)))
#define O16(off) (*(u16 *)(o + (off)))
#define P32(p, off) (*(s32 *)((p) + (off)))
#define RNG (eng + 0x39c + 0x27400)
#define TO_INT(v) ((v) / 4096)
#define ANGLE(y, x) ((u16)_s32_div_f(FX_Atan2((y), (x)) << 15, 0x3243))

#define SET_VEL(spd)                                                              \
    O32(0x48) = (spd) * FX_SinCosTable_[(O16(0x44) >> 4) * 2 + 1] / 4096;         \
    O32(0x4c) = (spd) * FX_SinCosTable_[(O16(0x44) >> 4) * 2] / 4096

#define SET_HIT(n)                                                                \
    *(u16 *)(o + 0x28f0) = (u16)(1 << (n));                                       \
    *(u16 *)(eng + (n) * OBJ_SIZE + 0x2940) = (u16)(1 << idx)

#define SQRT_DROP(t)                                                              \
    *(volatile u16 *)0x040002b0 = 0;                                              \
    *(volatile u32 *)0x040002b8 = (u32)((t) * spd) >> 3;                          \
    O32(0x4c) = (-WaitSqrtResult() << 6) - 1

extern "C" void UpdateMicrogameObjectMotion(u8 *eng, int idx)
{
    u8 *o = eng + 0x50 + idx * OBJ_SIZE;

    if (o[0] == 0)
        return;

    switch (O32(0x18)) {
    case 0:
        O32(0x48) = 0;
        O32(0x4c) = 0;
        return;
    case 2:
    case 5: {
        int dx = O32(0x24) - (TO_INT(O32(0x8) + 0x10000000) - 0x10000);
        int dy = O32(0x28) - (TO_INT(O32(0xc) + 0x10000000) - 0x10000);
        int d = ComputeObjectVectorLength(dx, dy);
        int spd = gMicrogameSpeeds[O32(0x1c)];
        if (spd >= (d << 12)) {
            O32(0x48) = 0;
            O32(0x4c) = 0;
            O32(0x8) = O32(0x24) << 12;
            O32(0xc) = O32(0x28) << 12;
            O32(0x18) = 0;
        } else {
            O32(0x48) = _s32_div_f(dx * spd, d);
            O32(0x4c) = _s32_div_f(dy * spd, d);
        }
        return;
    }
    case 3:
        break;
    case 4: {
        u8 *t = eng + 0x50 + O32(0x20) * OBJ_SIZE;
        int tx = P32(t, 0x8) + O32(0x10);
        int ty = P32(t, 0xc) + O32(0x14);
        int dx = tx - O32(0x8);
        int dy = ty - O32(0xc);
        int spd = gMicrogameSpeeds[O32(0x1c)];
        int ang = _s32_div_f(FX_Atan2(dy, dx) << 15, 0x3243);
        long long dist2 = (long long)dy * dy + (long long)dx * dx;
        long long s2 = (s32)(spd * spd);
        O16(0x44) = (u16)ang;
        if (s2 >= dist2) {
            O32(0x48) = 0;
            O32(0x4c) = 0;
            O32(0x8) = tx;
            O32(0xc) = ty;
        } else {
            SET_VEL(spd);
        }
        return;
    }
    default:
        return;
    }

    /* state 3: roaming inside a rectangle */
    {
        int half = ((GetObjectSize(*(u32 *)eng, idx) + 1) << 4) / 2;
        u8 *oa = o + O32(0x54) * 4;
        int xhi = O32(0x3c) - half + P32(oa, 0xb0) + 1;
        int xlo = O32(0x34) + half - P32(oa, 0xc0);
        int noColl = (O32(0x30) == 0);
        int yhi = O32(0x40) - half + P32(oa, 0xe0) + 1;
        int ylo = O32(0x38) + half - P32(oa, 0xd0);
        int spd = gMicrogameSpeeds[O32(0x1c)];
        int x = O32(0x8);
        int y = O32(0xc);
        int oldAng = O16(0x44);
        int outside = (x < (xlo << 12) || x > (xhi << 12) || y < (ylo << 12) || y > (yhi << 12));
        int away = 0;

        if (!noColl) {
            int sumY = 0;
            int j;
            for (j = 0; j < 15; j++) {
                u8 *p;
                if (idx == j)
                    continue;
                if (!IsObjectSlotUsed(*(u32 *)eng, j))
                    continue;
                p = eng + 0x50 + j * OBJ_SIZE;
                if (P32(p, 0x8) == 0x10000000 || P32(p, 0xc) == 0x10000000)
                    continue;
                if (!TestMicrogameObjectOverlap(o, *(u32 *)eng, p, 0))
                    continue;
                {
                    u8 *ob = o + O32(0x54) * 4;
                    u8 *pb = p + P32(p, 0x54) * 4;
                    int ddx = (P32(ob, 0xc0) - P32(ob, 0xb0)) / 2 -
                              (TO_INT(P32(p, 0x8) + 0x10000000) + (P32(pb, 0xc0) - P32(pb, 0xb0)) / 2) +
                              TO_INT(O32(0x8) + 0x10000000);
                    int ddy = (P32(ob, 0xd0) - P32(ob, 0xe0)) / 2 -
                              (TO_INT(P32(p, 0xc) + 0x10000000) + (P32(pb, 0xd0) - P32(pb, 0xe0)) / 2) +
                              TO_INT(O32(0xc) + 0x10000000);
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

        switch (O32(0x2c)) {
        case 0:
        case 1:
            if (outside) {
                int rx, ry, a;
                if (xlo <= xhi)
                    rx = RandomRangeInclusive_01ff80b4(RNG, xlo, xhi);
                else
                    rx = RandomRangeInclusive_01ff80b4(RNG, xhi, xlo);
                if (ylo <= yhi)
                    ry = RandomRangeInclusive_01ff80b4(RNG, ylo, yhi);
                else
                    ry = RandomRangeInclusive_01ff80b4(RNG, yhi, ylo);
                a = ANGLE(ry - TO_INT(y), rx - TO_INT(x));
                O16(0x44) = (u16)(oldAng + (s16)(a - oldAng) / 2);
            } else {
                int range = spd * target_020b7d18[O32(0x2c)] / 4096;
                int k;
                for (k = 0; k < 4; k++) {
                    O16(0x44) = (u16)(oldAng + (u16)RandomRangeInclusive_01ff80b4(RNG, -range, range));
                    if (noColl)
                        break;
                    if (!FindMicrogameObjectContact(eng, idx, 0))
                        break;
                    range = 0x4000;
                    if (k == 3) {
                        int h = O16(0x44);
                        O16(0x44) = (u16)(h + (s16)(away - h) / 2);
                    }
                }
            }
            SET_VEL(spd);
            return;

        case 2: {
            int hitX = 0, hitY = 0;
            int hitIdx = 0;
            int h = O16(0x44);
            int cx = ((xlo + xhi) / 2) << 12;
            int cy = ((ylo + yhi) / 2) << 12;
            int nx = x + spd * FX_SinCosTable_[(h >> 4) * 2 + 1] / 4096;
            int ny = y + spd * FX_SinCosTable_[(h >> 4) * 2] / 4096;

            if (xhi <= xlo) {
                if ((x < cx && h >= 0x4000 && h <= 0xc000) ||
                    (x > cx && (h <= 0x4000 || h >= 0xc000)))
                    O16(0x44) = (u16)(-0x8000 - h);
                if ((x >= cx - 0x1000 && x <= cx + 0x1000) ||
                    (x <= cx && nx >= cx) || (x >= cx && nx <= cx))
                    hitX = 1;
            }
            if (yhi <= ylo) {
                if ((y < cy && y < (ylo << 12) && O16(0x44) >= 0x8000) ||
                    (y > cy && y > (yhi << 12) && O16(0x44) <= 0x8000))
                    O16(0x44) = (u16)(-O16(0x44));
                if ((y >= cy - 0x1000 && y <= cy + 0x1000) ||
                    (y <= cy && ny >= cy) || (y >= cy && ny <= cy))
                    hitY = 1;
            }
            if (hitX) {
                x = cx;
                if (y < (ylo << 12))
                    O16(0x44) = 0x4000;
                else if (y > (yhi << 12))
                    O16(0x44) = 0xc000;
                else
                    O16(0x44) = (O16(0x44) < 0x8000) ? 0x4000 : 0xc000;
            }
            if (hitY) {
                y = cy;
                if (x < (xlo << 12))
                    O16(0x44) = 0;
                else if (x > (xhi << 12))
                    O16(0x44) = 0x8000;
                else
                    O16(0x44) = ((u16)(O16(0x44) + 0x4000) < 0x8000) ? 0 : 0x8000;
            }
            if (hitX && hitY) {
                spd = 0;
                O16(0x44) = 0;
            }
            if (outside) {
                if (xhi > xlo) {
                    if ((x < (xlo << 12) && O16(0x44) >= 0x4000 && O16(0x44) <= 0xc000) ||
                        (x > (xhi << 12) && (O16(0x44) <= 0x4000 || O16(0x44) >= 0xc000)))
                        O16(0x44) = (u16)(-0x8000 - O16(0x44));
                }
                if (yhi > ylo) {
                    if ((y < (ylo << 12) && O16(0x44) >= 0x8000) ||
                        (y > (yhi << 12) && O16(0x44) <= 0x8000))
                        O16(0x44) = (u16)(-O16(0x44));
                }
                if (!noColl && FindMicrogameObjectContact(eng, idx, &hitIdx)) {
                    if (!(hitX && hitY)) {
                        if (hitX) {
                            O16(0x44) = (away < 0x8000) ? 0x4000 : 0xc000;
                            SET_HIT(hitIdx);
                        } else if (hitY) {
                            O16(0x44) = ((u16)(away + 0x4000) < 0x8000) ? 0 : 0x8000;
                            SET_HIT(hitIdx);
                        }
                    }
                }
            } else {
                if (!noColl && FindMicrogameObjectContact(eng, idx, &hitIdx)) {
                    O16(0x44) = (u16)away;
                    SET_HIT(hitIdx);
                }
            }
            O32(0x8) = x;
            O32(0xc) = y;
            SET_VEL(spd);
            return;
        }

        case 3: {
            int hitIdx = 0;
            int leftOut = x < (xlo << 12);
            int rightOut = x > (xhi << 12);
            int below = y > (yhi << 12);
            int cx = ((xlo + xhi) / 2) << 12;
            int vx = O32(0x48);
            int nx = x + vx;

            if (xhi <= xlo) {
                if ((x >= cx - 0x1000 && x <= cx + 0x1000) ||
                    (x <= cx && nx >= cx) || (x >= cx && nx <= cx)) {
                    O32(0x8) = cx;
                    O32(0x48) = 0;
                } else if (x < cx) {
                    O32(0x48) = Abs_020a7c48(vx);
                } else if (x > cx) {
                    O32(0x48) = -Abs_020a7c48(vx);
                }
            } else if (leftOut) {
                O32(0x48) = Abs_020a7c48(vx);
            } else if (rightOut) {
                O32(0x48) = -Abs_020a7c48(vx);
            }

            if (below) {
                int t = TO_INT(O32(0xc)) - ylo;
                if (t < 0)
                    t = 0;
                SQRT_DROP(t);
                return;
            }
            if (!noColl && FindMicrogameObjectContact(eng, idx, &hitIdx)) {
                SET_HIT(hitIdx);
                if (away >= 0x6000 && away <= 0xa000) {
                    O32(0x48) = -Abs_020a7c48(O32(0x48));
                    return;
                }
                if (away >= 0xe000 || away <= 0x2000) {
                    O32(0x48) = Abs_020a7c48(O32(0x48));
                    return;
                }
                if (away >= 0xa000 && away <= 0xe000) {
                    int t = yhi - ylo;
                    if (t < 0)
                        t = 0;
                    SQRT_DROP(t);
                    return;
                }
                if (away >= 0x2000 && away <= 0x6000) {
                    if (O32(0x4c) < 0)
                        O32(0x4c) = -O32(0x4c);
                }
                return;
            }
            O32(0x4c) += spd / 16;
            return;
        }
        default:
            return;
        }
    }
}
