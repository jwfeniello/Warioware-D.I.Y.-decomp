/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtual3AndDestroyBase ov028_021de934_usa_cppvirtual
#define UpdateTransferCountDisplay target_021df880_a1
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" void UpdateTransferCountDisplay(void *);

extern "C" void CallVirtual3AndDestroyBase(undefined *arg0)

{
  ((DispatchSlot3 *)((arg0 + 0x38)))->method_3(*(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x1c));
  UpdateTransferCountDisplay(arg0);
  return;
}

