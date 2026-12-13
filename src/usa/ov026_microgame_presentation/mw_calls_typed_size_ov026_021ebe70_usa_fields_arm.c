/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneTileResources_021ebe70 ov026_021ebe70_usa_fields
#define SetControlVisibility target_0200ea20
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 gScreens[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021ed1c0[];
extern u8 target_021ed1d8[];
extern void LoadSceneBackgroundCharData();
extern void LoadTileResourceAt();
extern void SetControlVisibility();

void LoadSceneTileResources_021ebe70(undefined *arg0)

{
  int iVar1;
  
  (*(u32 *)(gScreens+0x194)) = 1;
  SetControlVisibility(arg0 + 0x42ff4,0);
  iVar1 = 0;
  do {
    SetControlVisibility(((arg0 + 0x43444) + iVar1 * 0x170),0);
    SetControlVisibility(((arg0 + 0x43724) + iVar1 * 0x170),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  SetControlVisibility(arg0 + 0x43164,0);
  iVar1 = 0;
  do {
    SetControlVisibility(((arg0 + 0x425e4) + iVar1 * 0x170),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  if (*(int *)(arg0 + 0x43e58) != -1) {
    SetControlVisibility(arg0 + 0x43b74,0);
  }
  iVar1 = 0;
  do {
    SetControlVisibility(((arg0 + 0x425e4) + iVar1 * 0x170),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  LoadSceneBackgroundCharData(0x16,*(undefined **)(*(int *)(arg0 + 0x43e54) * 4 + ((u32)target_021ed1d8)),0,1);
  LoadTileResourceAt((undefined *)((u32)target_021a0af8),0,arg0 + 0x425b4);
  LoadSceneBackgroundCharData(0x26,*(undefined **)(*(int *)(arg0 + 0x43e54) * 4 + ((u32)target_021ed1c0)),0,1);
  LoadTileResourceAt((undefined *)((u32)target_021a0b48),0,arg0 + 0x425c8);
  return;
}

