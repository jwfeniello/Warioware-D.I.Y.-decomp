/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitAnimationTrack main_0200cd1c_usa_InitAnimationTrack
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, rest : 2;
};
struct Tween {
  int x, y;
  Flags flags;
  u8 pad;
  short frame;
  int rate;
  short track, field12, field14, field16, field18, field1a;
  Flags extra;
};
extern "C" void UpdateAnimationTimer(Tween *);

extern "C" void InitAnimationTrack(Tween *t) {
  t->x = 0;
  t->y = 0;
  t->flags.a = 0;
  t->flags.b = 0;
  t->flags.c = 0;
  t->frame = 0;
  t->rate = 0x1000;
  t->track = -2;
  t->field12 = 0;
  t->field14 = 0;
  t->field16 = 0;
  t->extra.a = 1;
  t->extra.b = 0;
  t->extra.c = 0;
  t->field18 = 0;
  t->field1a = -1;
  t->extra.d = 0;
  t->extra.e = 0;
  t->extra.f = 0;
  UpdateAnimationTimer(t);
}
