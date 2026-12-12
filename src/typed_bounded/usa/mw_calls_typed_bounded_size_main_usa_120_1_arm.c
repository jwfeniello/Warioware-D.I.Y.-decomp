/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearResourceSlotTables main_0200c25c_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;

void  ClearResourceSlotTables(int *a1)
{
  int i; 
  int *v2; 

  for ( i = 0; i < 61; ++i )
  {
    a1[i] = 0;
    v2 = &a1[i];
    v2[61] = 0;
    v2[122] = 0;
    v2[183] = 0;
  }
}

