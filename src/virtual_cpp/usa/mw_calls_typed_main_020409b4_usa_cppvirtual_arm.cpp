/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructResourceWidget main_020409b4_usa_cppvirtual
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructPaletteResource target_0200794c
#define DestructWidgetList_02011b80 target_02011b80
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot20 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void method_17();
    virtual void method_18();
    virtual void method_19();
    virtual int method_20(...);
};
extern "C" M2C_UNK ** DestructPaletteResource(...);
extern "C" M2C_UNK ** DestructWidgetList_02011b80(...);
extern "C" u8 target_020c209c[];
extern "C" void * DestructImageBuffer(...);
extern "C" void * DestructImageBufferC(...);
extern "C" void OperatorDelete_02002878(...);

extern "C" undefined * DestructResourceWidget(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_020c209c);
  ((DispatchSlot20 *)(arg0))->method_20();
  DestructImageBufferC(arg0 + 0x19c);
  DestructImageBufferC(arg0 + 0x188);
  DestructImageBuffer(arg0 + 0x160);
  DestructImageBuffer(arg0 + 0x138);
  DestructImageBuffer(arg0 + 0x110);
  DestructImageBuffer(arg0 + 0xe8);
  DestructPaletteResource(arg0 + 0xdc);
  DestructWidgetList_02011b80(arg0);
  OperatorDelete_02002878(arg0);
  return arg0;
}

