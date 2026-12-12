/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAllBackgroundLayers main_02009bc8_usa_typed_bounded_dwarf
#define gBgLayers target_021a0ad0
#define FillBackgroundLayerDma target_02008e38
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gBgLayers[];
extern void FillBackgroundLayerDma();

void  ResetAllBackgroundLayers(int *a1)
{
  int i; 
  unsigned short *v2; 

  for ( i = 0; i < 8; ++i )
  {
    v2 = (unsigned short *)((char *)((void *)gBgLayers) + 20 * i);
    FillBackgroundLayerDma(v2, 0, 0, v2[4]);
    *((u8 *)v2 + 16) = 1;
  }
}

