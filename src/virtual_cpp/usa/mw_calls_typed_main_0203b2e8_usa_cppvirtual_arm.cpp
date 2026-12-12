/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseWidgetBuffers main_0203b2e8_usa_cppvirtual
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot18 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void method_17();
    virtual int method_18(...);
};
extern "C" void FreeHeapLocked(...);

extern "C" void ReleaseWidgetBuffers(undefined *arg0)

{
  ((DispatchSlot18 *)(arg0))->method_18();
  if (*(int *)(arg0 + 0xd8) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0xd8) = 0;
  }
  if (*(int *)(arg0 + 0xdc) == 0) {
    return;
  }
  FreeHeapLocked();
  *(undefined4 *)(arg0 + 0xdc) = 0;
  return;
}

