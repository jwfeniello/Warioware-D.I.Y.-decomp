/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceComponentTimeIfActive main_0200df2c_usa_virtual_method
/* NAMES END */
typedef unsigned char u8;
struct Component {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13(int);
};
extern "C" void AdvanceComponentTimeIfActive(Component *obj, int arg1) {
  u8 *self = (u8 *)obj;
  if ((unsigned)(self[32] << 27) >> 31) {
    *(int *)(self + 12) += arg1;
    obj->slot13(arg1);
  }
}
