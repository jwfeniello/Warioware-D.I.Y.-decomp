/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021e0840 ov000_021e0840_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;

/* The scene's control (SceneBase.control at 0x38), as far as its vtable is
 * used here. */
struct TitleControl {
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

/* Calls virtual slot 8 of the title scene's control (meaning unknown). */
extern "C" void CallMember38Virtual08_021e0840(void *title)

{
  ((TitleControl *)(((int)title + 0x38)))->method_8();
  return;
}
