/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08_021dfd2c ov012_021dfd2c_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;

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

/* Calls virtual function 8 of the scene's control (scene + 0x38,
 * SceneBase.control). */
extern "C" void CallMember38Virtual08_021dfd2c(void *scene)
{
  ((DispatchSlot8 *)(((int)scene + 0x38)))->method_8();
  return;
}

