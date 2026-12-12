/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferSceneEvent main_020273c0_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

struct DispatchSlot2 {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
extern "C" s32 target_021e0aa8(...);

extern "C" int HandleTransferSceneEvent(int arg0,int arg1)

{
  int iVar1;
  
  if (arg1 == 7) {
    target_021e0aa8();
  }
  iVar1 = ((DispatchSlot2 *)(arg0))->method_2(arg1);
  return iVar1;
}

