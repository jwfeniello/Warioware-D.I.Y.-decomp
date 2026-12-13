/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021defc0 ov007_021defc0_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;

/* The control's virtual slots (SceneBase.control at +0x38). */
struct DispatchSlot8 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual int method_8(...);
};

/* Calls virtual slot 8 of the scene's control. */
extern "C" void CallMember38Virtual08_021defc0(void *scene)

{
  ((DispatchSlot8 *)(((int)scene + 0x38)))->method_8();
  return;
}
