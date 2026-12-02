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
};
extern "C" void main_0200185c_usa_virtual_method(Component *obj) {
  u8 *self = (u8 *)obj;
  if ((self + (*(int **)self)[-3])[21] == 0) {
    obj->slot10();
    obj->slot9();
  }
}
