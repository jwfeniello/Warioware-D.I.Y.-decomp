/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuBackgroundAssets ov004_021dff88_usa_LoadMenuBackgroundAssets
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
#define AllocateTileBuffer target_02008d08
#define ReloadBackgroundPalettes target_02009b8c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define CopyTilemapRectangle target_0200906c
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define SetSceneLayerParams target_02008ddc
#define CopyTilemap target_02008fe0
#define ResetBackgroundLayers target_02009b20
#define DrawMenuStorageOptions target_021e42a4
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned u32;
typedef unsigned short u16;
extern "C" {
extern u8 target_020ca010[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gMessageBank[];
extern u8 gSaveManager[];
extern u8 target_021f0db8[];
extern u8 target_021f0dc8[];
extern u8 target_021f0ddc[];
extern u8 target_021f0df0[];
extern u8 target_021f0e08[];
extern u8 target_021f0e28[];
extern u8 target_021f0e48[];
extern u8 target_021f0e5c[];
extern u8 target_021f0e70[];
extern u8 target_021f0e84[];
extern u8 target_021f0e98[];
extern u8 target_021f0eac[];
extern u8 target_021f0ec0[];
extern u8 target_021f0ed8[];
extern u8 target_021f0ef0[];
extern u8 target_021f0f08[];
extern u8 target_021f0f1c[];
extern u8 target_021f0f30[];
extern u8 target_021f0f4c[];
extern u8 target_021f0f64[];
extern u8 target_021f0f7c[];
extern u8 target_021f0f98[];
extern u8 target_021f0fb4[];
extern u8 target_021f0fd0[];
extern u8 *target_021ed2d8[];
extern u8 *target_021ed358[];
extern u8 target_021a2b5c, target_021a2b71;
extern short target_021a2b76;
int GetSpriteShapeSizeIndex(int);
u8 *GetMessageString(u8 *, int);
void LoadCanvasCharFileWithFormat(u8 *, u8 *, int, int);
void LoadTwoResources(u8 *);
void StartScreenFadeOnce(u8 *, int);
void CheckFileExistsWhenIdle(u8 *, int);
void LoadSceneResourceDefault(u8 *, u8 *, int);
void LoadBackgroundGraphicsFromHeader(int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void AllocateTileBuffer(u8 *, int);
void SetSceneLayerParams(u8 *, int, int);
void LoadTileResourceAt(u8 *, int, u8 *);
void CopyTilemap(u8 *, int, int, u8 *);
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
void ResetBackgroundLayers(u8 *);
u8 *ReloadBackgroundPalettes(u8 *);
void CallLoadCanvasTextScreen(u8 *);
void SetBackgroundControlValue(u8 *, int);
void SetMenuMessageTextExpanded(u8 *, u8 *);
void DrawMenuStorageOptions(u8 *, int);
}

extern "C" void LoadMenuBackgroundAssets(u8 *s, int mode) {
  u8 *palettes = gPalettes;
  u8 *layers = gBgLayers;
  u8 *state = gSaveManager;
  s32 pageIndex;
  s32 row;
  u32 rowHeight;

  LoadBackgroundGraphicsFromHeader(0x14);
  LoadBackgroundGraphicsFromHeader(0x24);
  ResetBackgroundLayers(layers);
  ReloadBackgroundPalettes(layers);
  LoadTwoResources(target_021f0db8);
  switch (mode) {
  case 0:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0dc8,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0ddc,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0df0, 0, 1);
    if (*(u8 *)(state + 0x2B23) != 0) {
      LoadCharacterGraphicsFile(0x17, target_021f0e08, 0, 1);
    } else {
      LoadCharacterGraphicsFile(0x17, target_021f0e28, 0, 1);
    }
    SetSceneLayerParams(layers + 0x3C, 1, 1);
    ReloadBackgroundPalettes(layers);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x4C) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2C50);
    if (*(u8 *)(state + 0x2B23) != 0) {
      LoadTileResourceAt(layers + 0x3C, 0, s + 0x2C78);
    } else {
      LoadTileResourceAt(layers + 0x3C, 0, s + 0x2C64);
    }
    DrawMenuStorageOptions(s, target_021a2b5c);
    CheckFileExistsWhenIdle(target_020ca010, 0xD);
    StartScreenFadeOnce(target_020ca010, 0x152);
    return;
  case 2:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0e48,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2D04);
    LoadTileResourceAt(layers, 0, s + 0x2D18);
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case 3:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0e48,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2D2C);
    if ((*(u8 *)(s + 0x2B39) == 0) && (*(u8 *)(s + 0x2B3A) == 0)) {
      pageIndex = 2;
    } else if (*(u8 *)(s + 0x2B3A) == 0) {
      pageIndex = 3;
    } else {
      pageIndex = 4;
    }
    LoadTileResourceAt(layers, 0, ((pageIndex * 0x14) + (s + 0x2D2C)));
    CallLoadCanvasTextScreen(s + 0x23e8);
    SetBackgroundControlValue(s + 0x23E8, 0x18);
    if ((u32) * (u8 *)(s + 0x2B3A) <= 8U) {
      SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80189));
    } else {
      SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80188));
    }
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case 1:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0e98,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0eac,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0ec0, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0ec0, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0ed8, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0ed8, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0ed8, 0, 1);
    LoadCanvasCharFileWithFormat(s + 0x30EC, target_021f0ef0, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    CopyTilemap(layers + 0x64, 0, 0, s + 0x2CC8);
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2CB4);
    LoadTileResourceAt(layers + 0x28, 0, s + 0x2CF0);
    CheckFileExistsWhenIdle(target_020ca010, 0x10);
    StartScreenFadeOnce(target_020ca010, 0x155);
    *(u16 *)(s + 0x14F84) = (u16)((*(u16 *)(s + 0x14F84) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x150F4) = (u16)((*(u16 *)(s + 0x150F4) & ~0xC00) | 0x800);
    return;
  case 4:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0e48,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    CopyTilemapRectangle(layers + 0x64, 0, 0, 0x1FU, 0xDU, s + 0x2DA4, 0,
                    target_021a2b71 * 0xD);
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2D90);
    LoadTileResourceAt(layers + 0x28, 0, s + 0x2DCC);
    row = 0;
    do {
      rowHeight = (u32) * (u16 *)(s + 0x2DC4) >> 1;
      CopyTilemapRectangle(layers, 0, row * rowHeight, (u32) * (u16 *)(s + 0x2DC2),
                      rowHeight, s + 0x2DB8, 0, 0);
      row += 1;
    } while (row < 6);
    CallLoadCanvasTextScreen(s + 0x23e8);
    SetBackgroundControlValue(s + 0x23E8, 0x18);
    switch (target_021a2b71) {
    case 0:
      if ((u32) * (u8 *)(s + 0x2B38) <= 6U) {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80196));
      } else {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80195));
      }
      break;
    case 1:
      if ((u32) * (u8 *)(s + 0x2B39) <= 8U) {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80196));
      } else {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80195));
      }
      break;
    case 2:
      if ((u32) * (u8 *)(s + 0x2B3A) <= 8U) {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80196));
      } else {
        SetMenuMessageTextExpanded(s + 0x23E8, GetMessageString(gMessageBank, 0x80195));
      }
      break;
    }
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case 5:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0f08,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f30, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2DE0);
    LoadTileResourceAt(layers, 0, s + 0x2DF4);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    return;
  case 6:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0f08,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f30, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0f7c, 0, 1);
    LoadCharacterGraphicsFile(0x17, target_021f0f7c, 0, 1);
    AllocateTileBuffer(layers + 0x28, 3U);
    AllocateTileBuffer(layers + 0x3C, 3U);
    ReloadBackgroundPalettes(layers);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x4C) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2E08);
    LoadTileResourceAt(layers + 0x64, 0, s + 0x2F0C);
    LoadTileResourceAt(layers, 0, s + 0x2E1C);
    LoadTileResourceAt(layers + 0x3C, 0, s + 0x2E30);
    LoadTileResourceAt(layers + 0x28, 0, s + 0x2E44);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    *(u16 *)(s + 0x222D4) = (u16)((*(u16 *)(s + 0x222D4) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22444) = (u16)((*(u16 *)(s + 0x22444) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x225B4) = (u16)((*(u16 *)(s + 0x225B4) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22724) = (u16)((*(u16 *)(s + 0x22724) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22A04) = (u16)((*(u16 *)(s + 0x22A04) & ~0xC00) | 0x800);
    return;
  case 7:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0f08,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f98, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x2F34);
    LoadTileResourceAt(layers, 0, s + 0x2F48);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    return;
  case 8:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0f1c,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0fd0, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0fd0, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0fb4, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x24) = 1;
    LoadTileResourceAt(layers + 0x64, 0, s + 0x2F5C);
    LoadTileResourceAt(layers + 0x28, 0, s + 0x2FE8);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x158);
    return;
  case 9:
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + palettes, target_021f0f08,
                    0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + palettes, target_021f0f1c,
                    0);
    LoadSceneResourceDefault((s + 0x3154), target_021ed358[target_021a2b76], 0);
    LoadCharacterGraphicsFile(0x24, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021ed2d8[target_021a2b76], 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    AllocateTileBuffer(layers, 3U);
    AllocateTileBuffer(layers + 0x28, 3U);
    ReloadBackgroundPalettes(layers);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    LoadTileResourceAt(layers + 0x50, 0, s + 0x3074);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x15D);
    return;
  }
}