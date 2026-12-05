typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_02203c80[];
extern "C" u8 target_020c94f4[];

extern "C" s32 target_021fafc0(u8 *p, s32 a);
extern "C" void target_021fb690(s16 *v, s32 lo, s32 hi);
extern "C" s32 target_020b4174(s32 a, s32 b);
extern "C" void target_0200ea20(void *p, s32 a);
extern "C" void target_02005bb0(void *p, s32 a);

#define U8(o) (*(u8 *)(p + (o)))
#define S32(o) (*(s32 *)(p + (o)))

extern "C" void ov005_021fb390_usa_Function(u8 *p, s32 a)
{
    u8 *ent = target_02203c80 + S32(0x25fc) * 16;
    s32 go = U8(0x2621) == 0;
    s32 lim;
    s16 v;
    s32 cap, old, fast;
    u8 *o4;

    if (target_021fafc0(p, a) != 0)
        go = 0;
    if (go) {
        s32 prev = S32(0x2608);
        s32 nw = prev + (a ? -1 : 1) * 0x800;
        s32 pd;
        S32(0x2608) = nw;
        *(s32 *)(target_020c94f4 + 0x1f4) = nw / 4096;
        *(s32 *)(target_020c94f4 + 0x1f8) = 0;
        pd = prev / 4096;
        if (U8(0x261f) != 0 || U8(0x261d) != 0) {
            u8 *o5 = p + 0x307c;
            v = *(s16 *)(o5 + 0x14);
            s32 e = *(s16 *)(ent + 0xc);
            v = v - (S32(0x2608) / 4096 - pd);
            if (e < 0x80)
                target_021fb690(&v, (s16)(e - 0x46), e);
            else
                target_021fb690(&v, e, (s16)(e + 0x46));
            *(s16 *)(o5 + 0x14) = v;
        }
    }
    if (U8(0x2621) != 0)
        return;
    cap = 0x3000;
    lim = S32(0x260c);
    if (U8(0x261f) != 0) {
        lim = 0x11c000;
    } else if (S32(0x2614) != 0) {
        s32 f = U8(0x261c);
        lim = (target_020b4174(S32(0x2618) * 0x90, S32(0x2614)) - 0x10) << 12;
        if (f == 0 && S32(0x260c) < 0xa000)
            f = 1;
        if (f != 0 && lim <= S32(0x260c)) {
            lim = S32(0x260c) + 0x800;
            if (lim > 0x80000)
                lim = 0x80000;
        }
        lim = *((lim < S32(0x260c)) ? (s32 *)(p + 0x260c) : &lim);
        lim = (S32(0x260c) + lim) / 2;
    }
    if (lim <= S32(0x260c)) {
        cap = 0;
        S32(0x2610) = 0;
    }
    S32(0x2610) = S32(0x2610) + 0x200;
    if (S32(0x2610) < 0)
        S32(0x2610) = 0;
    if (S32(0x2610) > cap)
        S32(0x2610) = cap;
    old = S32(0x260c);
    S32(0x260c) = old + S32(0x2610);
    if (S32(0x260c) > lim)
        S32(0x260c) = lim;
    S32(0x2610) = S32(0x260c) - old;
    if (S32(0x2610) < 0)
        S32(0x2610) = 0;
    o4 = p + 0x2f0c;
    {
        s32 v = a ? 0x100000 - S32(0x260c) : S32(0x260c);
        *(s16 *)(o4 + 0x14) = v / 4096;
    }
    fast = (o4[0x20] >> 3) & 1;
    target_0200ea20(o4, S32(0x260c) != 0x11c000);
    if (fast != 0 && ((o4[0x20] >> 3) & 1) == 0)
        target_02005bb0(p + 0x4bb88, 0xf);
}
