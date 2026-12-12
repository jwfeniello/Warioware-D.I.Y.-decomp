/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateMenuPageTransition ov004_021e9490_usa_AnimateMenuPageTransition
#define LoadTileResourceAt target_02008fac
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gBgLayers target_021a0ad0
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define StartScreenFadeOnce target_02005f30
#define ShowMenuPageLabel target_021e5928
#define gPalettes target_021a0a6c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define SetWidgetListVisibility target_020116a4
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
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define IsStorageCategoryFull target_0202966c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptActions_02038290 target_02038290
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
extern u8 target_021a2b62;
void ConfigurePromptActions_02038290(u8 *, int, Callback, Callback, Callback, Callback,
                     Callback),
    StartScreenFadeOnce(u8 *, int);
}
#define ACTION(i) static_cast<Callback>(target_021eb480[i])
extern "C" {
void MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int),
    ShowMenuPageLabel(u8 *, int, int);
}
#define FRAME (*(signed char *)(s + 0x2b42))

extern "C" void AnimateMenuPageTransition(u8 *s) {
  int phase = FRAME;
  if (target_021a2b5d == 6) {
    int start = *(int *)(s + 0x2b44);
    if (start) {
      int time = *(int *)(s + ((int *)*(u8 **)s)[-3] + 32) - start;
      if (time == 20) {
        FRAME = 1;
        MoveWidgetToAbsolutePositionAlt(s + 0x23d14, 0, 0, 20, 4);
        MoveWidgetToAbsolutePositionAlt(s + 0x23ddc, 0, 0, 20, 4);
        StartScreenFadeOnce(target_020ca010, 343);
      } else if (time == 80) {
        ShowControlWithParams(s + 0x239e0, 2, 16, 1, 1);
        *(Callback *)(s + 0x23a94) = ACTION(149);
        ResetMenuSoundState(target_020ca010, 16);
      }
    }
  }
  if (phase) {
    u8 *banks = gBgLayers;
    if (phase < 0)
      phase = -phase;
    switch (phase) {
    case 1:
      LoadTileResourceAt(banks + 100, 0, s + 11864);
      SetControlVisibility(s + 136688, 0);
      SetControlVisibility(s + 137056, 0);
      SetControlVisibility(s + 138896, 0);
      SetControlVisibility(s + 139264, 0);
      break;
    case 3:
      LoadTileResourceAt(banks + 100, 0, s + 11884);
      break;
    case 5:
      LoadTileResourceAt(banks + 100, 0, s + 11904);
      break;
    case 7:
      LoadTileResourceAt(banks + 100, 0, s + 11924);
      break;
    case 9:
      LoadTileResourceAt(banks + 100, 0, s + 11944);
      break;
    case 11:
      LoadTileResourceAt(banks + 100, 0, s + 11964);
      break;
    case 13:
      LoadTileResourceAt(banks + 100, 0, s + 11984);
      break;
    case 15:
      LoadTileResourceAt(banks + 100, 0, s + 12004);
      break;
    case 17:
      LoadTileResourceAt(banks + 100, 0, s + 12024);
      SetControlVisibility(s + 136688, 0);
      SetControlVisibility(s + 137056, 0);
      SetControlVisibility(s + 138896, 0);
      SetControlVisibility(s + 139264, 0);
      break;
    case 19:
      switch (target_021a2b5d) {
      case 5:
        LoadTileResourceAt(banks + 100, 0, s + 0x2f0c);
        ShowMenuPageLabel(s, 5, target_021a2b76);
        break;
      case 6:
        LoadTileResourceAt(banks + 100, 0, s + 0x2f20);
        break;
      }
      break;
    }
    ++FRAME;
    if (FRAME > 20)
      FRAME = 0;
  }
}
