/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWidgetSubObjects main_02044530_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseImageBuffer(...);

extern "C" void ResetWidgetSubObjects(undefined *arg0)

{
  ReleaseImageBuffer(arg0 + 0xd8);
  ReleaseImageBuffer(arg0 + 0x100);
  ReleaseImageBuffer(arg0 + 0x128);
  ReleaseImageBuffer(arg0 + 0x150);
  ((DispatchSlot9 *)(arg0))->method_9();
  *(undefined4 *)(arg0 + 0x1a0) = 0;
  *(undefined4 *)(arg0 + 0x1a4) = 0;
  return;
}

