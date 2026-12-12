/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuPageScroll ov002_021dfe30_usa_UpdateMenuPageScroll
#define IsTutorialScriptDone target_02034e88
#define UpdateSceneLayerScroll target_02038cf0
#define AdvanceMenuMusicSequence target_021ec888
#define UpdateMenuTextScroll target_020437b0
#define UpdatePromptPaletteCycle target_020378f8
#define UpdateScrollWithSpeedButton target_02038d04
#define SetControlVisibility target_0200ea20
#define SetMenuZoomScale target_021eb3fc
#define ClearModeInputFlag target_021eb3c0
#define gScreens target_020c94f4
#define SetMenuEntryAnimationState target_021eb1ec
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotionDefault target_0200d75c
#define SetWidgetListVisibility target_020116a4
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowMenuEntryControl target_021e647c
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
typedef void (Parent::*Binding)();
struct Flags {
  u8 low : 3, focus : 1, rest : 4;
};
struct View {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};
extern "C" {
extern u8 target_021cc990[], gScreens[], target_021a0b0c[];
extern int target_021a2bdc, target_021a2c04, target_020c0b64;
extern Action target_021ef7c0[];
int IsTutorialScriptDone(u8 *);
void UpdateSceneLayerScroll(u8 *), AdvanceMenuMusicSequence(u8 *), UpdateMenuTextScroll(u8 *),
    UpdatePromptPaletteCycle(u8 *, int, int), UpdateScrollWithSpeedButton(u8 *),
    SetControlVisibility(u8 *, int), SetMenuZoomScale(u8 *), ClearModeInputFlag(u8 *),
    SetMenuEntryAnimationState(u8 *, int, int), QueueCanvasToVramDmaCopy(u8 *, int, int, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, short, short, int),
    SetWidgetListVisibility(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowMenuEntryControl(u8 *, int, int);
}
struct State {
  u8 active : 1, other : 7;
};

extern "C" void UpdateMenuPageScroll(u8 *s) {
  UpdateSceneLayerScroll(s);
  if (s[0x2ea1c])
    AdvanceMenuMusicSequence(s);
  UpdateMenuTextScroll(s + 0x23e8);
  ((View *)(s + 56))->update(*(int *)(s + (*(int **)s)[-3] + 28));
  UpdatePromptPaletteCycle(s, 16, *(int *)(s + (*(int **)s)[-3] + 28));
  if (*(int *)(s + 0x2324))
    UpdateScrollWithSpeedButton(s);
  if (!IsTutorialScriptDone(target_021cc990) && !((State *)(s + 0x1792c))->active)
    SetControlVisibility(s + 0x17a70, ((Flags *)(s + 0x24b4))->focus);
  if ((*(int *)(s + 0x2dc7c)) == (*(int *)(s + 0x2dc78)))
    return;
  (*(int *)(s + 0x2dc7c)) += (*(int *)(s + 0x2dc80));
  SetMenuZoomScale(s);
  if (((*(int *)(s + 0x2dc80)) > 0 &&
       (*(int *)(s + 0x2dc7c)) >= (*(int *)(s + 0x2dc78))) ||
      ((*(int *)(s + 0x2dc80)) < 0 &&
       (*(int *)(s + 0x2dc7c)) <= (*(int *)(s + 0x2dc78)))) {
    (*(int *)(s + 0x2dc7c)) = (*(int *)(s + 0x2dc78));
    ClearModeInputFlag(s);
  }
}
