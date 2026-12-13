/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneSpriteTiles_ov021 ov021_021eab70_usa_typed_bounded_dwarf
#define gScreens target_020c94f4
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gPalettes target_021a0a6c
#define LoadPaletteFromMemory target_02007bac
#define PlaySoundIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int GetSpriteShapeSizeIndex();
extern int LoadSceneBackgroundCharData();
extern int LoadTileResourceAt();
extern u8 gScreens[];
extern u8 gPalettes[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021ed694[];
extern unsigned int LoadPaletteFromMemory();
extern void PlaySoundIfEnabled();
extern void SetControlVisibility();

void  LoadSceneSpriteTiles_ov021(void *a1)
{
  int v2; 
  int v3; 

  (*(u32 *)(gScreens + 0x64)) = 0;
  (*(u32 *)(gScreens + 0x68)) = 1;
  (*(u32 *)(gScreens + 0x6c)) = 2;
  (*(u32 *)(gScreens + 0x120)) = 20;
  (*(u32 *)(gScreens + 0x248)) = 20;
  v2 = GetSpriteShapeSizeIndex(20);
  LoadPaletteFromMemory((char *)((void *)gPalettes) + 12 * v2, (*(u32 *)(target_021ed694 + 0x1c)), 0, 0, 0x40u);
  v3 = GetSpriteShapeSizeIndex(36);
  LoadPaletteFromMemory((char *)((void *)gPalettes) + 12 * v3, (*(u32 *)(target_021ed694 + 0x5c)), 0, 0, 0x40u);
  LoadSceneBackgroundCharData(22, (unsigned int *)(*(u32 *)(target_021ed694 + 0xdc)), 0, 1);
  LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 271668);
  LoadSceneBackgroundCharData(38, (unsigned int *)(*(u32 *)(target_021ed694 + 0x2c)), 0, 1);
  LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 271748);
  *((u16 *)a1 + 141246) = 304;
  *((u16 *)a1 + 141247) = 130;
  SetControlVisibility((char *)a1 + 282472, 1);
  *((u32 *)a1 + 71787) = 0;
  PlaySoundIfEnabled((int)a1 + 266696, 451);
}

