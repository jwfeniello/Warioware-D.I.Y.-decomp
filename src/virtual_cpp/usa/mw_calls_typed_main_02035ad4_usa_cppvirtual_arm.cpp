/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneWidgetResources main_02035ad4_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define DestroyTextControl target_02043798
#define ResetWidgetSubObjects target_02044530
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
extern "C" void ReleaseTileBuffer(...);
extern "C" void DestroyTextControl(...);
extern "C" void ResetWidgetSubObjects(...);

extern "C" void DestroySceneWidgetResources(int slot_0)

{

  
  ReleaseImageBuffer((undefined *)(slot_0 + 0x233c));
  ReleaseImageBuffer((undefined *)(slot_0 + 0x2364));
  ReleaseTileBuffer((undefined *)(slot_0 + 0x238c));
  ((DispatchSlot9 *)((slot_0 + 0x19c)))->method_9();
  DestroyTextControl((undefined *)(slot_0 + 0x23e8));
  ResetWidgetSubObjects((undefined *)(slot_0 + 0xedc));
  if (*(int *)(slot_0 + 0x110) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(slot_0 + 0x110) = 0;
  }
  if (*(int *)(slot_0 + 0x114) == 0) {
    return;
  }
  FreeHeapLocked();
  *(undefined4 *)(slot_0 + 0x114) = 0;
  return;
}

