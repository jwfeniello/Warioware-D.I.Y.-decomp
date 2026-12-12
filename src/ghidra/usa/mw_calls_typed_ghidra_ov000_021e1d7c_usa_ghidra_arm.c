/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScreenGraphicsByIndex ov000_021e1d7c_usa_ghidra
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define gPalettes target_021a0a6c
#define LoadTwoResources target_0200136c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern s32 GetSpriteShapeSizeIndex();
extern u32 LoadPaletteFile_02007a6c();
extern u8 gPalettes[];
extern u8 target_021e2020[];
extern u8 target_021e2024[];
extern u8 target_021e2028[];
extern u8 target_021e2f9c[];
extern u8 target_021e3424[];
extern void LoadTwoResources();

void LoadScreenGraphicsByIndex(undefined *arg0,int arg1,int arg2)

{
  int iVar1;
  int iVar2;
  
  LoadTwoResources((undefined *)((u32)target_021e3424));
  iVar1 = GetSpriteShapeSizeIndex(arg1);
  iVar2 = arg2 * 0xc;
  LoadPaletteFile_02007a6c((undefined *)(iVar1 * 0xc + ((u32)gPalettes)),*(undefined **)(arg2 * 4 + ((u32)target_021e2f9c)),
                *(int *)(&(*(u8 *)target_021e2020) + iVar2) << 5,*(int *)(&(*(u8 *)target_021e2024) + iVar2) << 5,
                *(int *)(&(*(u8 *)target_021e2028) + iVar2) << 5);
  return;
}

