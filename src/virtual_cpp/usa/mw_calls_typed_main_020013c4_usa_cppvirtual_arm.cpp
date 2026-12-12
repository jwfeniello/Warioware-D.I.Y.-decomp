/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AccumulateTimerSample main_020013c4_usa_cppvirtual
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
struct DispatchSlot4 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual int method_4(...);
};

extern "C" void AccumulateTimerSample(undefined *arg0,int arg1)

{
  if (arg0[0x14] == '\0') {
    *(int *)(arg0 + 0x1c) = arg1;
    ((DispatchSlot4 *)(arg0))->method_4();
    *(int *)(arg0 + 0x18) = *(int *)(arg0 + 0x18) + *(int *)(arg0 + 0x1c);
    *(int *)(arg0 + 0x20) = *(int *)(arg0 + 0x20) + 1;
    return;
  }
  return;
}

