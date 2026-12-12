/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPanelSlide ov005_021fb390_usa_Function
#define ClampS16_021fb690 target_021fb690
#define IsTransferPanelTransitionComplete target_021fafc0
#define RuntimeU32Div target_020b4174
#define SetControlVisibility target_0200ea20
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_02203c80[];
extern "C" u8 target_020c94f4[];

extern "C" s32 IsTransferPanelTransitionComplete(void *p);
extern "C" void ClampS16_021fb690(s16 *v, s32 lo, s32 hi);
extern "C" s32 RuntimeU32Div(s32 a, s32 b);
extern "C" void SetControlVisibility(void *p, s32 a);
extern "C" void PlaySoundEffectAlt(void *p, s32 a);

struct Flags { u8 b0:3, fast:1, rest:4; };
struct Obj { u8 pad[0x14]; s16 v; u8 pad2[0x20 - 0x16]; Flags flags; };
struct P {
    u8 pad0[0x25fc];
    s32 idx;          // 25fc
    u8 pad1[8];
    s32 pos;          // 2608
    s32 speed;        // 260c
    s32 accel;        // 2610
    s32 d2614;        // 2614
    s32 d2618;        // 2618
    u8 b261c, b261d, b261e, b261f, b2620, b2621;
    u8 pad2[0x2f0c - 0x2622];
    Obj o4;           // 2f0c
    u8 pad3[0x307c - 0x2f0c - sizeof(Obj)];
    Obj o5;           // 307c
    u8 pad4[0x4bb88 - 0x307c - sizeof(Obj)];
    u8 snd[4];
};

extern "C" void UpdateTransferPanelSlide(P *p, s32 a)
{
    u8 *ent = target_02203c80 + p->idx * 16;
    s32 go = p->b2621 == 0;
    s32 lim;
    s16 v;
    s32 cap, old, fast;
    Obj *o4;

    if (IsTransferPanelTransitionComplete(p) != 0)
        go = 0;
    if (go) {
        s32 dir = a ? -1 : 1;
        s32 prev = p->pos;
        s32 nw = prev + dir * 0x800;
        s32 pd;
        p->pos = nw;
        *(s32 *)(target_020c94f4 + 0x1f4) = nw / 4096;
        *(s32 *)(target_020c94f4 + 0x1f8) = 0;
        pd = prev / 4096;
        if (p->b261f != 0 || p->b261d != 0) {
            Obj *o5 = &p->o5;
            v = o5->v;
            s32 e = *(s16 *)(ent + 0xc);
            v = v - (p->pos / 4096 - pd);
            if (e < 0x80)
                ClampS16_021fb690(&v, (s16)(e - 0x46), e);
            else
                ClampS16_021fb690(&v, e, (s16)(e + 0x46));
            o5->v = v;
        }
    }
    if (p->b2621 != 0)
        return;
    cap = 0x3000;
    lim = p->speed;
    if (p->b261f != 0) {
        lim = 0x11c000;
    } else if (p->d2614 != 0) {
        s32 f = p->b261c;
        lim = (RuntimeU32Div(p->d2618 * 0x90, p->d2614) - 0x10) << 12;
        if (f == 0 && p->speed < 0xa000)
            f = 1;
        if (f != 0 && lim <= p->speed) {
            lim = p->speed + 0x800;
            if (lim > 0x80000)
                lim = 0x80000;
        }
        lim = *((lim < p->speed) ? &p->speed : &lim);
        lim = (p->speed + lim) / 2;
    }
    if (lim <= p->speed) {
        cap = 0;
        p->accel = 0;
    }
    p->accel = p->accel + 0x200;
    if (p->accel < 0)
        p->accel = 0;
    if (p->accel > cap)
        p->accel = cap;
    old = p->speed;
    p->speed = old + p->accel;
    if (p->speed > lim)
        p->speed = lim;
    p->accel = p->speed - old;
    if (p->accel < 0)
        p->accel = 0;
    o4 = &p->o4;
    {
        s32 v = a ? 0x100000 - p->speed : p->speed;
        o4->v = v / 4096;
    }
    fast = o4->flags.fast ? 1 : 0;
    SetControlVisibility(o4, p->speed != 0x11c000);
    if (fast != 0 && o4->flags.fast == 0)
        PlaySoundEffectAlt(p->snd, 0xf);
}
