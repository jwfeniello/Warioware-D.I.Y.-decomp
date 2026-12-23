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
  void SelectSongGeneratorOptionButton1();
  void SelectSongGeneratorOptionButton2();
  void SelectSongGeneratorOptionButton3();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void ApplySongSettingAndRefresh_021f8fc0();
  void ApplySongSettingAndRefresh_021f9294();
  void CallShowGeneratorOptionPrompt();
  void CallShowSoundSelectionPrompt_021f8ac0();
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
static const ControlHandler onSelectSongGeneratorOptionButton3 = &Control::SelectSongGeneratorOptionButton3;
static const ControlHandler onSelectSongGeneratorOptionButton2 = &Control::SelectSongGeneratorOptionButton2;
static const SceneHandler onInvokeCallbackAndRefreshChild = &Scene::InvokeCallbackAndRefreshChild;
static const ControlHandler onSelectSongGeneratorOptionButton1_2 = &Control::SelectSongGeneratorOptionButton1;
static const SceneHandler onShowHeldSpriteNormal = &Scene::ShowHeldSpriteNormal;
static const SceneHandler onApplySongSettingAndRefresh_021f8fc0 = &Scene::ApplySongSettingAndRefresh_021f8fc0;
static const SceneHandler onLoadSceneResource_4 = &Scene::LoadSceneResource;
static const SceneHandler onConfirmGeneratorOptionsAndRandomize = &Scene::ConfirmGeneratorOptionsAndRandomize;
static const SceneHandler onUpdateSongGeneratorState = &Scene::UpdateSongGeneratorState;
static const SceneHandler onLoadSceneResource_3 = &Scene::LoadSceneResource;
static const SceneHandler onShowHeldSpritePressed_2 = &Scene::ShowHeldSpritePressed;
static const ControlHandler onSelectSongGeneratorOptionButton3_6 = &Control::SelectSongGeneratorOptionButton3;
static const SceneHandler onResetPosThenInvokeCallback = &Scene::ResetPosThenInvokeCallback;
static const ControlHandler onSelectSongGeneratorOptionButton1 = &Control::SelectSongGeneratorOptionButton1;
static const ControlHandler onSelectSongGeneratorOptionButton3_5 = &Control::SelectSongGeneratorOptionButton3;
static const SceneHandler onLoadSceneResource_2 = &Scene::LoadSceneResource;
static const SceneHandler onApplySongSettingAndRefresh_021f9294 = &Scene::ApplySongSettingAndRefresh_021f9294;
static const SceneHandler onCallShowGeneratorOptionPrompt = &Scene::CallShowGeneratorOptionPrompt;
static const SceneHandler onLoadSceneResource = &Scene::LoadSceneResource;
static const SceneHandler onOpenSoundOptions = &Scene::OpenSoundOptions;
static const SceneHandler onShowHeldSpritePressed = &Scene::ShowHeldSpritePressed;
static const SceneHandler onHidePanelIfFlagSet = &Scene::HidePanelIfFlagSet;
static const ControlHandler onSelectSongGeneratorOptionButton2_3 = &Control::SelectSongGeneratorOptionButton2;
static const SceneHandler onCallShowSoundSelectionPrompt_021f8ac0 = &Scene::CallShowSoundSelectionPrompt_021f8ac0;
static const SceneHandler onInvokeGeneratorCallbacksAndReset = &Scene::InvokeGeneratorCallbacksAndReset;
static const SceneHandler onInvokeCallbackThenUpdate = &Scene::InvokeCallbackThenUpdate;
static const SceneHandler onInvokeCallbackAndRefreshChild_2 = &Scene::InvokeCallbackAndRefreshChild;
static const ControlHandler onSelectSongGeneratorOptionButton3_4 = &Control::SelectSongGeneratorOptionButton3;
static const SceneHandler onRefreshEditorCounterDisplay = &Scene::RefreshEditorCounterDisplay;
static const ControlHandler onSelectSongGeneratorOptionButton3_3 = &Control::SelectSongGeneratorOptionButton3;
static const ControlHandler onSelectSongGeneratorOptionButton2_2 = &Control::SelectSongGeneratorOptionButton2;
static const SceneHandler onShowSongGeneratorWorkPage = &Scene::ShowSongGeneratorWorkPage;
static const ControlHandler onSelectSongGeneratorOptionButton3_2 = &Control::SelectSongGeneratorOptionButton3;
#pragma force_active reset

#pragma define_section TABLE_0220c634 ".wwdata.0220c634" abs32 RW
#pragma section TABLE_0220c634 begin
extern "C" { const LayoutRecord data_ov018_0220c634[] = {
  {0x10, 113, 108, 8, 8, {321, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton1},
  {0x10, 143, 108, 8, 8, {323, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton1_2},
  {0x10, 113, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c634 end

#pragma define_section TABLE_0220c774 ".wwdata.0220c774" abs32 RW
#pragma section TABLE_0220c774 begin
extern "C" { const LayoutRecord data_ov018_0220c774[] = {
  {0x10, 98, 108, 8, 8, {325, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton2_2},
  {0x10, 128, 108, 8, 8, {327, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton2},
  {0x10, 158, 108, 8, 8, {329, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton2_3},
  {0x10, 98, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c774 end

#pragma define_section TABLE_0220c8f4 ".wwdata.0220c8f4" abs32 RW
#pragma section TABLE_0220c8f4 begin
extern "C" { const LayoutRecord data_ov018_0220c8f4[] = {
  {0x10, 53, 108, 8, 8, {331, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3_2},
  {0x10, 83, 108, 8, 8, {333, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3_3},
  {0x10, 113, 108, 8, 8, {335, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3},
  {0x10, 143, 108, 8, 8, {337, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3_5},
  {0x10, 173, 108, 8, 8, {339, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3_4},
  {0x10, 203, 108, 8, 8, {341, 0, 0, 0}, -1, 14, 0, onSelectSongGeneratorOptionButton3_6},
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
