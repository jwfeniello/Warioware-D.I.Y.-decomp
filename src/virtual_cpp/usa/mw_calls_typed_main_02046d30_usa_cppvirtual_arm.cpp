/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseTextPanelResources main_02046d30_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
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
extern "C" void FreeHeapLocked(...);

extern "C" void ReleaseTextPanelResources(undefined *arg0)

{
  ReleaseImageBuffer(arg0 + 0xe8);
  ((DispatchSlot9 *)(arg0))->method_9();
  if (*(int *)(arg0 + 0x308) == 0) {
    return;
  }
  FreeHeapLocked();
  *(undefined4 *)(arg0 + 0x308) = 0;
  return;
}

