/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructWidget_0200dc94 main_0200dc94_usa_cppvirtual
#define InitSoundHandle target_02005b54
#define ConstructAnimation target_0200ccd0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned char undefined;
struct DispatchSlot2 {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
extern "C" u8 target_020c06dc[];
extern "C" void * InitSoundHandle(...);
extern "C" void * ConstructAnimation(...);

extern "C" undefined * ConstructWidget_0200dc94(int * slot_0)

{

  
  *slot_0 = ((u32)target_020c06dc);
  ConstructAnimation((undefined *)(slot_0 + 9));
  InitSoundHandle((undefined *)(slot_0 + 0x30));
  ((DispatchSlot2 *)(slot_0))->method_2();
  return (undefined *)slot_0;
}

