/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuStorageOptions ov004_021e42a4_usa_DrawMenuStorageOptions
#define CopyTilemapRectangle target_0200906c
#define SetBlendParams target_021ded94
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
#define gPalettes target_021a0a6c
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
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
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    SetBlendParams(u8 *, int, int);
}

extern "C" void DrawMenuStorageOptions(u8 *s, int selected) {
  u8 *banks = gBgLayers;
  u8 *save = gSaveManager;
  switch (selected) {
  case 0:
    if (save[0x2b23]) {
      CopyTilemapRectangle(banks + 60, 5, 6, 9, 10, s + 11424, 9, 0);
      CopyTilemapRectangle(banks + 60, 18, 6, 9, 10, s + 11424, 0, 0);
      CopyTilemapRectangle(banks + 60, 12, 18, 8, 4, s + 11424, 0, 10);
    } else {
      CopyTilemapRectangle(banks + 60, 5, 6, 9, 10, s + 11404, 9, 0);
      CopyTilemapRectangle(banks + 60, 18, 6, 9, 10, s + 11404, 0, 0);
    }
    SetBlendParams(s + 69688, 4, 8);
    break;
  case 1:
    if (save[0x2b23]) {
      CopyTilemapRectangle(banks + 60, 5, 6, 9, 10, s + 11424, 0, 0);
      CopyTilemapRectangle(banks + 60, 18, 6, 9, 10, s + 11424, 9, 0);
      CopyTilemapRectangle(banks + 60, 12, 18, 8, 4, s + 11424, 0, 10);
    } else {
      CopyTilemapRectangle(banks + 60, 5, 6, 9, 10, s + 11404, 0, 0);
      CopyTilemapRectangle(banks + 60, 18, 6, 9, 10, s + 11404, 9, 0);
    }
    SetBlendParams(s + 70068, 4, 8);
    break;
  case 2:
    CopyTilemapRectangle(banks + 60, 5, 6, 9, 10, s + 11424, 0, 0);
    CopyTilemapRectangle(banks + 60, 18, 6, 9, 10, s + 11424, 0, 0);
    CopyTilemapRectangle(banks + 60, 12, 18, 8, 4, s + 11424, 8, 10);
    break;
  }
}
