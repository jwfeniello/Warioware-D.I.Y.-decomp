/* The layout tables of overlay 14 whose handlers its static initializer
 * (__sinit_ov014_021e293c) fills in: each record places one sprite and names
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
  void AskDeleteComicPanel();
  void AskImportComicPanel();
  void AskQuitComicHome();
  void AskSaveComic();
  void AskSaveComicBeforeQuit();
  void AskShipComic();
  void CancelComicTitle();
  void CloseComicHome();
  void CommitComicTitle();
  void DeleteComicPanelAndRefresh();
  void EndComicPanelCopy();
  void FinishComicSave();
  void FinishSaveAndLeave();
  void ImportComicPanel();
  void LeaveComicHome();
  void OpenComicPanelPainter();
  void OpenComicSavingWindow();
  void OpenComicTitleKeyboard();
  void OpenImportPanelPicker();
  void OpenImportShop();
  void PasteComicPanel();
  void PressCancelCopy();
  void PressComicTitleNothing();
  void PressCopyPanel();
  void PressImportPanel();
  void PressImportPanelOk();
  void PressOtherComic();
  void PressPaintComicButton();
  void PressQuitComicHome();
  void PressViewComic();
  void ReturnToImportShop();
  void SelectComicPanel();
  void SelectImportPanel();
  void ShipComic();
  void ShowComicGuidePose();
  void ShowComicHomeControls();
  void ShowImportedComicPanel();
  void ShowPanelImportedMessage();
  void StartComicPanelCopy();
  void StartShipComic();
  void SwitchComicHomeTab();
  void ViewComic();
  void WarnComicChangesLost();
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
static const SceneHandler onSelectImportPanel_3 = &Scene::SelectImportPanel;
static const SceneHandler onSelectImportPanel_2 = &Scene::SelectImportPanel;
static const SceneHandler onSelectComicPanel_2 = &Scene::SelectComicPanel;
static const SceneHandler onSelectImportPanel = &Scene::SelectImportPanel;
static const SceneHandler onAskShipComic = &Scene::AskShipComic;
static const SceneHandler onSelectComicPanel = &Scene::SelectComicPanel;
static const SceneHandler onPressImportPanelOk = &Scene::PressImportPanelOk;
static const SceneHandler onCommitComicTitle = &Scene::CommitComicTitle;
static const SceneHandler onPressCopyPanel = &Scene::PressCopyPanel;
static const SceneHandler onPressOtherComic = &Scene::PressOtherComic;
static const SceneHandler onSelectImportPanel_4 = &Scene::SelectImportPanel;
static const SceneHandler onShowComicGuidePose_2 = &Scene::ShowComicGuidePose;
static const SceneHandler onShowComicGuidePose = &Scene::ShowComicGuidePose;
static const SceneHandler onSwitchComicHomeTab = &Scene::SwitchComicHomeTab;
static const SceneHandler onFinishComicSave = &Scene::FinishComicSave;
static const SceneHandler onOpenComicSavingWindow_2 = &Scene::OpenComicSavingWindow;
static const SceneHandler onViewComic = &Scene::ViewComic;
static const SceneHandler onStartShipComic = &Scene::StartShipComic;
static const SceneHandler onShipComic = &Scene::ShipComic;
static const SceneHandler onLeaveComicHome_2 = &Scene::LeaveComicHome;
static const SceneHandler onAskSaveComicBeforeQuit = &Scene::AskSaveComicBeforeQuit;
static const SceneHandler onFinishSaveAndLeave = &Scene::FinishSaveAndLeave;
static const SceneHandler onAskImportComicPanel = &Scene::AskImportComicPanel;
static const SceneHandler onOpenImportShop = &Scene::OpenImportShop;
static const SceneHandler onEndComicPanelCopy_2 = &Scene::EndComicPanelCopy;
static const SceneHandler onAskQuitComicHome = &Scene::AskQuitComicHome;
static const SceneHandler onOpenComicPanelPainter = &Scene::OpenComicPanelPainter;
static const SceneHandler onPasteComicPanel = &Scene::PasteComicPanel;
static const SceneHandler onDeleteComicPanelAndRefresh = &Scene::DeleteComicPanelAndRefresh;
static const SceneHandler onEndComicPanelCopy = &Scene::EndComicPanelCopy;
static const SceneHandler onSelectComicPanel_4 = &Scene::SelectComicPanel;
static const SceneHandler onReturnToImportShop = &Scene::ReturnToImportShop;
static const SceneHandler onAskSaveComic = &Scene::AskSaveComic;
static const SceneHandler onImportComicPanel = &Scene::ImportComicPanel;
static const SceneHandler onShowPanelImportedMessage = &Scene::ShowPanelImportedMessage;
static const SceneHandler onShowImportedComicPanel = &Scene::ShowImportedComicPanel;
static const SceneHandler onPressPaintComicButton_2 = &Scene::PressPaintComicButton;
static const SceneHandler onAskDeleteComicPanel = &Scene::AskDeleteComicPanel;
static const SceneHandler onCancelComicTitle = &Scene::CancelComicTitle;
static const SceneHandler onShowComicHomeControls_2 = &Scene::ShowComicHomeControls;
static const SceneHandler onShowComicHomeControls = &Scene::ShowComicHomeControls;
static const SceneHandler onCloseComicHome = &Scene::CloseComicHome;
static const unsigned callback_021e2c98[2] = {0x21e2df8, 0x21e2dec};
static const SceneHandler onLeaveComicHome = &Scene::LeaveComicHome;
static const SceneHandler onOpenComicSavingWindow = &Scene::OpenComicSavingWindow;
static const SceneHandler onPressPaintComicButton = &Scene::PressPaintComicButton;
static const SceneHandler onPressImportPanel = &Scene::PressImportPanel;
static const SceneHandler onSelectComicPanel_3 = &Scene::SelectComicPanel;
static const SceneHandler onWarnComicChangesLost = &Scene::WarnComicChangesLost;
static const SceneHandler onPressCancelCopy = &Scene::PressCancelCopy;
static const SceneHandler onOpenImportPanelPicker = &Scene::OpenImportPanelPicker;
static const SceneHandler onPressComicTitleNothing = &Scene::PressComicTitleNothing;
static const SceneHandler onOpenComicTitleKeyboard = &Scene::OpenComicTitleKeyboard;
static const SceneHandler onStartComicPanelCopy = &Scene::StartComicPanelCopy;
static const SceneHandler onPressQuitComicHome = &Scene::PressQuitComicHome;
static const SceneHandler onPressViewComic = &Scene::PressViewComic;
#pragma force_active reset

#pragma define_section TABLE_021e335c ".wwdata.021e335c" abs32 RW
#pragma section TABLE_021e335c begin
extern "C" { const LayoutRecord data_ov014_021e335c[] = {
  {0x10, 32, 180, 32, 13, {54, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressQuitComicHome)},
  {0x10, 96, 180, 32, 13, {57, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskSaveComic)},
  {0x10, 160, 180, 32, 13, {60, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressViewComic)},
  {0x10, 224, 180, 32, 13, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskShipComic)},
}; }
#pragma section TABLE_021e335c end

#pragma define_section TABLE_021e2e9c ".wwdata.021e2e9c" abs32 RW
#pragma section TABLE_021e2e9c begin
extern "C" { const LayoutRecord data_ov014_021e2e9c[] = {
  {0x10, 217, 150, 24, 8, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressPaintComicButton)},
  {0x10, 128, 150, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressImportPanel)},
}; }
#pragma section TABLE_021e2e9c end

#pragma define_section TABLE_021e30a4 ".wwdata.021e30a4" abs32 RW
#pragma section TABLE_021e30a4 begin
extern "C" { const LayoutRecord data_ov014_021e30a4[] = {
  {0x10, 217, 150, 24, 8, {43, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressPaintComicButton_2)},
  {0x10, 39, 150, 24, 8, {51, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressCopyPanel)},
  {0x10, 128, 150, 24, 8, {47, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskDeleteComicPanel)},
}; }
#pragma section TABLE_021e30a4 end

#pragma define_section TABLE_021e2f1c ".wwdata.021e2f1c" abs32 RW
#pragma section TABLE_021e2f1c begin
extern "C" { const LayoutRecord data_ov014_021e2f1c[] = {
  {0x10, 221, 150, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPasteComicPanel)},
  {0x10, 35, 150, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressCancelCopy)},
}; }
#pragma section TABLE_021e2f1c end

#pragma define_section TABLE_021e345c ".wwdata.021e345c" abs32 RW
#pragma section TABLE_021e345c begin
extern "C" { const LayoutRecord data_ov014_021e345c[] = {
  {0x10, 88, 76, 24, 16, {89, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectComicPanel_4)},
  {0x10, 184, 76, 24, 16, {90, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectComicPanel_3)},
  {0x10, 88, 117, 24, 16, {91, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectComicPanel)},
  {0x10, 184, 117, 24, 16, {92, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectComicPanel_2)},
  {0x10, 49, 73, 0, 0, {95, 99, 0, 0}, -1, -1, 0},
  {0x10, 145, 73, 0, 0, {96, 100, 0, 0}, -1, -1, 0},
  {0x10, 49, 114, 0, 0, {97, 101, 0, 0}, -1, -1, 0},
  {0x10, 145, 114, 0, 0, {98, 102, 0, 0}, -1, -1, 0},
  {0x10, 88, 76, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e345c end

#pragma define_section TABLE_021e2f9c ".wwdata.021e2f9c" abs32 RW
#pragma section TABLE_021e2f9c begin
extern "C" { const LayoutRecord data_ov014_021e2f9c[] = {
  {0x10, 95, 96, 64, 8, {74, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPressComicTitleNothing)},
  {0x10, 92, 96, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e2f9c end

#pragma define_section TABLE_021e369c ".wwdata.021e369c" abs32 RW
#pragma section TABLE_021e369c begin
extern "C" { const LayoutRecord data_ov014_021e369c[] = {
  {0x10, 88, 84, 24, 16, {89, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectImportPanel_4)},
  {0x10, 184, 84, 24, 16, {90, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectImportPanel_3)},
  {0x10, 88, 125, 24, 16, {91, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectImportPanel)},
  {0x10, 184, 125, 24, 16, {92, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectImportPanel_2)},
  {0x10, 49, 81, 0, 0, {95, 99, 0, 0}, -1, -1, 0},
  {0x10, 145, 81, 0, 0, {96, 100, 0, 0}, -1, -1, 0},
  {0x10, 49, 122, 0, 0, {97, 101, 0, 0}, -1, -1, 0},
  {0x10, 145, 122, 0, 0, {98, 102, 0, 0}, -1, -1, 0},
  {0x10, 88, 84, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 28, 180, 24, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressOtherComic)},
  {0x10, 228, 180, 24, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressImportPanelOk)},
}; }
#pragma section TABLE_021e369c end
