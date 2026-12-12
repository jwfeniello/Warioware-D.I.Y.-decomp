/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtualSetupSequence main_0200dedc_usa_dispatch
/* NAMES END */
typedef unsigned char u8;
struct DispatchObject {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4(int);
  virtual void slot5(int, int);
  virtual void slot6();
  virtual void slot7();
};
extern "C" void CallVirtualSetupSequence(DispatchObject *obj, int value) {
  obj->slot4(value);
  obj->slot5(0, 0);
  obj->slot6();
  obj->slot7();
}
