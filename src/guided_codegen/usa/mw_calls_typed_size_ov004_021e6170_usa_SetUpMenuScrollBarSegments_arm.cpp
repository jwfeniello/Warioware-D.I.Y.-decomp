/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMenuScrollBarSegments ov004_021e6170_usa_SetUpMenuScrollBarSegments
#define SetControlVisibility target_0200ea20
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define PositionMenuListCursor target_021e634c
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
extern "C" void PositionMenuListCursor(u8 *, int);

extern "C" void SetUpMenuScrollBarSegments(u8 *s) {
  u8 mode = target_021a2b5d;
  SetControlVisibility(s + 99888, 1);
  SetControlVisibility(s + 103936, 1);
  SetControlVisibility(s + 104304, 1);
  SetControlVisibility(s + 103200, 1);
  SetControlVisibility(s + 103568, 1);
  SetControlVisibility(s + 104672, 1);
  SetControlVisibility(s + 100256, 1);
  int height = 320 / s[0x2b3e];
  int count = height / 10, rem = height % 10;
  PositionMenuListCursor(s, GetSceneSelectionIndex_021ea4b8(s, mode));
  *(short *)(s + 0x19336) = 1;
  for (int i = 1; i < count; ++i) {
    SetControlVisibility(s + 0x18630 + (i + 1) * 368, 1);
    *(short *)(s + i * 368 + 0x187b6) = i * 12;
  }
  int tail = 0;
  if (count > 0 && rem) {
    tail = rem * 12 / 10;
    int offset = (count + 1) * 368;
    SetControlVisibility(s + 0x18630 + offset, 1);
    int y = (count - 1) * 12 + tail;
    *(short *)(s + offset + 0x18646) = y;
    *(short *)(s + 0x194a6) = y - 1;
  } else {
    int n = count;
    if (n <= 0)
      n = 1;
    *(short *)(s + 0x194a6) = (n - 1) * 12 - 1;
  }
  if (count > 0)
    *(short *)(s + 0x2b5c) = 96 - (count * 12 + tail);
  else
    *(short *)(s + 0x2b5c) = 84;
}
