/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRecordListTouchMotion ov011_021e0b74_usa_Function
#define SetAnimationIfChanged target_0200aa6c
#define LinearInterpolate target_0200c4b8
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define GetTouchPosition target_020059b4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTargetMotionMode target_021e1a54
#define UpdateSceneMotionPattern target_021e1c88
#define ProcessSceneDataTable target_021e1fd0
#define PositionSceneMotionSprites target_021e13f0
#define GetInputStateByte810 target_020059d8
#define SetControlVisibility target_0200ea20
#define SetRecordSpriteAnimation target_021e16f4
#define SetSceneCenteringVelocity target_021e1f7c
#define SpawnTargetBurstParticles target_021e20c4
#define QueueSceneMotionEvent target_021e18b0
#define SpawnSceneMotionEffect target_021e17ac
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 gTouchInput[];
void SetAnimationIfChanged(u8 *, int);
void SetSpriteAnimationIndex(u8 *, int);
int LinearInterpolate(int, int, int, int, int);
void SetTargetMotionMode(u8 *, int);
void UpdateSceneMotionPattern(u8 *, int);
void ProcessSceneDataTable(u8 *, int);
void PositionSceneMotionSprites(u8 *, int, int, int);
int GetInputStateByte810(void *);
u16 *GetTouchPosition(void *);
void PlaySoundEffect(u8 *, int);
void SetControlVisibility(u8 *);
void SetRecordSpriteAnimation(u8 *);
void SetSceneCenteringVelocity(u8 *, int);
void SpawnTargetBurstParticles(u8 *, short, short, int);
void QueueSceneMotionEvent(u8 *, int, int);
void SpawnSceneMotionEffect(u8 *, int, int, int);
}

struct Entry {
    int state, t, x, y, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34,
        f38, f3c, f40, kind, f48, f4c, f50;
};

struct Obj {
    u8 pad0[0x14];
    short x, y;
    u8 pad18[0x38 - 0x18];
    short ox, oy;
    u8 pad3c[0xc8 - 0x3c];
    u8 anim[0x164 - 0xc8];
    u16 flagsLo : 12;
    u16 alpha : 4;
    u8 pad166[0x170 - 0x166];
};
struct Scene {
    u8 pad0[0x287c];
    Obj objs[18];
    u8 pad425c[0x14958 - 0x425c];
    int f14958;
    u8 pad1495c[0x1496c - 0x1495c];
    Entry ent[6];
    int mode;
    u8 pad14b68[0x14b84 - 0x14b68];
    int count;
    int total;
    u8 pad14b8c[0x15090 - 0x14b8c];
    int f15090, f15094, f15098, f1509c, f150a0;
    u8 pad150a4[0x150c0 - 0x150a4];
    u8 snd[4];
};
#define OBJ(n) ((u8 *)&S->objs[n])

extern "C" void HandleRecordListTouchMotion(Scene *S, int i) {
    u8 *s = (u8 *)S;
    Entry *e = &S->ent[i];
    e->f10++;
    if (e->f50) {
        if (e->kind == 6 && e->t < e->f3c - 0x3c) {
            if (e->f10 % 100 < 30)
                SetAnimationIfChanged(OBJ(i) + 0xc8, 0x2e);
            else
                SetAnimationIfChanged(OBJ(i) + 0xc8, 0x2f);
        }
        if (e->state == 2 && e->t < e->f3c - 0x3c) {
            e->f14 += 0x400;
            if (e->f14 > 0xffff)
                e->f14 -= 0xffff;
        }
    } else if (e->state == 3) {
        int v = ++e->f18;
        if (v > 16) {
            u16 a = (u16)((v - 16) / 2 + 8);
            if (a > 15)
                a = 15;
            Obj *o = &S->objs[i + 12];
            o->alpha = a;
        }
    }

    switch (e->state) {
    case 0:
        if (++e->t >= e->f40) {
            e->state = 1;
            e->t = 0;
        }
        break;
    case 1: {
        int v = ++e->t;
        if (v <= e->f34) {
            e->x = LinearInterpolate(v, 0, e->f34, e->f1c, e->f24);
            e->y = LinearInterpolate(e->t, 0, e->f34, e->f20, e->f28);
        } else {
            e->x = e->f24;
            e->y = e->f28;
            e->state = 2;
            e->t = 0;
            if (S->mode == 1)
                SetTargetMotionMode(s, i);
        }
        break;
    }
    case 2:
        if (e->f50) {
            int v = ++e->t;
            if (v >= e->f3c - 0x3c)
                SetAnimationIfChanged(OBJ(i) + 0xc8, (short)(e->kind + 0x30));
            if (e->t >= e->f3c) {
                e->state = 3;
                e->t = 0;
            }
            if (S->mode == 1)
                UpdateSceneMotionPattern(s, i);
        } else {
            if (S->mode == 1)
                ProcessSceneDataTable(s, i);
        }
        break;
    case 3:
        if (e->f50) {
            int v = ++e->t;
            if (v > e->f38)
                e->t = e->f38;
            if (e->t <= e->f38) {
                e->x = LinearInterpolate(e->t, 0, e->f38, e->f24, e->f2c);
                e->y = LinearInterpolate(e->t, 0, e->f38, e->f28, e->f30);
            }
        } else {
            SetAnimationIfChanged(OBJ(i + 6) + 0xc8, (short)(e->kind % 5 + 0x3d));
        }
        break;
    }

    PositionSceneMotionSprites(s, i, e->x, (short)e->y);
    if (!GetInputStateByte810(gTouchInput))
        return;
    if (S->f14958 > 0xd2000)
        return;
    if (e->state != 2)
        return;
    int hx, hy, tx;
    u8 *o;
    tx = *GetTouchPosition(gTouchInput);
    int ty = GetTouchPosition(gTouchInput)[1];
    o = OBJ(i);
    short py = S->objs[i].y, px = S->objs[i].x;
    hx = (short)(px + ((Obj *)o)->ox);
    hy = (short)(py + ((Obj *)o)->oy);
    int dx = tx - hx;
    int dy = ty - hy;
    switch (S->ent[i].kind) {
    case 0:
        if (dx > 10 || dx < -10 || dy > 10 || dy < -10)
            return;
        break;
    case 1:
        if (dx > 9 || dx < -9 || dy > 12 || dy < -12)
            return;
        break;
    case 2:
        if (dx > 12 || dx < -12 || dy > 8 || dy < -8)
            return;
        break;
    case 3:
        if (dx > 15 || dx < -15 || dy > 10 || dy < -10)
            return;
        break;
    case 4:
        if (dx > 12 || dx < -12 || dy > 12 || dy < -14)
            return;
        break;
    case 5:
        if (dx > 28 || dx < -28 || dy > 24 || dy < -16)
            return;
        break;
    case 6: {
        int miss = 0;
        if (S->ent[i].t < S->ent[i].f3c - 0x3c && S->ent[i].state == 2) {
            int r = S->ent[i].f10 % 100;
            if (r < 45)
                miss = 1;
            if (r > 85)
                miss = 1;
        }
        if (dx > 16)
            miss = 1;
        if (dx < -16)
            miss = 1;
        if (dy > 0)
            miss = 1;
        if (dy < -24)
            miss = 1;
        if (dx > 56 || dx < -56 || dy > 24 || dy < -32)
            return;
        if (miss) {
            PlaySoundEffect(S->snd, 0x142);
            return;
        }
        break;
    }
    }

    if (S->ent[i].f50 == 0)
        return;
    if (--S->ent[i].f50 <= 0) {
        S->ent[i].f50 = 0;
        SetControlVisibility(o);
        SetSpriteAnimationIndex(OBJ(i + 6) + 0xc8, (short)(S->ent[i].kind % 5 + 0x38));
        Obj *q = &S->objs[i + 12];
        q->alpha = 7;
        int old = S->count;
        S->count = old + 1;
        S->total++;
        if (S->count > 999)
            S->count = 999;
        SetRecordSpriteAnimation(s);
        if (S->count / 10 != old / 10) {
            S->f15094 = S->f15090 + 1;
            S->f15098 = 0;
            if (S->f15094 >= 3)
                S->f15094 = 0;
            int v = S->f150a0 + 1;
            S->f1509c = v;
            if (v >= 13)
                S->f1509c = 13;
        }
        if (S->mode == 1)
            SetSceneCenteringVelocity(s, i);
        SpawnTargetBurstParticles(s, hx, hy, S->ent[i].kind);
        if ((unsigned)(S->ent[i].kind - 5) <= 1)
            QueueSceneMotionEvent(s, S->objs[i].x,
                            S->objs[i].y);
        else
            SpawnSceneMotionEffect(s, S->objs[i].x,
                            S->objs[i].y, 0);
    } else if (S->ent[i].kind == 5) {
        PlaySoundEffect(S->snd, 0x13f);
    } else if (S->ent[i].kind == 6) {
        PlaySoundEffect(S->snd, 0x141);
    }
}
