/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneTileResources ov025_021eb168_usa_typed
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
/* NAMES END */
typedef unsigned int u32;

extern int GetSpriteShapeSizeIndex();
extern unsigned int LoadPaletteFromBuffer();

void  LoadSceneTileResources()
{
  int v0; 
  int v1; 

  v0 = GetSpriteShapeSizeIndex(20);
  LoadPaletteFromBuffer((char *)((void *)0x21A0A6Cu) + 12 * v0, ((void *)0x21F0B30u), 0);
  v1 = GetSpriteShapeSizeIndex(36);
  LoadPaletteFromBuffer((char *)((void *)0x21A0A6Cu) + 12 * v1, ((void *)0x21F0BACu), 0);
}

