/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetSpritePriority main_0200a90c_usa_graphics_arguments
#define FX_SinCosTable_ target_020ba9c0
#define _s32_div_f target_020b3f68
#define MTX_ScaleApply22 target_0208f680
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int _s32_div_f();
extern u8 FX_SinCosTable_[];
extern void MTX_ScaleApply22();

void  SetWidgetSpritePriority(void *a1)
{
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  u32 v6[4]; 

  v6[0] = ((signed short *)FX_SinCosTable_)[2 * ((int)*((unsigned short *)a1 + 10) >> 4) + 1];
  v6[1] = ((signed short *)FX_SinCosTable_)[2 * ((int)*((unsigned short *)a1 + 10) >> 4)];
  v6[2] = -((signed short *)FX_SinCosTable_)[2 * ((int)*((unsigned short *)a1 + 10) >> 4)];
  v6[3] = ((signed short *)FX_SinCosTable_)[2 * ((int)*((unsigned short *)a1 + 10) >> 4) + 1];
  MTX_ScaleApply22(v6, (char *)a1 + 124, *((u32 *)a1 + 3), *((u32 *)a1 + 4));
  v2 = *((u32 *)a1 + 3);
  v3 = *((u32 *)a1 + 4);
  if ( v2 >= -10 && v2 <= 10 )
    v2 = 10;
  if ( v3 >= -10 && v3 <= 10 )
    v3 = 10;
  v4 = _s32_div_f(0x1000000, v2);
  v5 = _s32_div_f(0x1000000, v3);
  MTX_ScaleApply22(v6, (char *)a1 + 140, v4, v5);
}
