/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseTextKeyboardResources main_0203dc58_usa_cppvirtual
#define gSaveManager target_021a2d24
#define FreeHeapLocked target_0200274c
#define CloseSceneFileAndWaitDevice target_0202c1a4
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
extern "C" u8 gSaveManager[];
extern "C" u8 target_021a5d24[];
extern "C" void FreeHeapLocked(...);
extern "C" void CloseSceneFileAndWaitDevice(...);

extern "C" void ReleaseTextKeyboardResources(undefined *arg0)

{
  CloseSceneFileAndWaitDevice((undefined *)((u32)gSaveManager),(undefined *)((u32)target_021a5d24));
  ((DispatchSlot9 *)(arg0))->method_9();
  if (*(int *)(arg0 + 0x99e0) == 0) {
    return;
  }
  FreeHeapLocked();
  *(undefined4 *)(arg0 + 0x99e0) = 0;
  return;
}

