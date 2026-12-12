/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneAndDispatchVirtual ov003_021de780_usa_cppvirtual
#define UpdateMenuTextScroll target_020437b0_a1
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" u8 UpdateMenuTextScroll(void *);

extern "C" void UpdateSceneAndDispatchVirtual(undefined *arg0)

{
  UpdateMenuTextScroll(arg0 + 0x23e8);
  ((DispatchSlot3 *)((arg0 + 0x38)))->method_3(*(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x1c));
  return;
}

