typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

extern "C" {
int target_020b3f68(int num, int den);
u64 target_020b4174(u32 num, u32 den);
u32 target_01ff8024(void *rng);
int target_01ff80b4(void *rng, int lo, int hi);
void target_0200ea20(void *obj, int on);
void target_0200aa2c(void *anim, int id);
void target_0200a90c(void *anim);
void target_02005ba4(void *p, int v);
void target_021e42ec(void *o, void *p);

extern s32 target_020c0b70;
extern u8 target_020c94f4[];
extern s32 target_021a2c44;
extern u8 target_01ffe200[];
extern s16 target_020ba9c0[];
}


struct Anim { u8 p0[0xc]; s32 d4; s32 d8; s16 dc; u8 p1[0x34 - 0x16]; };
struct Obj {
    u8 p0[0x14]; s16 x; s16 y; u8 p1[0xc8 - 0x18];
    Anim anim; s32 q; u8 p2[0x164 - 0x100]; u16 bits; u8 p3[0x170 - 0x166];
};
struct Rec { s32 x, y, dx, dy, c, d, r, n; };
struct Self {
    u8 p0[0x411f4]; s32 idx; u8 p1[0x42890 - 0x411f8];
    u8 snd[0x43138 - 0x42890];
    Obj a[3]; Obj b[4]; Obj c[4]; Obj d[7]; Obj e;
    u8 p2[0x45f38 - 0x44c88];
    s32 px, py, vx, vy; u8 flag; u8 p3[3];
    Rec recs[7];
};
#define RNG target_01ffe200
#define UMOD(a, b) ((u32)(target_020b4174((a), (b)) >> 32))
#define SET_BITS(p) ((p)->bits = (u16)(((p)->bits & ~0xc00) | 0x400))

#pragma always_inline on
static inline void SetAnim(Obj *p, int id) { target_0200aa2c(&p->anim, id); }
static inline void SetBits(Obj *p) { p->bits = (u16)((p->bits & ~0xc00) | 0x400); }
static inline void SetPos(Obj *p, s16 x, s16 y) { p->x = x; p->y = y; }
static inline void StartAnim(Obj *p) { target_0200a90c(&p->anim); }

extern "C" void ov021_021e9b64_usa_Function(Self *o)
{
    s32 perm[7];
    u32 vals[7];
    s32 q;
    s32 i;

    *(s32 *)(target_020c94f4 + 0x64) = 0;
    *(s32 *)(target_020c94f4 + 0x68) = 1;
    *(s32 *)(target_020c94f4 + 0x6c) = 2;
    q = target_020b3f68(target_020c0b70 << 12, 0x78);

    for (i = 0; i < 3; i++)
        target_0200ea20(&o->a[i], 1);
    for (i = 0; i < 4; i++)
        target_0200ea20(&o->b[i], i < target_021a2c44 ? 1 : 0);

    SetAnim(&o->b[o->idx], 0xd);
    o->b[o->idx].q = q;
    SetAnim(&o->c[o->idx], 0xb);
    o->c[o->idx].q = q;
    target_0200ea20(&o->c[o->idx], 1);
    { Obj *s = &o->b[o->idx]; s16 y = s->y - 0x100; s16 x = s->x; SetPos(&o->c[o->idx], x - 5, y + 10); }
    SetBits(&o->c[o->idx]);
    o->c[o->idx].anim.dc = 0;
    StartAnim(&o->c[o->idx]);

    for (i = 0; i < 7; i++)
        perm[i] = i;
    for (i = 6; i > 0; i--) {
        u32 j = UMOD(target_01ff8024(RNG), i + 1);
        s32 t = perm[i];
        perm[i] = perm[j];
        perm[j] = t;
    }
    for (i = 0; i < 7; i++)
        vals[i] = (target_01ff8024(RNG) & 0x1fff) + (perm[i] << 13);

    for (i = 0; i < 7; i++) {
        Obj *p = &o->d[i];
        s32 r;
        s32 m;
        s32 a;
        target_0200ea20(&o->d[i], 1);
        o->d[i].x = 0x80;
        o->d[i].y = 0x46;
        r = target_01ff80b4(RNG, -0x1000, 0x1000);
        p->anim.dc = (s16)r;
        p->anim.d4 = 0x30;
        p->anim.d8 = 0x30;
        target_0200a90c(&p->anim);
        SET_BITS(p);
        p->q = q;
        o->recs[i].x = 0x80000;
        o->recs[i].y = 0x46000;
        if (i == 0) {
            m = 0;
        } else {
            target_01ff8024(RNG);
            m = 3;
        }
        a = (s32)(u16)vals[i] >> 4;
        o->recs[i].dx = m * target_020ba9c0[a * 2 + 1];
        o->recs[i].dy = m * target_020ba9c0[a * 2];
        o->recs[i].c = 0x30;
        o->recs[i].d = 0xaa;
        o->recs[i].r = r;
        o->recs[i].n = (s32)UMOD(target_01ff8024(RNG), 3) + (7 - i) * 4 - 1;
    }

    target_0200aa2c(&o->e.anim, 7);
    target_0200ea20(&o->e, 1);
    SET_BITS(&o->e);
    o->e.q = q;
    o->px = o->b[o->idx].x << 12;
    o->py = o->b[o->idx].y << 12;
    o->vx = 0;
    o->vy = 0;
    o->flag = 0;
    target_02005ba4(o->snd, 0x24b);
    target_021e42ec(o, o->snd);
}
