/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollSceneLayerDiagonally ov015_021ded20_usa_ScrollSceneLayerDiagonally
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void UpdateSceneLayerScroll(u8 *), UpdateScrollWithSpeedButton(u8 *), IncrementCounter(u8 *, int);
}
struct Layer {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};
struct Scroll {
  int value;
};

extern "C" void ScrollSceneLayerDiagonally(u8 *s) {
  UpdateSceneLayerScroll(s);
  int *phase = (int *)(s + 0x21aa4);
  int sum = (*phase += 1024);
  if (sum >= 65536)
    *(volatile int *)phase -= 65536;
  int displacement = *(int *)(s + 0x21aa4) >> 12;
  *(short *)(s + 0x13558) = 120 - displacement;
  *(short *)(s + 0x1355a) = 88 + displacement;
  u8 *layer = s + 56;
  ((Layer *)layer)->update(*(int *)(s + *(int *)(*(u8 **)s - 12) + 28));
  UpdateScrollWithSpeedButton(s);
  if (!*(int *)(s + 0x1604c))
    IncrementCounter(s, 0);
}
