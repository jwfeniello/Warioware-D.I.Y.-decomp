/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTileRect itcm_01ff842c_usa_typed
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned int u32;

extern void SetCanvasPixel();

void  FillTileRect(void *a1, int a2, int a3, unsigned int a4, unsigned int a5, int a6)
{
  unsigned int i; 
  unsigned int j; 

  for ( i = 0; i < a5; ++i )
  {
    for ( j = 0; j < a4; ++j )
      SetCanvasPixel(a1, a2 + j, a3 + i, a6);
  }
}

