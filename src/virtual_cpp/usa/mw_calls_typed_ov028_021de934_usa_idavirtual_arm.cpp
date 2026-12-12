/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtual3AndDestroyBase ov028_021de934_usa_idavirtual
#define UpdateTransferCountDisplay target_021df880
/* NAMES END */
typedef unsigned int u32;

struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void invoke(u32);
};
extern "C" void UpdateTransferCountDisplay(...);

extern "C" void  CallVirtual3AndDestroyBase(void *a1)
{
  ((VirtualInterface0 *)((char *)a1 + 56))->invoke(*(u32 *)((char *)a1 + *(u32 *)(*(u32 *)a1 - 12) + 28));
  UpdateTransferCountDisplay(a1);
}

