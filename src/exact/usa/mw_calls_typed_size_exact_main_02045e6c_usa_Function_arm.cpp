/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCircleWindowTransition main_02045e6c_usa_Function
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define GetScanlineWindowBounds target_02046298
#define LinearInterpolate target_0200c4b8
#define AdvanceComponentTimeIfActive target_0200df2c
#define SetDisplaySettings target_020468f8
#define SetupTextRowWindows target_0204656c
#define DrawCircleScanlineWindow target_02046620
#define DrawTextRowGradient target_0204668c
#define SetTextRowWindows target_02046700
#define SetControlVisibility target_0200ea20
#define DrawCircleTextRowWindows target_0204647c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct Obj;
class Target {};
typedef void (Target::*Callback)(Obj *);

struct Frame {
  u16 end;
  u8 pad[10];
};

struct Anim {
  s32 time;
  u8 pad04[0x1c];
  Frame *frames;
  s32 count;
};

struct Obj {
  u8 pad00[0xc];
  s32 time;
  u8 pad10[0xa];
  u16 sx;
  u16 sy;
  u8 pad1e[2];
  u8 f20_0 : 1;
  u8 f20_1 : 1;
  u8 f20_2 : 1;
  u8 visible : 1;
  u8 f20_4 : 4;
  u8 f21_0 : 1;
  u8 f21_1 : 7;
  u8 pad22[2];
  Anim anim;
  u8 pad4c[0x40 - 0x4c + 0x10];
};

struct Obj2 {
  u8 pad00[0x40];
  u8 active : 1;
  u8 f40_1 : 7;
  u8 pad41[0x58 - 0x41];
  Target *target;
  u8 pad5c[0xb4 - 0x5c];
  Callback cb;
  u8 pad_bc[0xc8 - 0xbc];
  u8 posA : 1;
  u8 posB : 1;
  u8 scale : 1;
  u8 fc8_3 : 5;
  u8 mode;
  u8 kind;
  u8 phase;
  u16 sz;
  s16 dur;
  s16 amp;
  u8 pad_d2[2];
  s32 pos;
};

struct Pos {
  s32 a, b, c, d;
};

struct G {
  u8 pad00[0xd4];
  Pos p0;
  Pos p1;
  u8 pad_f4[0x1fc - 0xf4];
  Pos p2;
  Pos p3;
  u8 pad21c[0x258 - 0x21c];
  u8 x258;
  u8 x259;
  u8 pad25a[2];
  s32 x25c;
  s32 x260;
  s32 x264;
};

#define SCALE(k, v) ((u16)((s32)((k) * (v)) / 4096))

extern "C" {
extern G target_020c94f4;
void AdvanceComponentTimeIfActive(void *);
int LinearInterpolate(s32, int, int, int, int);
void SetDisplaySettings(void *, int);
int GetAbsoluteX(void *);
int GetAbsoluteY(void *);
void SetupTextRowWindows(void *, int, int, u32, u32, u32);
void DrawCircleScanlineWindow(void *, int, int, u32);
void DrawTextRowGradient(void *, int, int, u32, u32);
void SetTextRowWindows(void *, int, int, u32, u32);
void SetControlVisibility(void *, int);
void DrawCircleTextRowWindows(void *);
void GetScanlineWindowBounds(void *, s32 *, s32 *, s32 *, s32 *);

void UpdateCircleWindowTransition(Obj *obj) {
  Obj2 *o2 = (Obj2 *)obj;
  AdvanceComponentTimeIfActive(obj);
  target_020c94f4.x258 = 0;
  target_020c94f4.x25c = 0;
  target_020c94f4.x260 = 0;
  target_020c94f4.x264 = 0;
  target_020c94f4.x259 = 1;
  if (!obj->visible)
    return;
  if (!o2->active)
    return;
  if (o2->mode != 0) {
    int v = o2->phase + 1;
    while (v > 1)
      v -= 2;
    while (v < 0)
      v += 2;
    o2->phase = v;
    int t = 0x1000;
    switch (o2->mode) {
    case 1:
      t = LinearInterpolate(obj->time, 0, o2->dur << 12, 0x1000, 0);
      break;
    case 2:
      t = LinearInterpolate(obj->time, 0, o2->dur << 12, 0, 0x1000);
      break;
    }
    SetDisplaySettings(obj, -((0x1000 - t) * 8) / 4096);
    int k = t * -(1 - o2->amp) + 0x1000;
    if (o2->scale) {
      switch (o2->kind) {
      case 0: {
        int a = GetAbsoluteX(obj);
        int b = GetAbsoluteY(obj);
        SetupTextRowWindows(obj, a, b, SCALE(k, obj->sx), SCALE(k, obj->sy), SCALE(k, o2->sz));
        break;
      }
      case 1: {
        int a = GetAbsoluteX(obj);
        int b = GetAbsoluteY(obj);
        DrawCircleScanlineWindow(obj, a, b, SCALE(k, o2->sz));
        break;
      }
      case 2: {
        int a = GetAbsoluteX(obj);
        int b = GetAbsoluteY(obj);
        DrawTextRowGradient(obj, a, b, SCALE(k, obj->sx), SCALE(k, obj->sy));
        break;
      }
      case 3: {
        int a = GetAbsoluteX(obj);
        int b = GetAbsoluteY(obj);
        SetTextRowWindows(obj, a, b, SCALE(k, obj->sx), SCALE(k, obj->sy));
        break;
      }
      }
    }
    if (obj->time >= o2->dur << 12) {
      if (o2->mode == 2)
        SetControlVisibility(obj, 0);
      o2->mode = 0;
      if (o2->target != 0 && o2->cb != 0)
        (o2->target->*o2->cb)(obj);
      obj->f21_0 = 0;
    }
  } else {
    Anim *anim = &obj->anim;
    if (anim != 0 && obj->anim.time > 0) {
      if (anim->time < (anim->frames[anim->count - 1].end << 12))
        DrawCircleTextRowWindows(obj);
    }
  }
  if (o2->pos == 0)
    return;
  G *g = &target_020c94f4;
  if (o2->posA) {
    if (o2->posB)
      GetScanlineWindowBounds(obj, &g->p0.a, &g->p0.b, &g->p0.c, &g->p0.d);
    else
      GetScanlineWindowBounds(obj, &g->p1.a, &g->p1.b, &g->p1.c, &g->p1.d);
  } else {
    if (o2->posB)
      GetScanlineWindowBounds(obj, &g->p2.a, &g->p2.b, &g->p2.c, &g->p2.d);
    else
      GetScanlineWindowBounds(obj, &g->p3.a, &g->p3.b, &g->p3.c, &g->p3.d);
  }
}
}