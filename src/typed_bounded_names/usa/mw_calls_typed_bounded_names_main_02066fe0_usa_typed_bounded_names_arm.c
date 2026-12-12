/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupHashTableEntry target_0204fe2c
/* NAMES END */
typedef unsigned int u32;

extern int LookupHashTableEntry();

int  main_02066fe0_usa_typed_bounded_names(void **a1, int a2, void **a3)
{
  u32 *v3; 
  void *v5; 
  int v7[8]; 

  v3 = *a1;
  v7[0] = a2;
  v5 = (void *)LookupHashTableEntry(v3[370], (int)v7);
  if ( a3 != 0 )
    *a3 = v5;
  return v5 != 0;
}

