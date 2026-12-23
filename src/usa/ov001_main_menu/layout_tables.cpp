/* The layout tables of overlay 1 whose handlers its static initializer
 * (__sinit_ov001_021e0470) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void AskDateTimeAgain();
  void AskToSetSystemDate();
  void EnterMainMenuBuilding();
  void OpenMainMenuBuilding();
  void PowerOffForDateChange();
  void PressMainMenuBack();
  void SaveMainMenuDate();
  void ScrollMainMenuPicture();
  void SelectMainMenuBuilding();
  void ShowDateChangeWarning();
  void ShowMainMenuSign();
  void ZoomMainMenuPictures();
};
typedef void (Control::*ControlHandler)();
typedef void (Scene::*SceneHandler)();

/* DisplayLayout (wwdiy/display.h), with typed handlers. */
struct LayoutRecord {
  short target, x, y;
  unsigned char touchWidth, touchHeight;
  short animations[4];
  int hint;
  short pressSound;
  unsigned short pad16;
  ControlHandler press, release, leave, callback84, callback64;
};

/* The overlay's member pointer constants, in the order that puts them at
 * their retail addresses. Those no table uses belong to the scene's code. */
#pragma force_active on
static const SceneHandler onAskToSetSystemDate = &Scene::AskToSetSystemDate;
static const SceneHandler onSelectMainMenuBuilding_5 = &Scene::SelectMainMenuBuilding;
static const SceneHandler onSelectMainMenuBuilding_4 = &Scene::SelectMainMenuBuilding;
static const SceneHandler onSelectMainMenuBuilding_3 = &Scene::SelectMainMenuBuilding;
static const SceneHandler onAskToSetSystemDate_2 = &Scene::AskToSetSystemDate;
static const SceneHandler onAskDateTimeAgain = &Scene::AskDateTimeAgain;
static const SceneHandler onSaveMainMenuDate = &Scene::SaveMainMenuDate;
static const SceneHandler onZoomMainMenuPictures = &Scene::ZoomMainMenuPictures;
static const SceneHandler onShowDateChangeWarning = &Scene::ShowDateChangeWarning;
static const SceneHandler onSelectMainMenuBuilding_2 = &Scene::SelectMainMenuBuilding;
static const SceneHandler onShowMainMenuSign_2 = &Scene::ShowMainMenuSign;
static const SceneHandler onShowMainMenuSign = &Scene::ShowMainMenuSign;
static const SceneHandler onPowerOffForDateChange = &Scene::PowerOffForDateChange;
static const SceneHandler onPressMainMenuBack = &Scene::PressMainMenuBack;
static const SceneHandler onScrollMainMenuPicture = &Scene::ScrollMainMenuPicture;
static const SceneHandler onSelectMainMenuBuilding = &Scene::SelectMainMenuBuilding;
static const SceneHandler onEnterMainMenuBuilding = &Scene::EnterMainMenuBuilding;
static const SceneHandler onOpenMainMenuBuilding = &Scene::OpenMainMenuBuilding;
#pragma force_active reset

#pragma define_section TABLE_021e0c94 ".wwdata.021e0c94" abs32 RW
#pragma section TABLE_021e0c94 begin
extern "C" { const LayoutRecord data_ov001_021e0c94[] = {
  {0x10, 128, 84, 32, 32, {32, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectMainMenuBuilding_2)},
  {0x10, 48, 35, 32, 32, {34, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectMainMenuBuilding_3)},
  {0x10, 208, 35, 32, 32, {36, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectMainMenuBuilding)},
  {0x10, 48, 114, 32, 32, {38, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectMainMenuBuilding_4)},
  {0x10, 208, 114, 32, 32, {41, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectMainMenuBuilding_5)},
  {0x10, 128, 127, 0, 0, {57, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 78, 0, 0, {59, 0, 0, 0}, -1, -1, 0},
  {0x10, 208, 77, 0, 0, {61, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 156, 0, 0, {63, 0, 0, 0}, -1, -1, 0},
  {0x10, 208, 156, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 116, 0, 0, {43, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e0c94 end

#pragma define_section TABLE_021e0994 ".wwdata.021e0994" abs32 RW
#pragma section TABLE_021e0994 begin
extern "C" { const LayoutRecord data_ov001_021e0994[] = {
  {0x10, 16, 177, 12, 12, {53, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressMainMenuBack)},
  {0x10, 224, 177, 29, 16, {55, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onOpenMainMenuBuilding)},
}; }
#pragma section TABLE_021e0994 end
