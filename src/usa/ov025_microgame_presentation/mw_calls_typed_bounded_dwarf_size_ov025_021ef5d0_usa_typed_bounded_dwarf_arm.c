/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneSpriteTiles ov025_021ef5d0_usa_typed_bounded_dwarf
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define CopyTilemapRectangle target_0200906c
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
extern u8 target_021f098c[];
extern u8 target_021f0e10[];
extern unsigned int LoadPaletteFromBuffer();
extern void CopyTilemapRectangle();

void  LoadSceneSpriteTiles(void *a1)
{
  int v2; 
  int v3; 

  v2 = GetSpriteShapeSizeIndex(20);
  LoadPaletteFromBuffer((char *)((void *)gPalettes) + 12 * v2, ((void *)target_021f098c), 0);
  v3 = GetSpriteShapeSizeIndex(36);
  LoadPaletteFromBuffer((char *)((void *)gPalettes) + 12 * v3, ((void *)target_021f098c), 0);
  LoadSceneBackgroundCharData(53, ((void *)target_021f0e10), 0, 1);
  CopyTilemapRectangle(((void *)gMainBg1), 0, 0, 0x40u, 0x18u, (char *)a1 + 272292, 0, 0);
  CopyTilemapRectangle(((void *)gSubBg1), 0, 0, 0x40u, 0x18u, (char *)a1 + 272312, 0, 0);
  LoadSceneBackgroundCharData(54, ((void *)target_021f0e10), 0, 1);
  if ( *((u8 *)a1 + 282592) != 0 )
  {
    LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 272492);
    LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 272512);
  }
  else
  {
    LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 272332);
    LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 272352);
  }
}

