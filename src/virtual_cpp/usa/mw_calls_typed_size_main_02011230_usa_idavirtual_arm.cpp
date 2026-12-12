/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveEntryByPointer main_02011230_usa_idavirtual
#define GetEntryAt target_0201168c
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
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void invoke(unsigned int);
};
extern "C" void * GetEntryAt(...);

extern "C" int  RemoveEntryByPointer(void *a1, int a2)
{
  unsigned int i; 

  for ( i = 0; i < *((u32 *)a1 + 51); ++i )
  {
    if ( GetEntryAt(a1, i) == (void *)a2 )
    {
      ((VirtualInterface0 *)(a1))->invoke(i);
      return a2;
    }
  }
  return 0;
}

