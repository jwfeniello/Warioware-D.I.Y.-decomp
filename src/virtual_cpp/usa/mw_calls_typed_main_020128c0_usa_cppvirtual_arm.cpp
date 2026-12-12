/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SoundObjectDestructor main_020128c0_usa_cppvirtual
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot18 {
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
    virtual int method_18(...);
};
extern "C" s32 DestroySoundHandle(...);
extern "C" s32 DestroyMemberAt20(...);
extern "C" u8 target_020c085c[];
extern "C" void ** DestroyVectorStorage_02001dd4(...);
extern "C" void OperatorDelete_02002878(...);

extern "C" undefined * SoundObjectDestructor(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_020c085c);
  ((DispatchSlot18 *)(arg0))->method_18();
  DestroyVectorStorage_02001dd4(arg0 + 200);
  DestroySoundHandle(arg0 + 0xc0);
  DestroyMemberAt20(arg0 + 0x24);
  OperatorDelete_02002878(arg0);
  return arg0;
}

