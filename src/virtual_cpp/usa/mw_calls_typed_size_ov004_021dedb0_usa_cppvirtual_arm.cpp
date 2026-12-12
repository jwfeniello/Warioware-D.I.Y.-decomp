/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuWidgetSpriteGroup ov004_021dedb0_usa_cppvirtual
#define AttachChildToVector_02010eb0 target_02010eb0_a2
#define SetSpriteAnimParams target_020118bc_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

struct DispatchSlot14 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual int method_14(...);
};
extern "C" void AttachChildToVector_02010eb0(void *, void *);
extern "C" void SetSpriteAnimParams(void *, s32, s32, s32);

extern "C" void ConfigureMenuWidgetSpriteGroup(void *arg0,int arg1,int *arg2,int arg3,void *arg4,int arg5,int arg6,
                        int arg7)

{
  int *arg0_00;
  int iVar1;
  
  for (iVar1 = 0; iVar1 < arg3; iVar1 = iVar1 + 1) {
    arg0_00 = (int *)(iVar1 * 0x17c + arg1);
    SetSpriteAnimParams(arg0_00,arg5,arg6,arg7);
    ((DispatchSlot14 *)(arg0_00))->method_14(arg2 + iVar1 * 0x10, arg4);
    *(char *)(arg0_00 + 0x2f) = (char)iVar1;
    AttachChildToVector_02010eb0(arg0,arg0_00);
  }
  return;
}

