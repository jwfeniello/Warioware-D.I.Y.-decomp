/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtual08And0C main_02001490_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
struct DispatchSlot2 {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};

extern "C" void CallVirtual08And0C(undefined *arg0)

{
  ((DispatchSlot2 *)(arg0))->method_2();
  ((DispatchSlot3 *)(arg0))->method_3();
  return;
}

