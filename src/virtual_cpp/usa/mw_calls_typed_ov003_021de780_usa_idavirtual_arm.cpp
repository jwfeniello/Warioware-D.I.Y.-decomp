/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneAndDispatchVirtual ov003_021de780_usa_idavirtual
#define UpdateMenuTextScroll target_020437b0
/* NAMES END */
typedef unsigned int u32;

struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void invoke(u32);
};
extern "C" unsigned char UpdateMenuTextScroll(...);

extern "C" void  UpdateSceneAndDispatchVirtual(void *a1)
{
  UpdateMenuTextScroll((char *)a1 + 9192);
  ((VirtualInterface0 *)((char *)a1 + 56))->invoke(*(u32 *)((char *)a1 + *(u32 *)(*(u32 *)a1 - 12) + 28));
}

