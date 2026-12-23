/* The layout tables of overlay 6 whose handlers its static initializer
 * (__sinit_ov006_021e15ec) fills in: each record places one sprite and names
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
  void AskEraseAllDataAgain();
  void CancelTextEntry();
  void CheckEraseTimingHit();
  void ChoosePromptPairSecond();
  void CloseFactoryPrompt();
  void ConfirmTextEntry();
  void FinishEraseAllData();
  void LaunchErasePiece();
  void OpenBrandEntry();
  void OpenNameEntry();
  void OpenSelectedFactoryItem();
  void OpenSoundSettings();
  void PressFactoryBackButton();
  void PressFactoryMenuItem();
  void PressSoundOption();
  void PreviewBrandLabels();
  void SetSpriteFieldA4Zero();
  void ShowEraseResult();
  void UpdateMicTestMeter();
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
static const SceneHandler onOpenSelectedFactoryItem = &Scene::OpenSelectedFactoryItem;
static const SceneHandler onSetSpriteFieldA4Zero = &Scene::SetSpriteFieldA4Zero;
static const SceneHandler onPressFactoryMenuItem = &Scene::PressFactoryMenuItem;
static const SceneHandler onPressFactoryMenuItem_6 = &Scene::PressFactoryMenuItem;
static const SceneHandler onFinishEraseAllData = &Scene::FinishEraseAllData;
static const SceneHandler onPressSoundOption_2 = &Scene::PressSoundOption;
static const SceneHandler onPressFactoryMenuItem_5 = &Scene::PressFactoryMenuItem;
static const SceneHandler onLaunchErasePiece = &Scene::LaunchErasePiece;
static const SceneHandler onPressFactoryBackButton = &Scene::PressFactoryBackButton;
static const SceneHandler onConfirmTextEntry = &Scene::ConfirmTextEntry;
static const SceneHandler onPressFactoryMenuItem_4 = &Scene::PressFactoryMenuItem;
static const SceneHandler onOpenNameEntry = &Scene::OpenNameEntry;
static const SceneHandler onOpenSoundSettings = &Scene::OpenSoundSettings;
static const SceneHandler onPressFactoryMenuItem_3 = &Scene::PressFactoryMenuItem;
static const SceneHandler onCloseFactoryPrompt = &Scene::CloseFactoryPrompt;
static const SceneHandler onPressSoundOption = &Scene::PressSoundOption;
static const SceneHandler onUpdateMicTestMeter = &Scene::UpdateMicTestMeter;
static const SceneHandler onAskEraseAllDataAgain = &Scene::AskEraseAllDataAgain;
static const SceneHandler onShowEraseResult = &Scene::ShowEraseResult;
static const SceneHandler onCancelTextEntry = &Scene::CancelTextEntry;
static const SceneHandler onOpenSelectedFactoryItem_2 = &Scene::OpenSelectedFactoryItem;
static const SceneHandler onCheckEraseTimingHit = &Scene::CheckEraseTimingHit;
static const SceneHandler onPressFactoryMenuItem_2 = &Scene::PressFactoryMenuItem;
static const SceneHandler onChoosePromptPairSecond_2 = &Scene::ChoosePromptPairSecond;
static const SceneHandler onPreviewBrandLabels = &Scene::PreviewBrandLabels;
static const SceneHandler onChoosePromptPairSecond = &Scene::ChoosePromptPairSecond;
static const SceneHandler onOpenBrandEntry = &Scene::OpenBrandEntry;
#pragma force_active reset

#pragma define_section TABLE_021e1ea4 ".wwdata.021e1ea4" abs32 RW
#pragma section TABLE_021e1ea4 begin
extern "C" { const LayoutRecord data_ov006_021e1ea4[] = {
  {0x10, 40, 48, 25, 32, {47, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem_3)},
  {0x10, 130, 60, 25, 32, {49, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem_2)},
  {0x10, 49, 125, 28, 28, {51, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem_4)},
  {0x10, 139, 150, 28, 28, {53, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem)},
  {0x10, 223, 37, 22, 28, {55, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem_6)},
  {0x10, 217, 110, 28, 28, {57, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressFactoryMenuItem_5)},
  {0x10, -128, -96, 0, 0, {59, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e1ea4 end

#pragma define_section TABLE_021e1a2c ".wwdata.021e1a2c" abs32 RW
#pragma section TABLE_021e1a2c begin
extern "C" { const LayoutRecord data_ov006_021e1a2c[] = {
  {0x10, 181, 81, 40, 40, {71, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressSoundOption_2)},
  {0x10, 76, 81, 40, 40, {69, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressSoundOption)},
  {0x10, -128, -96, 0, 0, {73, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e1a2c end

#pragma define_section TABLE_021e1aec ".wwdata.021e1aec" abs32 RW
#pragma section TABLE_021e1aec begin
extern "C" { const LayoutRecord data_ov006_021e1aec[] = {
  {0x10, 128, 146, 18, 8, {84, 0, 0, 0}, -1, 328, 0, static_cast<ControlHandler>(onLaunchErasePiece)},
  {0x10, 128, 119, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 71, 0, 0, {80, 81, 82, 83}, -1, -1, 0},
}; }
#pragma section TABLE_021e1aec end

#pragma define_section TABLE_021e1da4 ".wwdata.021e1da4" abs32 RW
#pragma section TABLE_021e1da4 begin
extern "C" { const LayoutRecord data_ov006_021e1da4[] = {
  {0x10, 16, 177, 10, 10, {37, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressFactoryBackButton)},
  {0x10, 32, 177, 29, 16, {41, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onChoosePromptPairSecond)},
  {0x10, 32, 177, 29, 16, {43, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onChoosePromptPairSecond_2)},
  {0x10, 224, 177, 29, 16, {39, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onOpenSelectedFactoryItem_2)},
}; }
#pragma section TABLE_021e1da4 end
