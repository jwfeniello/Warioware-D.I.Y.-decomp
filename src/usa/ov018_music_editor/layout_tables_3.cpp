/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_02207708) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void PressSongGeneratorRandomOption();
  void PressSongGeneratorLevelOption();
  void PressSongGeneratorStyleOption();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void ConfirmSongGeneratorLevel();
  void ConfirmSongGeneratorStyle();
  void CallShowGeneratorOptionPrompt();
  void CallShowSoundSelectionPrompt();
  void ConfirmGeneratorOptionsAndRandomize();
  void HidePanelIfFlagSet();
  void InvokeCallbackAndRefreshChild();
  void InvokeCallbackThenUpdate();
  void InvokeGeneratorCallbacksAndReset();
  void LoadSceneResource();
  void OpenSoundOptions();
  void RefreshEditorCounterDisplay();
  void ResetPosThenInvokeCallback();
  void ShowHeldSpriteNormal();
  void ShowHeldSpritePressed();
  void ShowSongGeneratorWorkPage();
  void UpdateSongGeneratorState();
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
static const ControlHandler onPressSongGeneratorStyleOption = &Control::PressSongGeneratorStyleOption;
static const ControlHandler onPressSongGeneratorLevelOption = &Control::PressSongGeneratorLevelOption;
static const SceneHandler onInvokeCallbackAndRefreshChild = &Scene::InvokeCallbackAndRefreshChild;
static const ControlHandler onPressSongGeneratorRandomOption_2 = &Control::PressSongGeneratorRandomOption;
static const SceneHandler onShowHeldSpriteNormal = &Scene::ShowHeldSpriteNormal;
static const SceneHandler onConfirmSongGeneratorLevel = &Scene::ConfirmSongGeneratorLevel;
static const SceneHandler onLoadSceneResource_4 = &Scene::LoadSceneResource;
static const SceneHandler onConfirmGeneratorOptionsAndRandomize = &Scene::ConfirmGeneratorOptionsAndRandomize;
static const SceneHandler onUpdateSongGeneratorState = &Scene::UpdateSongGeneratorState;
static const SceneHandler onLoadSceneResource_3 = &Scene::LoadSceneResource;
static const SceneHandler onShowHeldSpritePressed_2 = &Scene::ShowHeldSpritePressed;
static const ControlHandler onPressSongGeneratorStyleOption_6 = &Control::PressSongGeneratorStyleOption;
static const SceneHandler onResetPosThenInvokeCallback = &Scene::ResetPosThenInvokeCallback;
static const ControlHandler onPressSongGeneratorRandomOption = &Control::PressSongGeneratorRandomOption;
static const ControlHandler onPressSongGeneratorStyleOption_5 = &Control::PressSongGeneratorStyleOption;
static const SceneHandler onLoadSceneResource_2 = &Scene::LoadSceneResource;
static const SceneHandler onConfirmSongGeneratorStyle = &Scene::ConfirmSongGeneratorStyle;
static const SceneHandler onCallShowGeneratorOptionPrompt = &Scene::CallShowGeneratorOptionPrompt;
static const SceneHandler onLoadSceneResource = &Scene::LoadSceneResource;
static const SceneHandler onOpenSoundOptions = &Scene::OpenSoundOptions;
static const SceneHandler onShowHeldSpritePressed = &Scene::ShowHeldSpritePressed;
static const SceneHandler onHidePanelIfFlagSet = &Scene::HidePanelIfFlagSet;
static const ControlHandler onPressSongGeneratorLevelOption_3 = &Control::PressSongGeneratorLevelOption;
static const SceneHandler onCallShowSoundSelectionPrompt = &Scene::CallShowSoundSelectionPrompt;
static const SceneHandler onInvokeGeneratorCallbacksAndReset = &Scene::InvokeGeneratorCallbacksAndReset;
static const SceneHandler onInvokeCallbackThenUpdate = &Scene::InvokeCallbackThenUpdate;
static const SceneHandler onInvokeCallbackAndRefreshChild_2 = &Scene::InvokeCallbackAndRefreshChild;
static const ControlHandler onPressSongGeneratorStyleOption_4 = &Control::PressSongGeneratorStyleOption;
static const SceneHandler onRefreshEditorCounterDisplay = &Scene::RefreshEditorCounterDisplay;
static const ControlHandler onPressSongGeneratorStyleOption_3 = &Control::PressSongGeneratorStyleOption;
static const ControlHandler onPressSongGeneratorLevelOption_2 = &Control::PressSongGeneratorLevelOption;
static const SceneHandler onShowSongGeneratorWorkPage = &Scene::ShowSongGeneratorWorkPage;
static const ControlHandler onPressSongGeneratorStyleOption_2 = &Control::PressSongGeneratorStyleOption;
#pragma force_active reset

#pragma define_section TABLE_0220c634 ".wwdata.0220c634" abs32 RW
#pragma section TABLE_0220c634 begin
extern "C" { const LayoutRecord data_ov018_0220c634[] = {
  {0x10, 113, 108, 8, 8, {321, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorRandomOption},
  {0x10, 143, 108, 8, 8, {323, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorRandomOption_2},
  {0x10, 113, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c634 end

#pragma define_section TABLE_0220c774 ".wwdata.0220c774" abs32 RW
#pragma section TABLE_0220c774 begin
extern "C" { const LayoutRecord data_ov018_0220c774[] = {
  {0x10, 98, 108, 8, 8, {325, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorLevelOption_2},
  {0x10, 128, 108, 8, 8, {327, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorLevelOption},
  {0x10, 158, 108, 8, 8, {329, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorLevelOption_3},
  {0x10, 98, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c774 end

#pragma define_section TABLE_0220c8f4 ".wwdata.0220c8f4" abs32 RW
#pragma section TABLE_0220c8f4 begin
extern "C" { const LayoutRecord data_ov018_0220c8f4[] = {
  {0x10, 53, 108, 8, 8, {331, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption_2},
  {0x10, 83, 108, 8, 8, {333, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption_3},
  {0x10, 113, 108, 8, 8, {335, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption},
  {0x10, 143, 108, 8, 8, {337, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption_5},
  {0x10, 173, 108, 8, 8, {339, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption_4},
  {0x10, 203, 108, 8, 8, {341, 0, 0, 0}, -1, 14, 0, onPressSongGeneratorStyleOption_6},
  {0x10, 53, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c8f4 end

#pragma define_section TABLE_0220c574 ".wwdata.0220c574" abs32 RW
#pragma section TABLE_0220c574 begin
extern "C" { const LayoutRecord data_ov018_0220c574[] = {
  {0x10, 128, 113, 32, 8, {343, 0, 0, 0}, -1, 7, 0, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c574 end
