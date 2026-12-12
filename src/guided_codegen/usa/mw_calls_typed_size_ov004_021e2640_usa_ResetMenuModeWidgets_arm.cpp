/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuModeWidgets ov004_021e2640_usa_ResetMenuModeWidgets
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CommitSaveWithWorkerSync target_0202c25c
#define gNoCallback target_020bfc00
#define GetMenuSlotStateSecondary target_0202a4fc
#define SetWidgetByteA94IfPrimary target_0202a4ec
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpMenuTransitionPanels target_021e27e0
#define ShowControlWithParams target_02012198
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
struct Control {
  virtual void first();
  virtual void second();
  virtual void reset();
};
extern "C" {
extern Callback gNoCallback;
extern u8 target_021a2b62;
int GetMenuSlotStateSecondary(u8 *, int, int);
void SetWidgetByteA94IfPrimary(u8 *, int, int, int);
}

extern "C" void ResetMenuModeWidgets(u8 *s, int mode) {
  switch (mode) {
  case 3:
    ((Control *)(s + 146308))->reset();
    break;
  case 1:
  case 4:
    ((Control *)(s + 146108))->reset();
    ((Control *)(s + 146308))->reset();
    for (int i = 0; i < 15; i++)
      *(Callback *)(s + i * 368 + 0x1868c) = gNoCallback;
    break;
  case 5:
  case 6:
    ((Control *)(s + 146508))->reset();
    ((Control *)(s + 146708))->reset();
    ((Control *)(s + 146908))->reset();
    break;
  case 8: {
    u8 *save = gSaveManager;
    ((Control *)(s + 146508))->reset();
    if (target_021a2b62 == 1 &&
        GetMenuSlotStateSecondary(save, 0, target_021a2b76) != 3) {
      SetWidgetByteA94IfPrimary(save, 0, target_021a2b76, 3);
      save[0x28b08] = 1;
    }
    if (gSaveManagerHigh[0xb08])
      CommitSaveWithWorkerSync(gSaveManager);
    break;
  }
  case 9:
    ((Control *)(s + 146508))->reset();
    break;
  }
}
