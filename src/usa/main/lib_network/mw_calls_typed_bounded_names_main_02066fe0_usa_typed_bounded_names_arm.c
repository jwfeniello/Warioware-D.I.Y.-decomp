/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiGetProfile main_02066fe0_usa_typed_bounded_names
#define TableLookup target_0204fe2c
/* NAMES END */
typedef unsigned int u32;

extern int TableLookup();

int  gpiGetProfile(void **a1, int a2, void **a3)
{
  u32 *v3; 
  void *v5; 
  int v7[8]; 

  v3 = *a1;
  v7[0] = a2;
  v5 = (void *)TableLookup(v3[370], (int)v7);
  if ( a3 != 0 )
    *a3 = v5;
  return v5 != 0;
}

