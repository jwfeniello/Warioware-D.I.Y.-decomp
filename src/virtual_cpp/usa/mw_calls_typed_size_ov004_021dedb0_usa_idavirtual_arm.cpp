/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuWidgetSpriteGroup ov004_021dedb0_usa_idavirtual
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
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
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void invoke(int *, void *);
};
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void SetSpriteAnimParams(...);

extern "C" void  ConfigureMenuWidgetSpriteGroup(void *a1, int a2, int *a3, int a4, void *a5, int a6, int a7, int a8)
{
  int i; 
  u8 *v13; 

  for ( i = 0; i < a4; ++i )
  {
    v13 = (u8 *)(a2 + 380 * i);
    SetSpriteAnimParams(v13, a6, a7, a8);
    ((VirtualInterface0 *)(v13))->invoke(&a3[16 * i], a5);
    v13[188] = i;
    AttachChildToVector_02010eb0(a1, v13);
  }
}

