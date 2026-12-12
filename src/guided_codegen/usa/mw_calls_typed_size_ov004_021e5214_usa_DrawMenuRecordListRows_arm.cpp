/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuRecordListRows ov004_021e5214_usa_DrawMenuRecordListRows
#define DrawCachedRowLabel target_021de8ec
#define gBgLayers target_021a0ad0
#define SetControlVisibility target_0200ea20
#define SetMenuRecordButtonState target_021e4eb4
#define CopyTilemapRectangle target_0200906c
#define gPalettes target_021a0a6c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetUpMenuTransitionPanels target_021e27e0
#define ShowControlWithParams target_02012198
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowMenuTransitionMessage target_021e4cbc
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetSceneRecordProgress target_0202a4b4
#define gTouchInput target_020c97d8
#define gEditLock target_021a2c24
#define RequestSceneMode target_02002298
#define LoadSaveRecordToBuffer target_0202be60
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveSpriteToObjectPos target_0200f144
#define SetupMenuSlotSprite target_021e5a4c
#define SetMenuSlotHalfword target_0202a434
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetMenuSlotValue target_021e7c00
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define CopySurfacePixelRegion target_01ff84c8
#define QueueCanvasToVramDmaCopy target_01ff87fc
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021eb480[];
extern u8 target_021f0db8[], gPalettes[], target_021f0e5c[],
    target_021f0e84[], gBgLayers[], target_021a2b73, target_021a2b5d,
    gSaveManager[], gSaveManagerHigh[];
void LoadTwoResources(u8 *), ReleaseWidgetBuffers(u8 *),
    LoadSceneResourceDefault(u8 *, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), SetWidgetListVisibility(u8 *, int),
    SetControlVisibility(u8 *, int), SetUpMenuTransitionPanels(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), CommitSaveWithWorkerSync(u8 *),
    ShowMenuTransitionMessage(u8 *, int);
int GetSpriteShapeSizeIndex(int), GetSceneRecordProgress(u8 *, int, int);
}
extern "C" {
extern u8 gTouchInput[], target_021a5d24[], target_021a4d24[];
extern short target_021a2b76;
extern int gEditLock;
void RequestSceneMode(u8 *, int), LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int),
    PlaySoundEffect(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetupMenuSlotSprite(u8 *, int, int),
    SetMenuSlotHalfword(u8 *, int, int, int), target_021e4764(u8 *, int);
short GetSceneSelectionIndex_021ea560(u8 *, int), GetSceneSelectionIndex_021ea4b8(u8 *, int),
    GetMenuSlotValue(u8 *);
}
extern "C" {
void DrawCenteredTextPanel(u8 *, int, int, int, int, int, int, int, int, int, int,
                     int, int, int),
    DrawCachedSpriteLabel(u8 *, int, u8 *, int, int, int);
extern int target_021ea77c[];
}
extern "C" {
void SetMenuRecordButtonState(u8 *, u8 *, int, int, int),
    CopySurfacePixelRegion(u8 *, int, int, int, int, u8 *, int, int),
    QueueCanvasToVramDmaCopy(u8 *, int, int, int, int);
extern const u8 target_021ea6cc[];
}
extern "C" {
extern u8 target_021a2b71;
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    DrawCachedRowLabel(u8 *, int, int, int, int, int, int, int);
}

extern "C" void DrawMenuRecordListRows(u8 *s, int first) {
  *(int *)(s + 0x2b4c) = 3;
  u8 mode = target_021a2b71;
  int last = 0;
  switch (mode) {
  case 2:
    last = s[0x2b3a] - 1;
    break;
  case 0:
    last = s[0x2b38] - 1;
    break;
  case 1:
    last = s[0x2b39] - 1;
    break;
  }
  *(short *)(s + 0x2b40) = last - first;
  for (int row = -1; row <= 4; ++row) {
    if (*(short *)(s + 0x2b40) >= row) {
      unsigned height = (unsigned)(*(unsigned short *)(s + 0x2dc4)) >> 1;
      CopyTilemapRectangle(gBgLayers, 0, (row + 1) * height,
                      *(unsigned short *)(s + 0x2dc2), height, s + 0x2db8, 0,
                      0);
      if (row >= 0 && row < 4) {
        SetControlVisibility(s + 0x1a5d0 + (row + 6) * 368, 1);
        SetMenuRecordButtonState(s, s + 0x1a5d0 + (row + 1) * 368, first + row + 1, 0,
                        1);
        switch (mode) {
        case 0:
          DrawCachedRowLabel(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9440))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        case 1:
          DrawCachedRowLabel(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9464))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        case 2:
          DrawCachedRowLabel(s + 0x3160, 20, (u8)row,
                          ((int *)(s + 9496))[first + row], 8, 4, 6,
                          row * 4 + 5);
          break;
        }
      }
    } else {
      unsigned height = (unsigned)(*(unsigned short *)(s + 0x2dc4)) >> 1;
      CopyTilemapRectangle(gBgLayers, 0, (row + 1) * height,
                      *(unsigned short *)(s + 0x2dc2), height, s + 0x2db8, 0,
                      height);
      if (row >= 0 && row < 4) {
        SetControlVisibility(s + 0x1a5d0 + (row + 6) * 368, 0);
        SetMenuRecordButtonState(s, s + 0x1a5d0 + (row + 1) * 368, first + row + 1, 0,
                        0);
      }
    }
  }
}
