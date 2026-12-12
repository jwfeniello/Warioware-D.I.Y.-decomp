/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuTransitionScreen ov004_021e8964_usa_LoadMenuTransitionScreen
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define StartScreenFadeOnce target_02005f30
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c
#define ShowControlWithParams target_02012198
#define gNoCallback target_020bfc00
#define gPalettes target_021a0a6c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpMenuTransitionPanels target_021e27e0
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
#define SetMenuRecordButtonState target_021e4eb4
#define DrawCenteredLabel target_021dea48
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
extern u8 target_021a2b62, target_021f0fb4[], target_021f1094[],
    target_020ca010[];
extern Callback gNoCallback;
void StartScreenFadeOnce(u8 *, int), SetMenuRecordButtonState(u8 *, u8 *, int, int, int),
    DrawCenteredLabel(u8 *, int, int);
}

extern "C" void LoadMenuTransitionScreen(u8 *s) {
  LoadTwoResources(target_021f0db8);
  u8 *banks = (u8 *)(gBgLayers);
  if (target_021a2b62 == 1) {
    LoadCharacterGraphicsFile(37, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(22, target_021f0fb4, 0, 1);
    LoadTileResourceAt((u8 *)(banks + 100), 0, s + 0x2f98);
    LoadTileResourceAt((u8 *)(banks + 40), 0, s + 0x3024);
    StartScreenFadeOnce(target_020ca010, 347);
  } else {
    LoadCharacterGraphicsFile(37, target_021f1094, 0, 1);
    LoadCharacterGraphicsFile(22, target_021f1094, 0, 1);
    LoadTileResourceAt((u8 *)(banks + 100), 0, s + 0x2fac);
    LoadTileResourceAt((u8 *)(banks + 40), 0, s + 0x3038);
    StartScreenFadeOnce(target_020ca010, 348);
  }
  ShowControlWithParams(s + 0x239e0, 1, 12, 1, 0);
  *(Callback *)(s + 0x23a94) = gNoCallback;
}
