/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructWidget_0200dcd0 main_0200dcd0_usa_cppvirtual
#define InitSoundHandle target_02005b54
#define ConstructAnimation target_0200ccd0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned char undefined;
typedef unsigned int undefined4;
struct DispatchSlot2 {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
extern "C" u8 target_020c06dc[];
extern "C" void * InitSoundHandle(...);
extern "C" void * ConstructAnimation(...);

extern "C" undefined * ConstructWidget_0200dcd0(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_020c06dc);
  ConstructAnimation(arg0 + 0x24);
  InitSoundHandle(arg0 + 0xc0);
  ((DispatchSlot2 *)(arg0))->method_2();
  return arg0;
}

