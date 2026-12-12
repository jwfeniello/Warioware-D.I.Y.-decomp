/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuZoomTransition ov004_021ea290_usa_SetMenuZoomTransition
#define MathOp208f764ThenConvert target_0208f6e8
#define gScreens target_020c94f4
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
extern u8 target_021a2b5c;
extern int gScreens[];
int MathOp208f764ThenConvert(int);
void target_021ea290(u8 *, int, short);
}
#define I(off) (*(int *)(s + (off)))
#define T (*(short *)(s + 0x2c3c))

extern "C" void SetMenuZoomTransition(u8 *s, int kind,
                                                         short duration) {
  int *display = gScreens;
  I(0x2c34) = kind;
  T = duration;
  switch (target_021a2b5c) {
  case 0:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 60;
      display[42] = 104;
    }
    I(0x2b60) = 68 / duration;
    I(0x2b64) = -8 / duration;
    break;
  case 1:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 204;
      display[42] = 104;
    }
    I(0x2b60) = -76 / duration;
    I(0x2b64) = -8 / duration;
    break;
  case 2:
    if (kind == 1) {
      display[41] = 128;
      display[42] = 96;
    } else if (kind == 2) {
      display[41] = 128;
      display[42] = 190;
    }
    I(0x2b60) = 0;
    I(0x2b64) = -94 / duration;
    break;
  }
  switch (kind) {
  case 0:
    break;
  case 1:
    display[37] = 4096;
    display[40] = 4096;
    break;
  case 2:
    display[37] = MathOp208f764ThenConvert(0x7000);
    display[40] = MathOp208f764ThenConvert(0x7000);
    break;
  }
  I(0x2b68) = (4096 - MathOp208f764ThenConvert(0x7000)) / 16;
}
