/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWorkCreationTitle main_02037518_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define DrawSpriteText_0203753c target_0203753c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gSaveManagerHigh[];
extern void DrawSpriteText_0203753c();

void  DrawWorkCreationTitle(void *a1)
{
  int *v1; 

  v1 = (int *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 28);
  *(u8 *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 52) = 0;
  DrawSpriteText_0203753c((int)a1, v1);
}

