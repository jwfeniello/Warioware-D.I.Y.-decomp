/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallVirtualSlot3OnMember_021df210 ov020_021df210_usa_idavirtual
/* NAMES END */
typedef unsigned int u32;

struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void invoke(u32);
};

extern "C" void  CallVirtualSlot3OnMember_021df210(void *a1)
{
  ((VirtualInterface0 *)((char *)a1 + 56))->invoke(*(u32 *)((char *)a1 + *(u32 *)(*(u32 *)a1 - 12) + 28));
}

