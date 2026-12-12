/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchTouchToHandler main_02032e20_usa_idavirtual
#define GetTouchPosition target_020059b4
#define GetInputStateByte810 target_020059d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct VirtualInterface0 {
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
    virtual int invoke(int, u32);
};
extern "C" u8 target_020c97d8[];
extern "C" unsigned int GetInputStateByte810(...);
extern "C" unsigned short * GetTouchPosition(...);

extern "C" int  DispatchTouchToHandler(void *a1)
{
  short v3; 
  unsigned short *v4; 
  short v5; 
  int v6; 
  unsigned short *v7; 

  if ( GetInputStateByte810((unsigned int)((void *)target_020c97d8)) == 0 )
    return 0;
  v3 = *((u16 *)a1 + 10);
  v4 = GetTouchPosition(((void *)target_020c97d8));
  v5 = *((u16 *)a1 + 11);
  v6 = (short)(*v4 - v3);
  v7 = GetTouchPosition(((void *)target_020c97d8));
  return ((VirtualInterface0 *)(a1))->invoke(v6, (short)(v7[1] - v5));
}

