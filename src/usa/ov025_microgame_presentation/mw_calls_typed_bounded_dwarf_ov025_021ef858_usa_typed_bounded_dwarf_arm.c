/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSpriteTileResource ov025_021ef858_usa_typed_bounded_dwarf
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int GetSpriteShapeSizeIndex();
extern int LoadSceneBackgroundCharData();
extern int LoadTileResourceAt();
extern u8 gPalettes[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 gSubBg1[];
extern u8 target_021a0b48[];
extern u8 target_021f0c6c[];
extern u8 target_021f727c[];
extern unsigned int LoadPaletteFromBuffer();

void  LoadSpriteTileResource(void *a1)
{
  int v2; 
  int v3; 

  v2 = GetSpriteShapeSizeIndex(20);
  LoadPaletteFromBuffer((char *)((void *)gPalettes) + 12 * v2, ((void *)target_021f0c6c), 0);
  v3 = GetSpriteShapeSizeIndex(36);
  LoadPaletteFromBuffer((char *)((void *)gPalettes) + 12 * v3, ((void *)target_021f0c6c), 0);
  LoadSceneBackgroundCharData(53, ((void *)target_021f727c), 0, 1);
  LoadTileResourceAt((int)((void *)gMainBg1), 0, (int)a1 + 272612);
  LoadTileResourceAt((int)((void *)gSubBg1), 0, (int)a1 + 272632);
  LoadSceneBackgroundCharData(54, ((void *)target_021f727c), 0, 1);
  LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 272572);
  LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 272592);
}

