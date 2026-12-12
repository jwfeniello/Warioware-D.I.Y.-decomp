/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneScrollOffset_021dea00 ov001_021dea00_usa_virtual_method
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
struct Component {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};
extern "C" u8 gScreens[];
extern "C" void UpdateSceneScrollOffset_021dea00(Component *obj) {
  u8 *self = (u8 *)obj;
  ((Component *)(self + 56))
      ->slot3(*(int *)((self + (*(int **)self)[-3]) + 28));
  int value = (short)(*(short *)(self + 0x3f40) + *(short *)(self + 0x3f64));
  *(int *)(gScreens + 0x1dc) = -(value - 48);
}
