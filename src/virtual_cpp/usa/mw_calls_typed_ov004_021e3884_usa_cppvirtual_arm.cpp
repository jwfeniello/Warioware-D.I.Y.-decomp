/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuSceneLayout ov004_021e3884_usa_cppvirtual
#define UpdateMenuTextScroll target_020437b0
#define RefreshMenuSceneLayoutEntries target_021e38d4
#define UpdateMenuZoomTransition target_021e45d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" u8 UpdateMenuTextScroll(...);
extern "C" u8 target_021a2b5d[];
extern "C" void RefreshMenuSceneLayoutEntries(...);
extern "C" void UpdateMenuZoomTransition(...);

extern "C" void RefreshMenuSceneLayout(undefined *arg0)

{
  UpdateMenuZoomTransition(arg0);
  ((DispatchSlot3 *)((arg0 + 0x38)))->method_3(*(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x1c));
  UpdateMenuTextScroll(arg0 + 0x23e8);
  RefreshMenuSceneLayoutEntries(arg0,(uint)(*(u8 *)target_021a2b5d));
  return;
}

