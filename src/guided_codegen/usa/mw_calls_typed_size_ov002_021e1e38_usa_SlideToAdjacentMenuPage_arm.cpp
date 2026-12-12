/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideToAdjacentMenuPage ov002_021e1e38_usa_SlideToAdjacentMenuPage
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define SetMenuEntryAnimationState target_021eb1ec
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define UpdateAnimationTimer target_0200d814
#define SetWidgetListVisibility target_020116a4
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowMenuEntryControl target_021e647c
#define IsMenuStateIdle target_02034e88
#define UpdateSceneLayerScroll target_02038cf0
#define AdvanceMenuMusicSequence target_021ec888
#define UpdateMenuTextScroll target_020437b0
#define UpdatePaletteScrollAnimation target_020378f8
#define UpdateScrollWithSpeedButton target_02038d04
#define SetMenuZoomScale target_021eb3fc
#define ClearModeInputFlag target_021eb3c0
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
extern u8 target_021cc990[], target_020c94f4[], target_021a0b0c[];
extern int target_021a2bdc, target_021a2c04, target_020c0b64;
extern Action target_021ef7c0[];
int IsMenuStateIdle(u8 *);
void UpdateSceneLayerScroll(u8 *), AdvanceMenuMusicSequence(u8 *), UpdateMenuTextScroll(u8 *),
    UpdatePaletteScrollAnimation(u8 *, int, int), UpdateScrollWithSpeedButton(u8 *),
    SetControlVisibility(u8 *, int), SetMenuZoomScale(u8 *), ClearModeInputFlag(u8 *),
    SetMenuEntryAnimationState(u8 *, int, int), QueueCanvasToVramDmaCopy(u8 *, int, int, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, short, short, int),
    SetWidgetListVisibility(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowMenuEntryControl(u8 *, int, int);
}

extern "C" void SlideToAdjacentMenuPage(u8 *s, u8 *button) {
  u8 *display = target_020c94f4;
  short dx = 0, dy = 0;
  int page = target_021a2bdc;
  switch (button[188] - 7) {
  case 0:
    dy = -192;
    page -= 2;
    break;
  case 1:
    dy = 192;
    page += 2;
    break;
  case 2:
    dx = -256;
    --page;
    break;
  case 3:
    dx = 256;
    ++page;
    break;
  }
  if (page < 0 || page >= 4)
    return;
  SetMenuEntryAnimationState(s, 0, 0);
  target_021a2bdc = page;
  target_020c0b64 = page == 3 ? 3 : 2;
  if (page < 3)
    target_021a2c04 = page;
  else
    target_021a2c04 = 0;
  *(int *)(display + 0x8c) = 0;
  *(int *)(display + 0x90) = 0;
  *(int *)(display + 0xac) = -dx;
  *(int *)(display + 0xb0) = -dy;
  QueueCanvasToVramDmaCopy(s + 0x2598 + target_021a2bdc * 40, 23, 0, 0, 0x4000);
  LoadTileResourceAt(target_021a0b0c, 0, s + 0x26b0 + target_021a2bdc * 20);
  *(short *)(s + 0x17fac) = 0;
  *(short *)(s + 0x17fae) = 0;
  UpdateAnimationTimer(s + 0x17fbc);
  StartWidgetMotionDefault(s + 0x17fbc, 0, -1, dx, dy, 1);
  StartWidgetMotionDefault(s + 0x17fbc, 9, -1, -dx / 8, -dy / 8, 0);
  s[0x18054] = button[188];
  *(Binding *)(s + 0x17ff4) = static_cast<Binding>(target_021ef7c0[13]);
  *(Binding *)(s + 0x1804c) = static_cast<Binding>(target_021ef7c0[130]);
  SetControlVisibility(s + 0x642c, 0);
  SetWidgetListVisibility(s + 0x4c54, 0);
  SetControlVisibility(s + 0x62bc, 1);
  SetControlVisibility(button, 1);
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  s[88] |= 128;
  ShowMenuEntryControl(s, target_020c0b64, 0);
}
