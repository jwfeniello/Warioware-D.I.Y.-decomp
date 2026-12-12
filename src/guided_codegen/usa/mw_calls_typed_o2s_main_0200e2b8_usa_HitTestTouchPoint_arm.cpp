/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HitTestTouchPoint main_0200e2b8_usa_HitTestTouchPoint
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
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
};
extern "C" {
extern u8 gTouchInput[];
u16 *GetTouchHistoryEntry(u8 *, int);
}

extern "C" int HitTestTouchPoint(Widget *w, int index) {
  if (!(GetTouchHistoryEntry(gTouchInput, index)[2] != 0 ? 1 : 0))
    return 0;
  short y = w->y;
  y = GetTouchHistoryEntry(gTouchInput, index)[1] - y;
  short x = w->x;
  x = GetTouchHistoryEntry(gTouchInput, index)[0] - x;
  return w->hit(x, y);
}
