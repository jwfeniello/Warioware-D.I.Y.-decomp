/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSongArrangementResources ov018_021eeb3c_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define SetBgLayersVisibility_021f4430 target_021f4430
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 gMessageBank[];
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeHeapLocked(...);
extern "C" void ReleaseTileBuffer(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroySceneWidgetResources(...);
extern "C" void SetBgLayersVisibility_021f4430(...);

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
extern "C" void ReleaseSongArrangementResources(undefined *arg0)

{
  SetBgLayersVisibility_021f4430((int)arg0, 16);
  DestroySceneWidgetResources((int)arg0);
  ReleaseImageBuffer((unsigned int *)arg0 + 2358);
  ReleaseTileBuffer((int)arg0 + 9472);
  ReleaseTileBuffer((int)arg0 + 9492);
  ReleaseTileBuffer((int)arg0 + 9512);
  ReleaseTileBuffer((int)arg0 + 9532);
  ReleaseTileBuffer((int)arg0 + 9552);
  ReleaseTileBuffer((int)arg0 + 9572);
  ((DispatchSlot9 *)((arg0 + 0x38)))->method_9();
  if (*(int *)(arg0 + 0x24c8) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x24c8));
    *(undefined4 *)(arg0 + 0x24c8) = 0;
  }
  if (*(int *)(arg0 + 0x24cc) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x24cc));
    *(undefined4 *)(arg0 + 0x24cc) = 0;
  }
  FreeResourceSlot(((void *)gMessageBank), 22);
  FreeResourceSlot(((void *)gMessageBank), 23);
  FreeResourceSlot(((void *)gMessageBank), 19);
  return;
}