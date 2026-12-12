/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneResources_021e0f54 ov000_021e0f54_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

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
extern "C" u8 gMessageBank[];
extern "C" void FreeHeapLocked(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroySceneWidgetResources(...);

extern "C" void FreeSceneResources_021e0f54(undefined *arg0)

{
  DestroySceneWidgetResources();
  ((DispatchSlot9 *)((arg0 + 0x38)))->method_9();
  if (*(int *)(arg0 + 0x24c8) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24c8) = 0;
  }
  if (*(int *)(arg0 + 0x24cc) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24cc) = 0;
  }
  if (*(int *)(arg0 + 0x24d8) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24d8) = 0;
  }
  if (*(int *)(arg0 + 0x24dc) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24dc) = 0;
  }
  if (*(int *)(arg0 + 0x2bdc) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x2bdc) = 0;
  }
  FreeResourceSlot((undefined *)((u32)gMessageBank),0x3c);
  return;
}

