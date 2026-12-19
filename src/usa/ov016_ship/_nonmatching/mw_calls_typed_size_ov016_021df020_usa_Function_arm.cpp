/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShipScreen ov016_021df020_usa_Function
#define AddDisplayChild target_02010eb0
#define ShowButtonStateAndPlaySound target_02037bd4
#define LoadCharacterGraphicsFile target_020088e0
#define gShipFiles target_021e419c
#define gShipPlaced target_021a2ca0
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define GetShipLogoAnimation target_021e3890
#define GetShipLogoPalette target_021e38b8
#define SetSpriteAnimParams target_020118bc
#define LoadMessageBank target_0200c2e0
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define LoadObjCharFile target_0200aff0
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define SetSlideInFromLeft target_0200f67c
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define gSaveWriteRecord target_021cb850
#define gPalettes target_021a0a6c
#define SetUpShipScreen_data_021e41a6 target_021e41a6
#define gShipCallbacks target_021e53f0
#define gSound target_020ca010
#define AttachSpriteWidgetToVector target_020114b0
#define gShipKind target_021a2c90
#define ReleaseShipScreenResources target_021e0340
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define InitCanvasSurface target_01ff82f0
#define ResetBackgroundLayers target_02009b20
#define AllocateTilemapCells target_02008d08
#define ClearAllBgLayers target_02009b8c
#define CopyWholeTilemap target_02008fac
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetUpCase target_02040a8c
#define SetEntryPointFromTableB target_020423f4
#define LoadCaseCharacters target_02040bd0
#define SetCaseTitleSprite target_02042af0
#define SetCaseAuthorSprite target_02042b08
#define SetCaseTitleMark target_02042b20
#define SetCaseBrandSprite target_02042b3c
#define SetCaseOriginSprite target_02042b54
#define SetCaseSprite234 target_02042b6c
#define SetCaseDateSprite target_02042b98
#define SetCaseLengthDigits target_02042bc4
#define DrawCreationCase target_02041238
#define ShowCasePreview target_02042790
#define SetSlideInFromRight target_0200f5e0
#define LoadKeyboard target_0203ac8c
#define SetSpriteAnimationIndex target_0200aa2c
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define SetUpEventProcSprite target_02046ca8
#define StartShipZoom target_021e3fac
#define LoadScreenSoundGroup target_0200604c
#define PlayMusicOnce target_02005f30
#define gScreens target_020c94f4
#define gEditLock target_021a2c24
#define gShipShowIntro target_020c0b54
#define str_Menu_Ship target_021e6108
#define str_ShipB0_NCLR target_021e4224
#define str_ShipO0_NCLR target_021e6114
#define str_ShipO1_NCGR_P target_021e6120
#define str_ShipO0_NCGR_P target_021e6130
#define gBgLayers target_021a0ad0
#define SetUpShipScreen_data_021e41c0 target_021e41c0
#define str_Ship0_NCER target_021e6140
#define str_Ship0_NANR target_021e614c
#define str_Ship1_NCER target_021e6158
#define str_Ship1_NANR target_021e6164
#define str_Menu_Misc_ov016 target_021e6170
#define str_MBaseBWindow0_NCGR_ov016 target_021e617c
#define str_MBaseWindow2_NSCR_ov016 target_021e6190
#define SetUpShipScreen_data_021e43f0 target_021e43f0
#define SetUpShipScreen_data_021e49f0 target_021e49f0
#define SetUpShipScreen_data_021e47b0 target_021e47b0
#define SetUpShipScreen_data_021e4570 target_021e4570
#define SetUpShipScreen_data_021e4270 target_021e4270
#define SetUpShipScreen_data_021e42b0 target_021e42b0
#define SetUpShipScreen_data_021e4230 target_021e4230
#define SetUpShipScreen_data_021e42f0 target_021e42f0
#define SetUpShipScreen_data_021e4370 target_021e4370
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define P(o) ((u8 *)self + (o))
#define BASE (self ? (u8 *)self + 0x38 : (u8 *)0)
#define PAL(p, o, v) U16(p, o) = (u16)((U16(p, o) & ~0xf000) | (((u32)(v) << 28) >> 16))
#define SETUP(dst, src, tbl, n, ka, kb) \
  AttachSpriteWidgetToVector(P(dst), P(src), tbl, n, BASE, I32(self, ka), I32(self, ka + 4), 0)
#define ATTACH(dst, field) \
  I32(self, field) = (s32)BASE; \
  SetControlVisibility(P(dst), 0)
#define G90 (*(s32 *)&gShipKind)

typedef unsigned int u32;

extern "C" void ReleaseShipScreenResources(void *);
extern "C" void InitializeScenePromptControls(void *);
extern "C" void LoadMessageBank(void *, int);
extern "C" void ResetScreenSettings(void *);
extern "C" void ApplyDisplaySettings(void *);
extern "C" void SetRomDirectory(void *);
extern "C" void LoadPaletteFileForTarget(void *, int, void *, int);
extern "C" void LoadCharacterGraphicsFile(int, int, int, int);
extern "C" void LoadObjCharFile(int, void *, int, int);
extern "C" void InitCanvasSurface(void *, int, int);
extern "C" void ResetBackgroundLayers(void *);
extern "C" void AllocateTilemapCells(void *, int);
extern "C" void ClearAllBgLayers(void *);
extern "C" void LoadScreenTilemap(void *, int, int, int);
extern "C" void CopyWholeTilemap(void *, int, void *);
extern "C" int LoadCellBankFile(void *, void *, int);
extern "C" int LoadAnimationBankFile(void *, void *, int);
extern "C" void LoadCanvasCharFileWithFormat(void *, void *, int, int);
extern "C" void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" void ShowButtonStateAndPlaySound(void *, void *, int, int, int);
extern "C" int GetShipLogoAnimation(void *);
extern "C" int GetShipLogoPalette(void *);
extern "C" void SetUpCase(void *, int, int, int);
extern "C" void SetEntryPointFromTableB(void *);
extern "C" void LoadCaseCharacters(void *);
extern "C" void SetCaseTitleSprite(void *, void *);
extern "C" void SetCaseAuthorSprite(void *, void *);
extern "C" void SetCaseTitleMark(void *, void *);
extern "C" void SetCaseBrandSprite(void *, void *);
extern "C" void SetCaseOriginSprite(void *, void *);
extern "C" void SetCaseSprite234(void *, int, void *);
extern "C" void SetCaseDateSprite(void *, int, void *);
extern "C" void SetCaseLengthDigits(void *, void *, void *, void *);
extern "C" void DrawCreationCase(void *, int, int, int, int);
extern "C" void ShowCasePreview(void *, int);
extern "C" void SetSlideInFromLeft(void *, int);
extern "C" void SetSlideInFromRight(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);
extern "C" void AddDisplayChild(void *, void *);
extern "C" void LoadKeyboard(void *, int, int, int, int);
extern "C" void SetSpriteAnimationIndex(void *, int);
extern "C" void SetSpriteAnimParams(void *, int, int, int);
extern "C" int ResumeTutorialScript(void *);
extern "C" void SetUpSceneBalloon(void *);
extern "C" void SetUpEventProcSprite(void *, int, int, int, int);
extern "C" void StartShipZoom(void *, int, int);
extern "C" void LoadScreenSoundGroup(void *, int);
extern "C" void PlayMusicOnce(void *, int);

extern "C" u8 gMessageBank[];
extern "C" u8 gScreens[];
extern "C" s32 gShipPlaced;
extern "C" s32 gShipKind;
extern "C" s32 gEditLock;
extern "C" s32 gSaveWriteRecord;
extern "C" u8 gShipShowIntro[];
extern "C" u8 str_Menu_Ship[];
extern "C" u8 gPalettes[];
extern "C" u8 str_ShipB0_NCLR[];
extern "C" u8 str_ShipO0_NCLR[];
extern "C" u8 gShipFiles[];
extern "C" u8 str_ShipO1_NCGR_P[];
extern "C" u8 str_ShipO0_NCGR_P[];
extern "C" u8 gBgLayers[];
extern "C" s32 SetUpShipScreen_data_021e41c0[];
extern "C" u8 str_Ship0_NCER[];
extern "C" u8 str_Ship0_NANR[];
extern "C" u8 str_Ship1_NCER[];
extern "C" u8 str_Ship1_NANR[];
extern "C" u8 str_Menu_Misc_ov016[];
extern "C" u8 str_MBaseBWindow0_NCGR_ov016[];
extern "C" u8 str_MBaseWindow2_NSCR_ov016[];
extern "C" u8 SetUpShipScreen_data_021e43f0[];
extern "C" u8 SetUpShipScreen_data_021e49f0[];
extern "C" u8 target_021e58d0[];
extern "C" u8 SetUpShipScreen_data_021e47b0[];
extern "C" u8 target_021e5e88[];
extern "C" u8 target_021e5c48[];
extern "C" u16 SetUpShipScreen_data_021e41a6[];
extern "C" u8 target_021e5990[];
extern "C" u8 SetUpShipScreen_data_021e4570[];
extern "C" u8 SetUpShipScreen_data_021e4270[];
extern "C" u8 SetUpShipScreen_data_021e42b0[];
extern "C" u8 SetUpShipScreen_data_021e4230[];
extern "C" u8 SetUpShipScreen_data_021e42f0[];
extern "C" u8 SetUpShipScreen_data_021e4370[];
extern "C" u8 gShipCallbacks[];
extern "C" u8 gSound[];

typedef void (*VFunc)(void *, void *, void *);
#define VCALL(obj, arg) ((VFunc)(*(void ***)(obj))[0x38 / 4])(obj, arg, BASE)

/* Builds the ship screen: loads the pictures and messages of both screens,
 * attaches its lists, buttons and keyboard to their layout tables and draws
 * the creation in its package. */
extern "C" void SetUpShipScreen(u8 *self) {
  ReleaseShipScreenResources(self);
  InitializeScenePromptControls(self);
  LoadMessageBank(gMessageBank, 9);
  LoadMessageBank(gMessageBank, 0x1c);
  u8 *g = gScreens;
  ResetScreenSettings(g);
  I32(g, 0x130) = 1;
  I32(g, 0x138) = 0x11;
  I32(g, 0x190) = 0;
  I32(g, 0x194) = 1;
  I32(g, 0x198) = 2;
  I32(g, 0x18c) = 3;
  switch (gShipPlaced) {
  case 0:
    I32(g, 0x13c) = 0;
    I32(g, 0x14c) = 0;
    I32(g, 0x15c) = 0;
    I32(g, 0x178) = 1;
    I32(g, 0x148) = 1;
    I32(g, 0x158) = 1;
    I32(g, 0x170) = 3;
    I32(g, 0x188) = 5;
    break;
  case 1:
    I32(g, 0x13c) = 2;
    I32(g, 0x14c) = 0;
    I32(g, 0x15c) = 0;
    I32(g, 0x178) = 1;
    I32(g, 0x148) = 1;
    I32(g, 0x158) = 1;
    I32(g, 0x170) = 5;
    I32(g, 0x188) = 5;
    break;
  }
  I32(g, 0x1cc) = 0x81;
  I32(g, 0x1d0) = 0x58;
  I32(g, 0x23c) = 0;
  I32(g, 4) = 0;
  I32(g, 0x10) = 0x11;
  I32(g, 0x68) = 0;
  I32(g, 0x70) = 1;
  I32(g, 0x6c) = 2;
  I32(g, 0x64) = 3;
  {
    s32 m = gShipPlaced;
    if (m == 0) {
      I32(g, 0x14) = 0;
      I32(g, 0x24) = 0;
      I32(g, 0x34) = 0;
      I32(g, 0x4c) = 0;
    } else if (m == 1) {
      I32(g, 0x14) = 2;
      I32(g, 0x24) = 0;
      I32(g, 0x34) = 0;
      I32(g, 0x4c) = 2;
    }
  }
  I32(g, 0x20) = 1;
  I32(g, 0x30) = 1;
  I32(g, 0x48) = 3;
  I32(g, 0x60) = 5;
  I32(g, 0x114) = 0;
  ApplyDisplaySettings(g);
  SetRomDirectory(str_Menu_Ship);
  LoadPaletteFileForTarget(gPalettes, 0x34, str_ShipB0_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, 0x38, str_ShipO0_NCLR, 0);
  {
    s32 v = I32(gShipFiles, 0x18);
    LoadCharacterGraphicsFile(0x14, v, 0, 1);
    LoadCharacterGraphicsFile(0x16, v, 0, 1);
    LoadCharacterGraphicsFile(0x17, v, 0, 1);
    LoadCharacterGraphicsFile(0x24, v, 0, 1);
    LoadCharacterGraphicsFile(0x26, v, 0, 1);
  }
  LoadObjCharFile(0x10, str_ShipO1_NCGR_P, 0, 1);
  LoadObjCharFile(0x20, str_ShipO0_NCGR_P, 0, 1);
  InitCanvasSurface(P(0x2510), 0x18, 3);
  if (gShipPlaced == 0) {
    s32 v = I32(gShipFiles, 0x1c);
    LoadCharacterGraphicsFile(0x24, v, 0, 1);
    LoadCharacterGraphicsFile(0x27, I32(gShipFiles, 0x20), 0, 1);
    if (gShipShowIntro[0] == 0)
      LoadCharacterGraphicsFile(0x14, v, 0, 1);
  } else {
    LoadCharacterGraphicsFile(0x17, I32(gShipFiles, 0x1c), 0, 1);
  }
  u8 *h = gBgLayers;
  ResetBackgroundLayers(h);
  if (gShipPlaced == 1)
    AllocateTilemapCells(h + 0x50, 2);
  ClearAllBgLayers(h);
  LoadScreenTilemap(h + 0x50, I32(gShipFiles, 0x54), 0, 0);
  LoadScreenTilemap(h + 0x8c, I32(gShipFiles, 0x50), 0, 0);
  LoadScreenTilemap(h, I32(gShipFiles, 0x58), 0, 0);
  h[0x10] = 1;
  h[0x24] = 1;
  h[0x38] = 1;
  h[0x4c] = 1;
  h[0x60] = 1;
  h[0x88] = 1;
  h[0x9c] = 1;
  if (gShipPlaced == 1) {
    for (int i = 0; i < 11; i++)
      LoadScreenTilemap(P(0x2538) + i * 0x14, SetUpShipScreen_data_021e41c0[i], 0, 0);
    CopyWholeTilemap(h + 0x3c, 0, P(0x2600));
  }
  I32(self, 0x24c8) = LoadCellBankFile(P(0x24d0), str_Ship0_NCER, 0);
  I32(self, 0x24cc) = LoadAnimationBankFile(P(0x24d4), str_Ship0_NANR, 0);
  I32(self, 0x24d8) = LoadCellBankFile(P(0x24e0), str_Ship1_NCER, 0);
  I32(self, 0x24dc) = LoadAnimationBankFile(P(0x24e4), str_Ship1_NANR, 0);
  SetRomDirectory(str_Menu_Misc_ov016);
  LoadCanvasCharFileWithFormat(P(0x24e8), str_MBaseBWindow0_NCGR_ov016, 0, 0);
  LoadScreenTilemap(P(0x2614), (s32)str_MBaseWindow2_NSCR_ov016, 0, 0);

  switch (gShipPlaced) {
  case 0: {
    SETUP(0x5b40, 0x5c18, SetUpShipScreen_data_021e43f0, 6, 0x24d0, 0x24d4);
    ATTACH(0x5b40, 0x5b98);
    PAL(self, 0x5eec, I32(self, 0xc6c8));
    PAL(self, 0x605c, I32(self, 0xc6c8));
    PAL(self, 0x61cc, I32(self, 0xc6c8));
    ShowButtonStateAndPlaySound(self, P(0x5c18), G90, 0, 0);
    ShowButtonStateAndPlaySound(self, P(0x5d88), G90, 0, 0);
    ShowButtonStateAndPlaySound(self, P(0x5ef8), G90, 0, 0);
    ShowButtonStateAndPlaySound(self, P(0x6068), G90, I32(self, 0xc6cc) % 8, 0);
    {
      int r = GetShipLogoAnimation(self);
      ShowButtonStateAndPlaySound(self, P(0x61d8), G90, r, 0);
    }
    SetUpCase(P(0x94d8), 0x26, 1, G90);
    SetEntryPointFromTableB(P(0x94d8));
    I32(self, 0x9788) = (s32)BASE;
    LoadCaseCharacters(P(0x94d8));
    SETUP(0x94d8, 0x9794, SetUpShipScreen_data_021e49f0, 0x1d, 0x24d0, 0x24d4);
    SetCaseTitleSprite(P(0x94d8), P(0x9794));
    SetCaseAuthorSprite(P(0x94d8), P(0x9904));
    SetCaseTitleMark(P(0x94d8), P(0x9a74));
    SetCaseBrandSprite(P(0x94d8), P(0x9d54));
    SetCaseOriginSprite(P(0x94d8), P(0x9be4));
    for (int i = 8; i <= 0x16; i++)
      SetCaseSprite234(P(0x94d8), i - 8, P(0x9794) + i * 0x170);
    for (int i = 0x17; i <= 0x1c; i++)
      SetCaseDateSprite(P(0x94d8), i - 0x17, P(0x9794) + i * 0x170);
    SetCaseLengthDigits(P(0x94d8), P(0x9ec4), P(0xa034), P(0xa1a4));
    U16(self, 0x9510) = 0x100;
    DrawCreationCase(P(0x94d8), G90, gSaveWriteRecord, -1, 1);
    if (G90 == 0)
      ShowCasePreview(P(0x94d8), gSaveWriteRecord);
    SETUP(0x5618, 0x56f0, target_021e58d0, 3, 0x24e0, 0x24e4);
    ATTACH(0x5618, 0x5670);
    SetControlVisibility(P(0x56f0), gEditLock != 3);
    SetSlideInFromLeft(P(0x56f0), 0x30);
    SetSlideInFromLeft(P(0x5860), 0x30);
    SetSlideInFromRight(P(0x59d0), 0x30);
    SETUP(0x2628, 0x2700, SetUpShipScreen_data_021e47b0, 9, 0x24e0, 0x24e4);
    ATTACH(0x2628, 0x2680);
    SETUP(0x33f0, 0x34c8, target_021e5e88, 10, 0x24e0, 0x24e4);
    ATTACH(0x33f0, 0x3448);
    SETUP(0x4328, 0x4400, target_021e5c48, 9, 0x24e0, 0x24e4);
    ATTACH(0x4328, 0x4380);
    {
      s32 m = G90;
      for (int i = 0; i < 8; i++) {
        u8 *p = P(0x4400) + i * 0x170;
        U16(p, 0x1a) = SetUpShipScreen_data_021e41a6[m * 2];
        U16(p, 0x1c) = SetUpShipScreen_data_021e41a6[m * 2 + 1];
      }
    }
    ShowButtonStateAndPlaySound(self, P(0x4f80), G90, 0, 0);
    SETUP(0x50f0, 0x51c8, target_021e5990, 3, 0x24e0, 0x24e4);
    ATTACH(0x50f0, 0x5148);
    SetEntryAnimation(P(0x51c8), G90, 0);
    SetEntryAnimation(P(0x5338), G90, 0);
    SetControlVisibility(P(0xc84), 0);
    AddDisplayChild(P(0x38), P(0x2628));
    AddDisplayChild(P(0x38), P(0x33f0));
    AddDisplayChild(P(0x38), P(0x4328));
    AddDisplayChild(P(0x38), P(0x50f0));
    AddDisplayChild(P(0x38), P(0x5618));
    AddDisplayChild(P(0x38), P(0x5b40));
    AddDisplayChild(P(0x38), P(0x94d8));
    AddDisplayChild(P(0x38), P(0xc84));
    AddDisplayChild(P(0x38), P(0xc6f4));
    I32(self, 0xc74c) = (s32)BASE;
    LoadKeyboard(P(0xc6f4), 0x370, 0x24, 0x27, 0x2d);
    U8(self, 0x17d1a) = 1;
    U16(self, 0x17d1e) = 4;
    SetSpriteAnimationIndex(P(0x1755c), 4);
    SetControlVisibility(P(0xc6f4), 0);
    break;
  }
  case 1: {
    SETUP(0x64b8, 0x6590, SetUpShipScreen_data_021e4570, 9, 0x24d0, 0x24d4);
    ATTACH(0x64b8, 0x6510);
    PAL(self, 0x6864, I32(self, 0xc6c8));
    PAL(self, 0x7104, I32(self, 0xc6c8));
    {
      int r = GetShipLogoPalette(self);
      PAL(self, 0x69d4, r);
    }
    {
      int r = GetShipLogoPalette(self);
      PAL(self, 0x7274, r);
    }
    ShowButtonStateAndPlaySound(self, P(0x6700), G90, I32(self, 0xc6cc) % 8, 0);
    ShowButtonStateAndPlaySound(self, P(0x6fa0), G90, I32(self, 0xc6cc) % 8, 0);
    {
      int r = GetShipLogoAnimation(self);
      ShowButtonStateAndPlaySound(self, P(0x6870), G90, r, 0);
    }
    {
      int r = GetShipLogoAnimation(self);
      ShowButtonStateAndPlaySound(self, P(0x7110), G90, r, 0);
    }
    ATTACH(0x7280, 0x72d8);
    for (int i = 0; i < 8; i++) {
      u8 *p = P(0x7358) + i * 2 * 0x170;
      SetSpriteAnimParams(p, I32(self, 0x24e0), I32(self, 0x24e4), 0);
      VCALL(p, SetUpShipScreen_data_021e4270);
      S16(p, 0x16) -= 0xc0;
      PAL(p, 0x164, I32(self, 0xc6c8));
      ShowButtonStateAndPlaySound(self, p, G90, I32(self, 0xc6cc) % 8, 0);
      AddDisplayChild(P(0x7280), p);
      u8 *q = P(0x7358) + (i * 2 + 1) * 0x170;
      SetSpriteAnimParams(q, I32(self, 0x24e0), I32(self, 0x24e4), 0);
      VCALL(q, SetUpShipScreen_data_021e42b0);
      S16(q, 0x16) -= 0xc0;
      {
        int r = GetShipLogoPalette(self);
        PAL(q, 0x164, r);
      }
      {
        int r = GetShipLogoAnimation(self);
        ShowButtonStateAndPlaySound(self, q, G90, r, 0);
      }
      AddDisplayChild(P(0x7280), q);
    }
    SETUP(0x8a58, 0x8b30, SetUpShipScreen_data_021e4230, 1, 0x24e0, 0x24e4);
    ATTACH(0x8a58, 0x8ab0);
    SETUP(0x8ca0, 0x8d78, SetUpShipScreen_data_021e42f0, 2, 0x24e0, 0x24e4);
    ATTACH(0x8ca0, 0x8cf8);
    SETUP(0x9120, 0x91f8, SetUpShipScreen_data_021e4370, 2, 0x24e0, 0x24e4);
    ATTACH(0x9120, 0x9178);
    AddDisplayChild(P(0x38), P(0x64b8));
    AddDisplayChild(P(0x38), P(0x7280));
    AddDisplayChild(P(0x38), P(0x8a58));
    AddDisplayChild(P(0x38), P(0x8ca0));
    AddDisplayChild(P(0x38), P(0x9120));
    break;
  }
  }

  AddDisplayChild(P(0x38), P(0x9058));
  AddDisplayChild(P(0x38), P(0xc144));
  AddDisplayChild(P(0x38), P(0x19c));
  AddDisplayChild(P(0x38), P(0xc2d4));
  AddDisplayChild(P(0x38), P(0xc3b0));
  I32(self, 0x90b0) = (s32)BASE;
  SetSpriteAnimParams(P(0xc144), I32(self, 0x24e0), I32(self, 0x24e4), 0);
  U16(self, 0xc158) = 0x80;
  U16(self, 0xc15a) = 0x74;
  I32(self, 0xc19c) = (s32)BASE;
  I32(self, 0xc1f8) = I32(gShipCallbacks, 0x1d8);
  I32(self, 0xc1fc) = I32(gShipCallbacks, 0x1dc) - 0x70;
  SetControlVisibility(P(0xc144), 0);
  I32(self, 0xc32c) = (s32)BASE;
  U8(self, 0xc2f5) |= 1;
  if (ResumeTutorialScript(P(0xc3b0))) {
    SetUpSceneBalloon(self);
    SetUpEventProcSprite(P(0xc3b0), I32(self, 0x24e0), I32(self, 0x24e4), 0, 0);
    I32(self, 0xc408) = (s32)BASE;
    I32(self, 0xc4c8) = (s32)P(0xc2d4);
    I32(self, 0xc4cc) = (s32)P(0xedc);
    I32(self, 0xc4c4) = (s32)P(0x19c);
  }
  StartShipZoom(self, 0x1000, 0x1000);
  LoadScreenSoundGroup(gSound, 0x14);
  PlayMusicOnce(gSound, 0x170);
}
