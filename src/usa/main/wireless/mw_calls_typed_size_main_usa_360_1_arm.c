/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementChannelTimers main_0201b520_usa_typed
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

void  DecrementChannelTimers(void *a1)
{
  unsigned int i; 
  int v2; 

  for ( i = 0; i < *((u32 *)a1 + 555); ++i )
  {
    v2 = *((u32 *)a1 + i + 491);
    if ( *(u16 *)(v2 + 18) != 0 )
      --*(u16 *)(v2 + 18);
  }
}

