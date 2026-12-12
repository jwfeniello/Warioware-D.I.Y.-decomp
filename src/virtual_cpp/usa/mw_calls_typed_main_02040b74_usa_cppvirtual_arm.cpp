/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneComponentBuffers main_02040b74_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeDynamicBuffer target_020079c0
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char undefined;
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
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeDynamicBuffer(...);
extern "C" void ReleaseTileBuffer(...);

extern "C" void DestroySceneComponentBuffers(undefined *arg0)

{
  arg0[0x1c4] = 0;
  FreeDynamicBuffer(arg0 + 0xdc);
  ReleaseImageBuffer(arg0 + 0xe8);
  ReleaseImageBuffer(arg0 + 0x110);
  ReleaseImageBuffer(arg0 + 0x138);
  ReleaseImageBuffer(arg0 + 0x160);
  ReleaseTileBuffer(arg0 + 0x188);
  ReleaseTileBuffer(arg0 + 0x19c);
  ((DispatchSlot9 *)(arg0))->method_9();
  return;
}

