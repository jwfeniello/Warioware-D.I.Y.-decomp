/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneLayerAndCounters ov014_021deda0_usa_cppvirtual
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" void UpdateSceneLayerScroll(...);
extern "C" void UpdateScrollWithSpeedButton(...);
extern "C" void ScrollBackgroundStep(...);
extern "C" void IncrementCounter(...);

extern "C" void UpdateSceneLayerAndCounters(undefined *arg0)

{
  UpdateSceneLayerScroll();
  ((DispatchSlot3 *)((arg0 + 0x38)))->method_3(*(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x1c));
  UpdateScrollWithSpeedButton(arg0);
  ScrollBackgroundStep(arg0);
  if (*(int *)(arg0 + 0x69a4) == 0) {
    IncrementCounter(arg0,2);
    return;
  }
  return;
}

