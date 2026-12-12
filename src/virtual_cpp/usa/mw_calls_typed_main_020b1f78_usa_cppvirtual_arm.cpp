/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRefAndDestroy main_020b1f78_usa_cppvirtual
#define ReleaseRefCounted target_020b1fa8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" s32 ReleaseRefCounted(...);

extern "C" int ReleaseRefAndDestroy(int arg0)

{
  int iVar1;
  
  iVar1 = *(int *)(arg0 + 4) + -1;
  *(int *)(arg0 + 4) = iVar1;
  if (iVar1 == 0) {
    ((DispatchSlot3 *)(arg0))->method_3();
    iVar1 = ReleaseRefCounted(arg0);
    return iVar1;
  }
  return arg0;
}

