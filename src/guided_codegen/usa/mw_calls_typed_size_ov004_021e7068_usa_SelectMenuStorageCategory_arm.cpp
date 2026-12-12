/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuStorageCategory ov004_021e7068_usa_SelectMenuStorageCategory
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
#define IsStorageCategoryFull target_0202966c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define ResetMenuSoundState target_02005f8c
#define ActivateButtonAndPlaySound target_02037bd4
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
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
extern u8 gMessageBank[], target_020ca010[];
extern Callback gNoCallback;
int IsStorageCategoryFull(u8 *, int), GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, Callback, Callback), ResetMenuSoundState(u8 *, int);
}

extern "C" void SelectMenuStorageCategory(u8 *s, u8 *w) {
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  switch (target_021a2b73) {
  case 0:
    ShowControlWithParams(s + 0x239e0, 2, 16, 1, 1);
    s[0x23a9c] = 3;
    *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[60]);
    break;
  case 1:
    if (IsStorageCategoryFull(gSaveManager, 1)) {
      SizePromptToText(s, s + 0x30d8, GetMessageString(gMessageBank, 524692),
                      0x240, 1, 11, 12, 20);
      ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
      return;
    }
    ShowControlWithParams(s + 0x239e0, 2, 16, 1, 1);
    ResetMenuSoundState(target_020ca010, 16);
    *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[127]);
    break;
  case 2:
    if (IsStorageCategoryFull(gSaveManager, 2)) {
      SizePromptToText(s, s + 0x30d8, GetMessageString(gMessageBank, 524691),
                      0x240, 1, 11, 12, 20);
      ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
      return;
    }
    ShowControlWithParams(s + 0x239e0, 2, 16, 1, 1);
    ResetMenuSoundState(target_020ca010, 16);
    *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[18]);
    break;
  }
}
