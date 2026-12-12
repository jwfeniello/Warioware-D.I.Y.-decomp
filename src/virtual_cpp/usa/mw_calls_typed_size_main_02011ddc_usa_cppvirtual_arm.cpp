/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachSpriteWidgetWithCallbacks main_02011ddc_usa_cppvirtual
#define SetSpriteAnimParams target_020118bc
#define AttachWidgetWithCallbacks target_02011c68
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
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
extern "C" void SetSpriteAnimParams(...);
extern "C" void AttachWidgetWithCallbacks(...);

extern "C" void AttachSpriteWidgetWithCallbacks(undefined *arg0,undefined *arg1,undefined *arg2,int arg3,undefined *arg4,int arg5
                  ,int arg6,int arg7)

{
  int iVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < arg3; iVar2 = iVar2 + 1) {
    iVar1 = iVar2 * 0x174;
    SetSpriteAnimParams(arg1 + iVar1,arg5,arg6,arg7);
    ((DispatchSlot14 *)((arg1 + iVar1)))->method_14(arg2 + iVar2 * 0x40, arg4);
    AttachWidgetWithCallbacks((int)arg0,arg1 + iVar1,(undefined *)0x1,0,'\0');
  }
  return;
}

