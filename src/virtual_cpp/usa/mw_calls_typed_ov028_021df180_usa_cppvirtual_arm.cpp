/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneBuffers ov028_021df180_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define FreeDynamicBuffer target_020079c0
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
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void FreeDynamicBuffer(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroySceneWidgetResources(...);

extern "C" void ReleaseSceneBuffers(undefined *arg0)

{
  DestroySceneWidgetResources(arg0);
  ReleaseImageBuffer(arg0 + 0x24d8);
  ReleaseTileBuffer(arg0 + 0x2500);
  FreeDynamicBuffer(arg0 + 0x2514);
  ((DispatchSlot9 *)((arg0 + 0x38)))->method_9();
  if (*(int *)(arg0 + 0x24c8) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x24c8));
    *(undefined4 *)(arg0 + 0x24c8) = 0;
  }
  if (*(int *)(arg0 + 0x24cc) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x24cc));
    *(undefined4 *)(arg0 + 0x24cc) = 0;
  }
  if (*(int *)(arg0 + 0x3254) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x3254));
    *(undefined4 *)(arg0 + 0x3254) = 0;
  }
  if (*(int *)(arg0 + 0x3248) == 0) {
    return;
  }
  FreeHeapLocked(*(int *)(arg0 + 0x3248));
  *(undefined4 *)(arg0 + 0x3248) = 0;
  return;
}

