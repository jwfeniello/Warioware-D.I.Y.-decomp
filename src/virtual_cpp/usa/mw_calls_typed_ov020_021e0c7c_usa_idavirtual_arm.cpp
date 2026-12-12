/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneTimerAndScroll ov020_021e0c7c_usa_idavirtual
#define SetSceneTimerFields target_021e089c
#define ResetConditionalScenePosition target_021e4034
#define ResetRecordBuffer_021e4e04 target_021e4e04
/* NAMES END */
typedef unsigned int u32;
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
    virtual void invoke();
};
extern "C" u8 target_020c0b70[];
extern "C" void SetSceneTimerFields(...);
extern "C" void ResetConditionalScenePosition(...);
extern "C" void ResetRecordBuffer_021e4e04(...);

extern "C" void  ResetSceneTimerAndScroll(void *a1)
{
  char *v2; 

  *((u8 *)((u8 *)a1) + 88) &= ~0x80u;
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 9988))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 26244))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 27564))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 27780))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 11308))->invoke();
  ((VirtualInterface0 *)((char *)((u8 *)a1) + 9772))->invoke();
  v2 = (char *)a1;
  if ( a1 != 0 )
    v2 = (char *)((u8 *)a1) + 56;
  *((u32 *)((u8 *)a1) + 2519) = (unsigned int)(v2);
  *((u32 *)((u8 *)a1) + 66686) = 0;
  *((u32 *)((u8 *)a1) + 66687) = 0;
  (*(u32 *)target_020c0b70) = 120;
  ResetRecordBuffer_021e4e04((unsigned int)((u8 *)a1) + 264620);
  *((void **)((u8 *)a1) + 66155) = a1;
  SetSceneTimerFields((unsigned int)((u8 *)a1) + 54848, (*(u32 *)target_020c0b70));
  ResetConditionalScenePosition(a1);
}

