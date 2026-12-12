/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCreatorNameText ov012_021e7594_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define gFont target_021a0a38
#define DrawSpriteText_0203779c target_0203779c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gFont[];
extern u8 gSaveManagerHigh[];
extern void DrawSpriteText_0203779c();

void  DrawCreatorNameText(void *a1)
{
  int v1; 

  v1 = (*(u32 *)(gSaveManagerHigh + 0xb2c));
  *(u8 *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 52) = 0;
  DrawSpriteText_0203779c((char *)a1 + 97948, (char *)(v1 + 28), ((void *)gFont), 18, 2, 3);
}

