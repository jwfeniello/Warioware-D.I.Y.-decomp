/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCategorySelectionScreen ov008_021dfd6c_usa_OpenCategorySelectionScreen
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define EnableButtonAndRefresh target_0200e47c
#define LoadScreenTilemap target_02009380
#define SetEntryAnimation target_02011960
#define gPalettes target_021a0a6c
#define gSaveManager target_021a2d24
#define SetControlPositionAndRefresh target_0200ef44
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define gMessageBank target_021a2760
#define gSubBg1 target_021a0b34
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ResetScreenSettings target_02003b50
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowControlWithParams target_02012198
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define PlaySoundEffect target_02005ba4
#define IsStorageFlag2Clear target_02039df4
#define InitSceneMessageWindow target_02038de4
#define LoadCharacterGraphicsFile target_020088e0
#define ApplyDisplaySettings target_02003e9c
#define GetMessageString target_0200c3cc
#define FillTilemapRange target_02008e20
#define LoadBgPaletteSlot target_020085c0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
struct Pair {
  int words[2];
};
extern "C" {
extern u8 gPalettes[];
extern u8 target_021e5da8[];
extern u8 target_020ca010[];
extern u8 target_021a0b48[];
extern u8 target_021e63d0[];
extern u8 gMessageBank[];
extern u8 gSubBg1[];
extern u8 target_021e5da6[];
extern u8 gBgLayers[];
extern u8 gSaveManagerHigh[];
extern u8 gSaveManager[];
extern u8 target_021a0b20[];
extern u8 target_021e63f0[];
extern u8 target_021e6400[];
extern u8 gNoCallback[];
extern u8 target_021e63a4[];
extern u8 target_021e6410[];
extern u8 target_021e63b0[];
extern u8 gScreens[];
extern u8 target_0219f010[];
extern int target_021a2c34;
void ResetScreenSettings(u8 *);
void LoadScreenTilemap(u8 *, u8 *, int, int);
void SetAnimationActive(u8 *, int);
void CheckFileExistsWhenIdle(u8 *, int);
void StartScreenFadeOnce(u8 *, int);
void SetControlPositionAndRefresh(u8 *, int, int);
void SetControlVisibility(u8 *, int);
int GetSpriteShapeSizeIndex(int);
void SetEntryAnimation(u8 *, int, int);
void CommitSaveWithWorkerSync(u8 *);
void ShowControlWithParams(u8 *, int, int, int, int);
void LoadTwoResources(u8 *);
void ResetMenuSoundState(u8 *, int);
void PlaySoundEffect(u8 *, int);
int IsStorageFlag2Clear();
void InitSceneMessageWindow(u8 *, u8 *);
void LoadSceneResourceDefault(u8 *, u8 *, int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void ApplyDisplaySettings(u8 *);
void EnableButtonAndRefresh(u8 *);
u8 *GetMessageString(u8 *, int);
void FillTilemapRange(u8 *, int);
void LoadBgPaletteSlot(int, int);
}

extern "C" void OpenCategorySelectionScreen(u8 *s) {
  s32 temp_r3;
  s32 temp_r3_2;
  s32 var_r3;

  if (*(u8 *)(gSaveManagerHigh + 0xB08) != 0) {
    CommitSaveWithWorkerSync(gSaveManager);
  }
  ResetScreenSettings(gScreens);
  *(s32 *)(gScreens + 0x10) = 0x11;
  *(s32 *)(gScreens + 0x138) = 0x17;
  *(s32 *)(gScreens + 0x14C) = 1;
  *(s32 *)(gScreens + 0x158) = 4;
  *(s32 *)(gScreens + 0x170) = 1;
  *(s32 *)(gScreens + 0x18C) = 2;
  *(s32 *)(gScreens + 0x190) = 1;
  *(s32 *)(gScreens + 0x194) = 0;
  *(s32 *)(gScreens + 0x1E8) = 8;
  ApplyDisplaySettings(gScreens);
  LoadTwoResources(target_021e63a4);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + gPalettes,
                  target_021e63b0, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + gPalettes,
                  target_021e63b0, 0);
  LoadCharacterGraphicsFile(0x34, target_021e63d0, 0, 1);
  LoadScreenTilemap(gBgLayers, target_021e63f0, 0, 0);
  LoadScreenTilemap(target_021a0b20, target_021e6400, 0, 0);
  LoadScreenTilemap(target_021a0b48, target_021e6410, 0, 0);
  FillTilemapRange(gSubBg1, 0U);
  LoadBgPaletteSlot(0x25, 0);
  u8 *save = gSaveManager;
  for (; target_021a2c34 < 3; ++target_021a2c34) {
    if ((save + target_021a2c34)[0x6b6])
      break;
  }
  if (target_021a2c34 == 3) {
    target_021a2c34 = 0;
    SetControlVisibility(s + 0x22B94, 0);
  }
  temp_r3 = target_021a2c34 << 6;
  SetControlPositionAndRefresh(((target_021a2c34 * 0x170) + (s + 0x22744)),
                  *(short *)(target_021e5da6 + temp_r3),
                  *(short *)(target_021e5da8 + temp_r3));
  temp_r3_2 = target_021a2c34 << 6;
  SetControlPositionAndRefresh(s + 0x22B94, *(short *)(target_021e5da6 + temp_r3_2),
                  *(short *)(target_021e5da8 + temp_r3_2));
  SetEntryAnimation(s + 0x22E74, 0, 0);
  SetEntryAnimation(s + 0x22FE4, 0, 0);
  SetEntryAnimation(s + 0x23154, 0, 0);
  EnableButtonAndRefresh(s + 0x22D04);
  EnableButtonAndRefresh(s + 0x22E74);
  EnableButtonAndRefresh(s + 0x22FE4);
  EnableButtonAndRefresh(s + 0x23154);
  SetAnimationActive(s + 0x22D04, 0);
  SetAnimationActive(s + 0x22E74, 0);
  SetAnimationActive(s + 0x22FE4, 0);
  SetAnimationActive(s + 0x23154, 0);
  SetControlVisibility(s + 0x2266C, 1);
  SetControlVisibility(s + 0x23714, 0);
  SetControlVisibility(s + 0x24A9C, 0);
  SetControlVisibility(s + 0x252A4, 0);
  SetControlVisibility(s + 0x273F4, 0);
  SetControlVisibility(s + 0x2A5AC, 0);
  SetControlVisibility(s + 0x2EB84, 0);
  SetControlVisibility(s + 0x2F7DC, 0);
  ShowControlWithParams(s + 0x2FA44, 1, 0x10, 1, 1U);
  *(Pair *)(s + 0x2faf8) = *(Pair *)gNoCallback;
  CheckFileExistsWhenIdle(target_020ca010, 0x15);
  if (IsStorageFlag2Clear() != 0) {
    StartScreenFadeOnce(target_020ca010, 0x150);
    PlaySoundEffect(s + 0x2265c, 0x139);
  } else {
    ResetMenuSoundState(target_020ca010, 16);
  }
  InitSceneMessageWindow(s,
                  GetMessageString(gMessageBank, target_021a2c34 + 0x40006));
  *(s32 *)(target_0219f010 + 0xD8) = 0x1E;
  *(s8 *)(target_0219f010 + 0xD3) = 1;
}
