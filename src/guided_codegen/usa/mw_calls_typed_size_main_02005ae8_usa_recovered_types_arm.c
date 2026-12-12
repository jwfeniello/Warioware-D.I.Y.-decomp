/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTouchPlayback main_02005ae8_usa_recovered_types
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

void  StartTouchPlayback(void *a1, int a2, int a3, int a4, int a5, int a6)
{
  int i; 
  int v7; 
  unsigned short v8; 
  int v9; 

  for ( i = 0; i < a3; ++i )
  {
    v7 = 8 * i;
    v8 = *(u16 *)(a2 + 8 * i);
    v9 = a2 + 8 * i;
    *(u16 *)(a2 + v7) = v8 + a5;
    *(u16 *)(v9 + 2) += a6;
  }
  *((u32 *)a1 + 519) = a2;
  *((u32 *)a1 + 520) = 0;
  *((u32 *)a1 + 521) = a3;
  *((u32 *)a1 + 522) = a4;
  *((u32 *)a1 + 517) = 1;
}
