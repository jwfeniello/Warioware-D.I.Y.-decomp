/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallMember38Virtual08A_021e24c4 ov018_021e24c4_usa_cppvirtual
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

extern "C" void CallMember38Virtual08A_021e24c4(void *arg0)

{
  ((DispatchSlot8 *)(((int)arg0 + 0x38)))->method_8();
  return;
}

