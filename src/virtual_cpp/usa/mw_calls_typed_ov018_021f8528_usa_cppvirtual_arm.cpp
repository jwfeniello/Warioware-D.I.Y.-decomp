/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetArrangementState ov018_021f8528_usa_cppvirtual
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int undefined4;
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseTileBuffer(...);

extern "C" void ResetArrangementState(void *arg0)

{
  ((DispatchSlot9 *)(arg0))->method_9();
  ReleaseTileBuffer((void *)((int)arg0 + 0xec));
  *(undefined4 *)((int)arg0 + 0x3560) = 0;
  *(undefined4 *)((int)arg0 + 0x3564) = 0;
  *(undefined4 *)((int)arg0 + 0x3568) = 0;
  *(undefined4 *)((int)arg0 + 0x356c) = 0;
  *(undefined4 *)((int)arg0 + 0x3580) = 0;
  *(undefined4 *)((int)arg0 + 0x3584) = 0;
  *(undefined4 *)((int)arg0 + 0x3588) = 0;
  *(undefined4 *)((int)arg0 + 0x358c) = 0;
  return;
}

