/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTouchHistoryEntry main_02005950_usa_value_pairs
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020b7500[];

unsigned short * GetTouchHistoryEntry(void *a1, int a2)
{
  int v2; 
  int v3; 
  int i; 

  if ( *((u32 *)a1 + 517) == 1 && (v2 = *((u32 *)a1 + 519)) != 0 )
  {
    v3 = *((u32 *)a1 + 520) - a2;
    if (v3 >= 0) return (unsigned short *)(v2 + 8 * v3);
    return (unsigned short *)target_020b7500;
  }
  else
  {
    for ( i = *(u32 *)a1 - a2; i < 0; i += 256 )
      ;
    while ( i >= 256 )
      i -= 256;
    return (unsigned short *)(((char *)a1 + 8) + 8 * i);
  }
}
