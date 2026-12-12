/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCategoryRecordScreen ov008_021e08e0_usa_OpenCategoryRecordScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define SetEntryAnimation target_02011960
#define IsValidArchiveHeader target_0202da58
#define gMessageBank target_021a2760
#define gPalettes target_021a0a6c
#define SetControlPositionAndRefresh target_0200ef44
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define LoadBgPaletteSlot target_020085c0
#define LoadSceneResourceDefault target_02007a58
#define CloseControlIfOpen target_0200e4a4
#define GetSpriteShapeSizeIndex target_02007eb0
#define gMainBg1 target_021a0ae4
#define gSaveManagerHigh target_021cad24
#define gSubBg1 target_021a0b34
#define gNoCallback target_020bfc00
#define LoadCharacterGraphicsFile target_020088e0
#define DrawRecordSlotEntry target_021e3244
#define LoadTwoResources target_0200136c
#define InitSceneMessageWindow target_02038de4
#define DrawEditorPromptBackground target_02038ca0
#define SetAnimationActive target_0200ee2c
#define ShowControlWithParams target_02012198
#define RenderRecordSlotPreviews target_021e2c6c
#define UpdateRecordSlotActions target_021e2f18
#define PushControlAnimationKeyframe target_0200d840
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define ApplyDisplaySettings target_02003e9c
#define SetWidgetPosition target_0200e560
#define RefreshSelectedRecordPreview target_021e2d8c
#define ResetScreenSettings target_02003b50
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
struct Pair {
  int words[2];
};
extern "C" {
struct Bg{u8 pad[16];s8 flag;u8 pad2[3];};extern Bg gBgLayers[8];
extern u8 gMainBg1[];
extern u8 gSaveManagerHigh[];
extern u8 target_021e64d4[];
extern u8 target_021e56f4[];
extern u8 target_0219f010[];
extern u8 gSubBg1[];
extern u8 target_021e63a4[];
extern u8 target_021e5da6[];
extern u8 target_021e56d0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b5c[];
extern u8 gMessageBank[];
extern u8 gScreens[];
extern u8 target_021a0af8[];
extern u8 target_021b5d24[];
extern u8 gPalettes[];
extern u8 target_021e5da8[];
extern u8 target_021e64c4[];
extern u8 target_021a0b48[];
extern u8 gNoCallback[];
extern int target_021a2bf0;
extern int target_021a2bec;
extern int target_021a2c34;
void SetEntryAnimation(u8 *, int, int);
void SetControlPositionAndRefresh(u8 *, int, int);
int IsValidArchiveHeader(u8 *);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void DrawRecordSlotEntry(u8 *);
void LoadTwoResources(u8 *);
void FillTilemapRange(u8 *, int);
void SetControlVisibility(u8 *, int);
void InitSceneMessageWindow(u8 *, u8 *);
void DrawEditorPromptBackground(u8 *, u8 *, u8 *);
void LoadScreenTilemap(u8 *, u8 *, int, int);
void SetAnimationActive(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
void RenderRecordSlotPreviews(u8 *);
void UpdateRecordSlotActions(u8 *);
u8 *GetMessageString(u8 *, int);
void PushControlAnimationKeyframe(u8 *, int);
void UpdateAnimationTimer(u8 *);
void LoadBgPaletteSlot(int, int);
void LoadSceneResourceDefault(u8 *, u8 *, int);
void CloseControlIfOpen(u8 *);
void SetSpriteAnimationIndex(u8 *, int);
int GetSpriteShapeSizeIndex(int);
void ApplyDisplaySettings(u8 *);
void SetWidgetPosition(u8 *, int, int);
void RefreshSelectedRecordPreview(u8 *);
void ResetScreenSettings(u8 *);
}

struct Panel {
  u8 data[36];
  u8 animation[332];
};

extern "C" void OpenCategoryRecordScreen(u8 *s) {
  s32 var_r7;
  s32 temp_r3;
  s32 temp_r3_2;
  u8 *temp_r8;
  s32 var_r2;
  s32 var_r9;

  *(u8 **)(gSaveManagerHigh + 0xB2C) = target_021b5d24;
  ResetScreenSettings(gScreens);
  *(s32 *)(gScreens + 0x10) = 0x17;
  *(s32 *)(gScreens + 0x138) = 0x1F;
  *(s32 *)(gScreens + 0x14C) = 1;
  *(s32 *)(gScreens + 0x158) = 4;
  *(s32 *)(gScreens + 0x188) = 5;
  *(s32 *)(gScreens + 0x18C) = 2;
  *(s32 *)(gScreens + 0x190) = 1;
  *(s32 *)(gScreens + 0x194) = 3;
  *(s32 *)(gScreens + 0x1E8) = 0;
  ApplyDisplaySettings(gScreens);
  LoadTwoResources(target_021e63a4);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + gPalettes,
                  target_021e64c4, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + gPalettes,
                  target_021e64c4, 0);
  LoadCharacterGraphicsFile(0x34, target_021e64d4, 0, 1);
  LoadBgPaletteSlot(0x25, 0);
  LoadBgPaletteSlot(0x27, 0);
  LoadScreenTilemap((u8*)gBgLayers, ((u8 **)target_021e56d0)[target_021a2c34], 0,
                  0);
  LoadScreenTilemap(target_021a0b48, ((u8 **)target_021e56f4)[target_021a2c34], 0,
                  0);
  FillTilemapRange(gMainBg1, 0U);
  FillTilemapRange(target_021a0af8, 0U);
  FillTilemapRange(target_021a0b20, 0U);
  FillTilemapRange(gSubBg1, 0U);
  FillTilemapRange(target_021a0b5c, 0U);
  gBgLayers[1].flag=1;gBgLayers[2].flag=1;gBgLayers[6].flag=1;gBgLayers[7].flag=1;
  temp_r3 = target_021a2c34 << 6;
  SetControlPositionAndRefresh(((target_021a2c34 * 0x170) + (s + 0x22744)),
                  *(short *)(target_021e5da6 + temp_r3),
                  *(short *)(target_021e5da8 + temp_r3));
  temp_r3_2 = target_021a2c34 << 6;
  SetControlPositionAndRefresh(s + 0x22B94, *(short *)(target_021e5da6 + temp_r3_2),
                  *(short *)(target_021e5da8 + temp_r3_2));
  var_r7 = 0;
  do {
    temp_r8 = ((var_r7 + 3) * 0x170) + (s + 0x24B74);
    UpdateAnimationTimer(temp_r8 + 0x24);
    SetWidgetPosition(temp_r8, 0, 0);
    var_r7 += 1;
  } while (var_r7 < 2);
  PushControlAnimationKeyframe(((Panel *)(s + 0x24b74))[target_021a2bec + 3].animation, 3);
  SetControlVisibility(s + 0x2266C, 0);
  SetControlVisibility(s + 0x23714, 0);
  SetControlVisibility(s + 0x24A9C, 1);
  SetEntryAnimation(s + 0x237EC, 0, target_021a2c34 + 1);
  SetAnimationActive(s + 0x237EC, 1);
  CloseControlIfOpen(s + 0x2395C);
  CloseControlIfOpen(s + 0x23ACC);
  SetControlVisibility(s + 0x23DAC, 1);
  SetControlVisibility(s + 0x252A4, 1);
  SetControlVisibility(s + 0x2593C, 0);
  SetControlVisibility(s + 0x273F4, 0);
  SetControlVisibility(s + 0x2A5AC, 0);
  SetControlVisibility(s + 0x2EB84, 0);
  SetControlVisibility(s + 0x2F7DC, 0);
  switch (target_021a2c34) {
  case 1:
    SetControlVisibility(s + 0x2EB84,
                    IsValidArchiveHeader(s + 0x24C8 + (target_021a2bec << 0x10)));
    break;
  case 2:
    SetControlVisibility(s + 0x2F7DC,
                    IsValidArchiveHeader(s + 0x24C8 + (target_021a2bec << 0x10)));
    break;
  }
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  SetSpriteAnimationIndex(s + 0x24714, (s16)(target_021a2bf0 + 0x51));
  var_r9 = 0;
  do {
    if (IsValidArchiveHeader(s + 0x24C8 + (var_r9 << 0x10)) == 0) {
      var_r2 = 1;
    } else {
      var_r2 = 0;
    }
    SetEntryAnimation(((var_r9 * 0x170) + (s + 0x24B74)), 0,
                    (target_021a2c34 * 6) + var_r2);
    var_r9 += 1;
  } while (var_r9 < 2);
  SetEntryAnimation(s + 0x244DC, 0, target_021a2c34);
  ShowControlWithParams(s + 0x2FA44, 1, 0x10, 1, 1U);
  *(Pair *)(s + 0x2faf8) = *(Pair *)gNoCallback;
  RenderRecordSlotPreviews(s);
  RefreshSelectedRecordPreview(s);
  UpdateRecordSlotActions(s);
  DrawRecordSlotEntry(s);
  InitSceneMessageWindow(s,
                  GetMessageString(gMessageBank, target_021a2c34 + 0x40003));
  DrawEditorPromptBackground(s, (s + 0x22528),
                  GetMessageString(gMessageBank, target_021a2c34 + 0x3000B));
  *(s32 *)(target_0219f010 + 0xD8) = 0;
  *(s8 *)(target_0219f010 + 0xD3) = 0;
}