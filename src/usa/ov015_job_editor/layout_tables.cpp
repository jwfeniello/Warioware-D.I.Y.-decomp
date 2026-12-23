/* The layout tables of overlay 15 whose handlers its static initializer
 * (__sinit_ov015_021e2ecc) fills in: each record places one sprite and names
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
  void AskDeleteJobPart();
  void AskExitJobEditing();
  void AskExitJobEditingAgain();
  void AskSaveJob();
  void AskShipJob();
  void CancelJobTitle();
  void CancelJobTitleEntry();
  void CloseJobEditor();
  void CommitJobTitle();
  void DeleteJobPartGraphic();
  void DrawJobPartLabel();
  void ExitOrAskSaveJob();
  void FinishJobSave();
  void FinishJobSaveAndLeave();
  void FinishJobTitleEntry();
  void LeaveJobEditor();
  void LeaveShippedJob();
  void OpenJobPartPainter();
  void OpenJobTitleEditor();
  void PlayJobGame();
  void PressPaintButton();
  void PressPlayJobButton();
  void RequestSceneOfWidget();
  void SaveJob();
  void SaveJobAndLeave();
  void SelectJobPart();
  void ShipJob();
  void ShowJobTabTitle();
  void SwitchJobEditorTab();
  void WarnJobChangesLost();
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
static const SceneHandler onSelectJobPart_2 = &Scene::SelectJobPart;
static const SceneHandler onSelectJobPart = &Scene::SelectJobPart;
static const SceneHandler onAskExitJobEditing = &Scene::AskExitJobEditing;
static const SceneHandler onSelectJobPart_5 = &Scene::SelectJobPart;
static const SceneHandler onSelectJobPart_4 = &Scene::SelectJobPart;
static const SceneHandler onWarnJobChangesLost = &Scene::WarnJobChangesLost;
static const SceneHandler onAskShipJob = &Scene::AskShipJob;
static const unsigned callback_021e3138[2] = {0x21e31a0, 0x21e3194};
static const SceneHandler onExitOrAskSaveJob_2 = &Scene::ExitOrAskSaveJob;
static const SceneHandler onSaveJobAndLeave = &Scene::SaveJobAndLeave;
static const SceneHandler onAskExitJobEditingAgain = &Scene::AskExitJobEditingAgain;
static const SceneHandler onLeaveJobEditor_2 = &Scene::LeaveJobEditor;
static const SceneHandler onAskDeleteJobPart = &Scene::AskDeleteJobPart;
static const SceneHandler onPressPaintButton = &Scene::PressPaintButton;
static const SceneHandler onSelectJobPart_3 = &Scene::SelectJobPart;
static const SceneHandler onCommitJobTitle = &Scene::CommitJobTitle;
static const SceneHandler onPressPlayJobButton = &Scene::PressPlayJobButton;
static const SceneHandler onFinishJobTitleEntry = &Scene::FinishJobTitleEntry;
static const SceneHandler onOpenJobTitleEditor = &Scene::OpenJobTitleEditor;
static const SceneHandler onLeaveShippedJob = &Scene::LeaveShippedJob;
static const SceneHandler onCloseJobEditor = &Scene::CloseJobEditor;
static const SceneHandler onDeleteJobPartGraphic = &Scene::DeleteJobPartGraphic;
static const SceneHandler onFinishJobSaveAndLeave = &Scene::FinishJobSaveAndLeave;
static const SceneHandler onDrawJobPartLabel = &Scene::DrawJobPartLabel;
static const SceneHandler onSaveJob = &Scene::SaveJob;
static const SceneHandler onAskSaveJob = &Scene::AskSaveJob;
static const SceneHandler onOpenJobPartPainter = &Scene::OpenJobPartPainter;
static const SceneHandler onFinishJobSave = &Scene::FinishJobSave;
static const SceneHandler onPlayJobGame = &Scene::PlayJobGame;
static const SceneHandler onRequestSceneOfWidget = &Scene::RequestSceneOfWidget;
static const SceneHandler onLeaveJobEditor = &Scene::LeaveJobEditor;
static const SceneHandler onExitOrAskSaveJob = &Scene::ExitOrAskSaveJob;
static const SceneHandler onCancelJobTitleEntry = &Scene::CancelJobTitleEntry;
static const SceneHandler onSwitchJobEditorTab = &Scene::SwitchJobEditorTab;
static const SceneHandler onShipJob = &Scene::ShipJob;
static const SceneHandler onCancelJobTitle = &Scene::CancelJobTitle;
static const SceneHandler onShowJobTabTitle = &Scene::ShowJobTabTitle;
#pragma force_active reset

#pragma define_section TABLE_021e3584 ".wwdata.021e3584" abs32 RW
#pragma section TABLE_021e3584 begin
extern "C" { const LayoutRecord data_ov015_021e3584[] = {
  {0x10, 32, 180, 32, 13, {35, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskExitJobEditing)},
  {0x10, 96, 180, 32, 13, {38, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskSaveJob)},
  {0x10, 160, 180, 32, 13, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressPlayJobButton)},
  {0x10, 224, 180, 32, 13, {44, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskShipJob)},
}; }
#pragma section TABLE_021e3584 end

#pragma define_section TABLE_021e3684 ".wwdata.021e3684" abs32 RW
#pragma section TABLE_021e3684 begin
extern "C" { const LayoutRecord data_ov015_021e3684[] = {
  {0x10, 56, 44, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 48, 16, {60, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectJobPart)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectJobPart_4)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectJobPart_2)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectJobPart_5)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectJobPart_3)},
  {0x10, 0, 0, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 74, 0, 0, {72, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e3684 end

#pragma define_section TABLE_021e3204 ".wwdata.021e3204" abs32 RW
#pragma section TABLE_021e3204 begin
extern "C" { const LayoutRecord data_ov015_021e3204[] = {
  {0x10, 218, 150, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressPaintButton)},
  {0x10, 95, 150, 24, 8, {51, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onAskDeleteJobPart)},
}; }
#pragma section TABLE_021e3204 end
