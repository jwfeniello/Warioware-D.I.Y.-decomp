/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSceneResources_021e009c ov007_021e009c_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define DestroySceneWidgetResources target_02035ad4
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
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroySceneWidgetResources(...);

extern "C" void ShutdownSceneResources_021e009c(undefined *arg0)

{
  DestroySceneWidgetResources();
  ReleaseTileBuffer(arg0 + 0x24d8);
  ((DispatchSlot9 *)((arg0 + 0x38)))->method_9();
  if (*(int *)(arg0 + 0x24c8) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24c8) = 0;
  }
  if (*(int *)(arg0 + 0x24cc) == 0) {
    return;
  }
  FreeHeapLocked();
  *(undefined4 *)(arg0 + 0x24cc) = 0;
  return;
}

