/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindHitWidget main_0200fdd8_usa_FindHitWidget
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  virtual void method0();
  virtual void method1();
  virtual void method2();
  virtual void method3();
  virtual void method4();
  virtual void method5();
  virtual void method6();
  virtual void method7();
  virtual void method8();
  virtual void method9();
  virtual int hit(short, short);
  u8 pad[12];
  short x, y;
  u8 gap[12];
  struct {
    u8 lo : 3, flag3 : 1, mid : 2, flag6 : 1, flag7 : 1;
  } flags;
  u8 gap2[31];
  struct {
    u8 a : 1, b : 1;
  } state;
  u8 gap3[23];
  void *owner;
};

extern "C" Widget *FindHitWidget(Widget *w, short x,
                                                   short y) {
  if (!w->owner)
    return 0;
  if (!w->flags.flag3 || !w->state.a)
    return 0;
  if (w->flags.flag7 || w->state.b)
    return 0;
  if (w->flags.flag6)
    return 0;
  return w->hit(x - w->x, y - w->y) ? w : 0;
}
