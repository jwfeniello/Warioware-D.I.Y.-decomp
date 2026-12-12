/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWideStringName25 main_02020c24_usa_typed_bounded_names
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

void  CopyWideStringName25(void *a1, int *a2)
{
  int i; 

  if ( a2 != 0 )
  {
    for ( i = 0; i < 25 && *((u16 *)a2 + i) != 0; ++i )
      *((u16 *)a1 + i + 20) = *((u16 *)a2 + i);
    while ( i < 26 )
      *((u16 *)a1 + i++ + 20) = 0;
  }
}

