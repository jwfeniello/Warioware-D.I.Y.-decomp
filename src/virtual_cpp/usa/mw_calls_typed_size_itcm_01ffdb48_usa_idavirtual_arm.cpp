/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderAllMicrogameObjects itcm_01ffdb48_usa_idavirtual
#define CountActiveMicrogameObjects target_020313b4
#define GetMicrogameObjectSlotOrder target_02031618
#define DrawMicrogameObjectFrame target_01ffdbdc
/* NAMES END */
typedef unsigned int u32;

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
    virtual void method_10();
    virtual void invoke(int, int);
};
struct VirtualInterface1 {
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
    virtual void invoke(int, u32);
};
extern "C" int CountActiveMicrogameObjects(...);
extern "C" signed char GetMicrogameObjectSlotOrder(...);
extern "C" void DrawMicrogameObjectFrame(...);

extern "C" void  RenderAllMicrogameObjects(void **a1)
{
  int i; 
  int j; 
  int k; 
  void *v5; 
  int v6; 

  for ( i = 0; i < 15; ++i )
    DrawMicrogameObjectFrame(a1, i);
  for ( j = 0; j < 15; ++j )
    ((VirtualInterface1 *)(a1[1]))->invoke(j, 0);
  for ( k = 0; k < CountActiveMicrogameObjects((int)*a1); ++k )
  {
    v5 = a1[1];
    v6 = GetMicrogameObjectSlotOrder((int)*a1, k);
    ((VirtualInterface0 *)(v5))->invoke(v6, k + 1);
  }
}

