/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComponentAdvanceAndUpdate main_020016c4_usa_virtual_method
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
};
extern "C" void ComponentAdvanceAndUpdate(Component *obj, int arg1) {
  u8 *self = (u8 *)obj;
  u8 *base = (self + (*(int **)self)[-3]);
  if (base[20])
    return;
  *(int *)(base + 28) = arg1;
  base = (self + (*(int **)self)[-3]);
  *(int *)(base + 24) += *(int *)(base + 28);
  obj->slot6();
  obj->slot5();
  obj->slot7();
  ++*(int *)((self + (*(int **)self)[-3]) + 32);
}
