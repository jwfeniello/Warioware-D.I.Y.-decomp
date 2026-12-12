/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceMenuListScroll ov004_021e8618_usa_AdvanceMenuListScroll
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AdvanceMenuScrollCounter target_021ea188
#define DecrementMenuScrollIndex target_021ea1f0
#define SetControlPositionAndRefresh target_0200ef44
#define DrawMenuRecordListRows target_021e5214
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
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
#define GetMenuSlotValue target_021e7c00
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define IsStorageCategoryFull target_0202966c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define ResetMenuSoundState target_02005f8c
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
extern "C" {
extern u8 target_021a2b71;
void AdvanceMenuScrollCounter(u8 *, int), DecrementMenuScrollIndex(u8 *, int),
    SetControlPositionAndRefresh(u8 *, short, short),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int), DrawMenuRecordListRows(u8 *, int);
}
#define I(o) (*(int *)(s + (o)))
#define S(o) (*(short *)(s + (o)))
#define U(o) (*(unsigned short *)(s + (o)))

extern "C" void AdvanceMenuListScroll(u8 *s, u8 *w) {
  u8 mode = target_021a2b5d;
  for (int i = 0; i < U(0x2b6c); ++i) {
    switch (I(0x2b54)) {
    case 0:
      break;
    case 1:
      AdvanceMenuScrollCounter(s, mode);
      S(0x198f6) -= 32;
      S(0x19a66) -= 32;
      break;
    case 2:
      DecrementMenuScrollIndex(s, mode);
      S(0x198f6) += 32;
      S(0x19a66) += 32;
      break;
    }
  }
  U(0x2b6c) = 1;
  I(0x2b54) = 3;
  SetControlPositionAndRefresh(w, 0, -4);
  switch (mode) {
  case 1:
    target_021e4764(s, GetSceneSelectionIndex_021ea4b8(s, mode));
    break;
  case 4:
    DrawMenuRecordListRows(s, GetSceneSelectionIndex_021ea4b8(s, mode));
    break;
  }
  if (S(0x2b6e) > 0) {
    if (GetSceneSelectionIndex_021ea4b8(s, mode) != 0) {
      I(0x2b54) = 2;
      MoveWidgetToAbsolutePositionAlt(s + 0x23abc, 0, 28, 3, 1);
    }
    --S(0x2b6e);
  } else if (S(0x2b6e) < 0) {
    if (s[0x2b3f] != GetSceneSelectionIndex_021ea4b8(s, mode)) {
      I(0x2b54) = 1;
      MoveWidgetToAbsolutePositionAlt(s + 0x23abc, 0, -36, 3, 1);
    }
    ++S(0x2b6e);
  }
}
