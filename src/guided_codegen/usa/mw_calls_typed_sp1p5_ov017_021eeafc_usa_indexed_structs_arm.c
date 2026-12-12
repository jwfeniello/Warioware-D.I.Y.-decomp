/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateZoomIndicatorScale ov017_021eeafc_usa_indexed_structs
#define LinearInterpolate target_0200c4b8
#define SetWidgetSpritePriority target_0200a90c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;

extern int LinearInterpolate();
extern void SetWidgetSpritePriority();
extern void SetControlVisibility();

void  UpdateZoomIndicatorScale(void *a1)
{
  int v2; 
  int v3; 

  v2 = *((int *)a1 + 20247) >> 12;
  SetControlVisibility((char *)a1 + 80976, v2 - 12 >= 0);
  if ( v2 - 12 >= 0 )
  {
    v3 = LinearInterpolate(v2 - 12, 0, 8, 0x2000, 4096);
    if ( v2 - 12 >= 8 )
      v3 = 4096;
    u32 *scale=(u32 *)((char *)a1+81176);
    scale[3] = v3;
    scale[4] = v3;
    SetWidgetSpritePriority(scale);
  }
}
