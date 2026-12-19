/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpDiyData ov010_021dea88_usa_Function
#define DisplayDecimalDigits target_021df950
#define SetControlVisibility target_0200ea20
#define gSaveRecord2000 target_021a4d24
#define AddDisplayChild target_02010eb0
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define gPalettes target_021a0a6c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define gScreens target_020c94f4
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define LoadCharacterGraphicsFile target_020088e0
#define gMessageBank target_021a2760
#define str_ODataO_NCLR target_021e7bfc
#define str_ODataO_NCGR_P target_021e7c38
#define gDiyDataHandlers target_021e1920
#define SetRomDirectory target_0200136c
#define LoadObjCharFile target_0200aff0
#define IsMedalNew target_021dffe4
#define SetSpriteAnimationIndex target_0200aa2c
#define str_Menu_OData target_021e7bd0
#define str_ODataB0_NCLR target_021e7bdc
#define str_ODataT0_NCLR target_021e7bec
#define str_ODataB0_NCGR_P target_021e7c08
#define str_ODataT1_NCGR_P target_021e7c18
#define str_ODataT0_NCGR_P target_021e7c28
#define gBgLayers target_021a0ad0
#define str_ODataBBox_NSCR target_021e7c48
#define str_ODataBWall_NSCR target_021e7c58
#define str_ODataTFrame_NSCR target_021e7c68
#define str_ODataTWall_NSCR target_021e7c7c
#define str_OData_NCER target_021e7c8c
#define str_OData_NANR target_021e7c98
#define str_Menu_Misc_ov010 target_021e7ca4
#define str_MBaseWindow1_NSCR_ov010 target_021e7cb0
#define SetUpDiyData_data_021e0328 target_021e0328
#define SetUpDiyData_data_021e0128 target_021e0128
#define gMedalRewardIcons target_021e00b0
#define ReleaseDiyDataResources target_021df424
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define FillTilemapRange target_02008e20
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define UpdateMedals target_02028c98
#define IsMedalLocked target_021dffc8
#define IsMedalRewarded target_021e0018
#define ShowMedalDetails target_021dfa3c
#define WriteSaveAndWait target_0202c25c
#define StartDisplayFade target_02012198
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct V2 {
  s32 x, y;
};

extern "C" {
extern u8 gMessageBank[];
extern u8 gScreens[];
extern u8 str_Menu_OData[];
extern u8 gPalettes[];
extern u8 str_ODataB0_NCLR[];
extern u8 str_ODataT0_NCLR[];
extern u8 str_ODataO_NCLR[];
extern u8 str_ODataB0_NCGR_P[];
extern u8 str_ODataT1_NCGR_P[];
extern u8 str_ODataT0_NCGR_P[];
extern u8 str_ODataO_NCGR_P[];
extern u8 gBgLayers[];
extern u8 str_ODataBBox_NSCR[];
extern u8 str_ODataBWall_NSCR[];
extern u8 str_ODataTFrame_NSCR[];
extern u8 str_ODataTWall_NSCR[];
extern u8 str_OData_NCER[];
extern u8 str_OData_NANR[];
extern u8 str_Menu_Misc_ov010[];
extern u8 str_MBaseWindow1_NSCR_ov010[];
extern u8 SetUpDiyData_data_021e0328[];
extern u8 SetUpDiyData_data_021e0128[];
extern u8 target_021e2190[];
extern u8 target_021e1ed8[];
extern u8 target_021e1d50[];
extern u8 gSaveManager[];
extern u8 gSaveRecord2000[];
extern u8 gSaveManagerHigh[];
extern s8 gMedalRewardIcons[];
extern V2 gNoCallback;
extern u8 gDiyDataHandlers[];

void ReleaseDiyDataResources(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadMessageBank(void *, int);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void SetRomDirectory(void *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, void *, int);
void LoadCharacterGraphicsFile(int, void *, int, int);
void LoadObjCharFile(int, void *, int, int);
void ResetBackgroundLayers(void *);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, void *, int, int);
int LoadCellBankFile(void *, void *, int);
int LoadAnimationBankFile(void *, void *, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int);
void AddDisplayChild(void *, void *);
void DisplayDecimalDigits(u8 *, u32, int, int);
int UpdateMedals(void *);
void SetControlVisibility(void *, int);
int IsMedalLocked(u8 *, int);
int IsMedalNew(u8 *, int);
void SetSpriteAnimationIndex(void *, int);
int IsMedalRewarded(u8 *, int);
void ShowMedalDetails(u8 *);
void WriteSaveAndWait(void *);
void StartDisplayFade(void *, int, int, int, int);
void *GetMessageString(void *, int);
void SizePromptToText(u8 *, void *, void *, int, int, int, int, int);
void ShowPromptSingleA(u8 *, V2, V2);
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(u16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(gScreens + (o)))
#define D(o) (*(u32 *)(gSaveRecord2000 + (o)))
#define C(o) (*(u32 *)(gSaveManager + (o)))
#define MINU(v, m) ((v) > (u32)(m) ? (u32)(m) : (v))
#define BASE (self ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(void *, int);

/* Builds the D.I.Y. data screen: loads its pictures and messages, attaches
 * its lists and sprites, writes the counts it shows from the save data (each
 * up to the largest its digits can show), and hands out and shows the
 * medals. */
extern "C" void SetUpDiyData(u8 *self) {
  u8 *a = gBgLayers;
  int i;
  int flag;

  ReleaseDiyDataResources(self);
  InitializeScenePromptControls(self);
  LoadMessageBank(gMessageBank, 0x39);
  ResetScreenSettings(gScreens);
  G(0x148) = 1;
  G(0x158) = 4;
  G(0x64) = 1;
  G(0x6c) = 2;
  G(0x18c) = 1;
  G(0x190) = 2;
  G(0x10) = 0x17;
  G(0x138) = 0x13;
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_OData);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x14) * 0xc, str_ODataB0_NCLR, 0);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x24) * 0xc, str_ODataT0_NCLR, 0);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x18) * 0xc, str_ODataO_NCLR, 0);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x28) * 0xc, str_ODataO_NCLR, 0);
  LoadCharacterGraphicsFile(0x14, str_ODataB0_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(0x24, str_ODataT1_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(0x25, str_ODataT0_NCGR_P, 0, 1);
  LoadObjCharFile(0x10, str_ODataO_NCGR_P, 0, 1);
  LoadObjCharFile(0x20, str_ODataO_NCGR_P, 0, 1);
  ResetBackgroundLayers(a);
  for (i = 0; i < 8; i++)
    a[0x10 + i * 0x14] = 1;
  for (i = 1; i < 7; i++)
    FillTilemapRange(a + i * 0x14, 0);
  LoadScreenTilemap(a, str_ODataBBox_NSCR, 0, 0);
  LoadScreenTilemap(a + 0x28, str_ODataBWall_NSCR, 0, 0);
  LoadScreenTilemap(a + 0x50, str_ODataTFrame_NSCR, 0, 0);
  LoadScreenTilemap(a + 0x64, str_ODataTWall_NSCR, 0, 0);
  a[0x10] = 1;
  a[0x38] = 1;
  a[0x60] = 1;
  a[0x74] = 1;
  W(0x24c8) = LoadCellBankFile(self + 0x24d0, str_OData_NCER, 0);
  W(0x24cc) = LoadAnimationBankFile(self + 0x24d4, str_OData_NANR, 0);
  SetRomDirectory(str_Menu_Misc_ov010);
  LoadScreenTilemap(self + 0x24d8, str_MBaseWindow1_NSCR_ov010, 0, 0);

  AttachSpriteWidgetToVector(self + 0x28a4, self + 0x297c, SetUpDiyData_data_021e0328, 0x21, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x58ec, self + 0x59c4, SetUpDiyData_data_021e0128, 8, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x6544, self + 0x661c, target_021e2190, 0x169, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x26d0c, self + 0x26de4, target_021e1ed8, 3, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x24ec, self + 0x25c4, target_021e1d50, 2, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AddDisplayChild(self + 0x38, self + 0x28a4);
  AddDisplayChild(self + 0x38, self + 0x58ec);
  AddDisplayChild(self + 0x38, self + 0x6544);
  AddDisplayChild(self + 0x38, self + 0x26d0c);
  AddDisplayChild(self + 0x38, self + 0x24ec);
  AddDisplayChild(self + 0x38, self + 0x19c);
  AddDisplayChild(self + 0x38, self + 0x27234);
  *(u8 **)(self + 0x2728c) = BASE;
  B(0x27255) = (B(0x27255) & ~1) | 1;

  u32 c0 = C(0x6bc);
  u32 c1 = C(0x6c0);
  u32 c2 = C(0x6c4);
  u32 sum = c2 + (c0 + c1);
  DisplayDecimalDigits(self, MINU(D(0xcac), 0xf423f), 6, 0);
  DisplayDecimalDigits(self, MINU(sum, 0x1869f), 5, 0x12);
  DisplayDecimalDigits(self, MINU(c0, 0x270f), 4, 6);
  DisplayDecimalDigits(self, MINU(c1, 0x270f), 4, 0xa);
  DisplayDecimalDigits(self, MINU(c2, 0x270f), 4, 0xe);
  DisplayDecimalDigits(self, MINU(D(0xcc8), 0x3e7), 3, 0x17);
  DisplayDecimalDigits(self, MINU(D(0xcbc), 0x3e7), 3, 0x1a);
  DisplayDecimalDigits(self, MINU(D(0xcc0), 0x270f), 4, 0x1d);
  if (UpdateMedals(gSaveManager))
    gSaveManagerHigh[0xb08] = 1;
  W(0x27310) = 0;
  W(0x27314) = 0;
  SetControlVisibility(self + 0x26f54, 0);
  W(0x27318) = 0;
  W(0x2731c) = 0;
  W(0x27320) = 0;
  W(0x27324) = 0;
  G(0xb8) = 0;

  u8 *objs = self + 0x661c;
  flag = 1;
  for (i = 0; i < 0x78; i++) {
    u8 *o;
    if (IsMedalLocked(self, i)) {
      SetSpriteAnimationIndex(objs + i * 0x170 + 0xc8, 0x24);
      flag = 0;
    }
    if (IsMedalNew(self, i)) {
      B(0x27328 + i) = 1;
      o = objs + (i + 0xf1) * 0x170;
      SetControlVisibility(o, 1);
    } else {
      B(0x27328 + i) = 0;
      o = objs + (i + 0xf1) * 0x170;
      SetControlVisibility(o, 0);
    }
    if (i > 0x1e) {
      SetControlVisibility(objs + i * 0x170, 0);
      SetControlVisibility(objs + (i + 0x79) * 0x170, 0);
      SetControlVisibility(o, 0);
    }
  }
  if (IsMedalNew(self, 0)) {
    if (gSaveRecord2000[0xc31] == 1)
      gSaveRecord2000[0xc31] = 2;
    if (gSaveRecord2000[0xc31] == 3)
      gSaveRecord2000[0xc31] = 4;
    if (gSaveRecord2000[0xc31] == 5)
      gSaveRecord2000[0xc31] = 6;
    gSaveManagerHigh[0xb08] = 1;
  }
  SetControlVisibility(self + 0x63d4, 0);
  if (IsMedalRewarded(self, 0)) {
    int v = gMedalRewardIcons[W(0x27314)];
    if (v >= 0) {
      SetSpriteAnimationIndex(self + 0x649c, (s16)(v + 0xbb));
      SetControlVisibility(self + 0x63d4, 1);
    }
  }
  H(0x5c98) = (H(0x5c98) & ~0xf000) | 0x3000;
  H(0x5e08) = (H(0x5e08) & ~0xf000) | 0x3000;
  H(0x5f78) = (H(0x5f78) & ~0xf000) | 0x3000;
  {
    u8 *o = self + 0x59c4;
    (*(VFn **)o)[4](o, 0xe000);
  }
  ShowMedalDetails(self);
  if (gSaveManagerHigh[0xb08])
    WriteSaveAndWait(gSaveManager);
  StartDisplayFade(self + 0x27234, 1, 0x10, 1, 1);
  W(0x272e8) = gNoCallback.x;
  W(0x272ec) = gNoCallback.y;
  if (flag && !(D(0xb2c) & 0x800)) {
    SizePromptToText(self, self + 0x24d8,
                    GetMessageString(gMessageBank, 0x390000), 0x200, 1, 0xb,
                    0xc, 0x14);
    V2 p;
    p.x = *(s32 *)(gDiyDataHandlers + 0xa8);
    p.y = *(s32 *)(gDiyDataHandlers + 0xac) - 0x70;
    ShowPromptSingleA(self, p, gNoCallback);
  }
}
