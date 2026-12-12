/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSavedModeSelector ov012_021e4108_usa_OpenSavedModeSelector
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define MoveControlToControl target_0200ef78
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define gPalettes target_021a0a6c
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], target_021ef1d0[], target_021ef33c[],
    gBgLayers[];
void SetControlVisibility(u8 *, int), CloseControlIfOpen(u8 *),
    SetAnimationActive(u8 *, int), MoveControlToControl(u8 *, u8 *),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int);
}
extern "C" {
extern u8 gPalettes[], gFont[], target_021ef1c0[],
    target_021cb850[];
}

extern "C" void OpenSavedModeSelector(u8 *scene) {
  scene[88] &= ~128;
  SetControlVisibility(scene + 10388, 0);
  SetControlVisibility(scene + 39292, 0);
  SetControlVisibility(scene + 97732, 0);
  SetControlVisibility(scene + 99052, 1);
  SetControlVisibility(scene + 12108, 0);
  SetControlVisibility(scene + 14748, 0);
  SetControlVisibility(scene + 15700, 0);
  scene[0x2f6c] |= 128;
  CloseControlIfOpen(scene + 0x18984);
  SetAnimationActive(scene + 0x18984, 1);
  CloseControlIfOpen(scene + 0x18af4);
  SetAnimationActive(scene + 0x18af4, 1);
  int mode = (*(u8 **)(gSaveManagerHigh + 0xb2c))[0xe605];
  *(int *)(scene + 0x1e824) = mode;
  MoveControlToControl(scene + 0x18814,
                  scene + 0x183c4 + *(int *)(scene + 0x1e824) * 368);
  LoadTwoResources(target_021ef1d0);
  LoadScreenTilemap(gBgLayers, target_021ef33c, 0, 0);
}
