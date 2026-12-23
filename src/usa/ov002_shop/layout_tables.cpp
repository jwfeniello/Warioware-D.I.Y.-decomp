/* The layout tables of overlay 2 whose handlers its static initializer
 * (__sinit_ov002_021eee1c) fills in: each record places one sprite and names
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
  void ActivateMenuCursorSelection();
  void AnnounceStageThemes();
  void ApplyStageTheme();
  void AskDeleteShelfItem();
  void AskDeleteStageScores();
  void CallClearBgFlagAndCallbacks();
  void ChooseShelfItem();
  void CloseNameKeyboard();
  void CloseSalesRanking();
  void CloseShopShelf();
  void CloseStageMenu();
  void CloseUnlockAnnouncement();
  void ConfirmNameKeyboard();
  void DeleteShelfItem();
  void DeleteStageScores();
  void EditShelfItem();
  void EndKeyboardFade();
  void EndShopNotPlaced();
  void EndShopPlaced();
  void EnterBooth();
  void EnterView();
  void ExitShop();
  void FinishBoothSlide();
  void FinishItemPanelClose();
  void FinishItemPanelOpen();
  void FinishPlacingItem();
  void FinishShopkeeperChange();
  void FinishStagePlateClose();
  void FinishStagePlateOpen();
  void LeaveShop();
  void LeaveShopAfterSaving();
  void LeaveWithoutPlacingItem();
  void LoadItemUnderRankingCursor();
  void LoadMonitorTilemaps();
  void LoadRankedItemWhenIdle();
  void MoveMenuEntryCursor();
  void OnShelfItemDropped();
  void OpenBoothOption();
  void OpenBoothOptionView();
  void OpenNameKeyboard();
  void OpenShopRecordMusic();
  void OpenStageThemeDialog();
  void OpenUnlockAnnouncement();
  void PlayRankedItem();
  void PlaySelectedStage();
  void PlayShelfItem();
  void PrepareSelectedEntryPanel();
  void PressBoothOption();
  void PressHomeOption();
  void PressRankingEntry();
  void RefreshAvailableMenuControls();
  void RefreshMenuPanelWhenReady();
  void ReplaceModeAfterScript();
  void RequestModeAfterScript();
  void ResetBgScrollAndCallbacks();
  void ResetMenuSceneState();
  void ResetViewFade();
  void RestoreDisplayAndClearCallback();
  void ReturnToHomeView();
  void RunUnlockAnnouncement();
  void SaveShelfAndLeave();
  void SelectDialogOption();
  void SelectEntryIfAvailable();
  void SelectFourOptionMenuEntryVisual();
  void SelectMenuCategoryAndLoad();
  void SelectMenuEntryTab();
  void SelectSingleMenuOptionIfChanged();
  void SetBgScrollFromControlX();
  void SetBgScrollFromObjectPos();
  void SetBgScrollOffsetAndClearCallbacks();
  void SetScrollOffsetFromWidget();
  void ShowBoothOptionDisplay();
  void ShowEntryBadgeAndScore();
  void ShowFourOptionMenuScreen();
  void ShowSelectedMenuMessage();
  void SlideToAdjacentBooth();
  void StartBoothSlide();
  void StartItemEditor();
  void StartItemPanelWait();
  void StartItemPlayer();
  void StartStagePlay();
  void StopWhenItemLoaded();
  void TickStageScoresDelay();
  void TickStatRowsDelay();
  void ToggleMenuPanelMode();
  void UnlockStage5();
  void UnlockStage6();
  void UpdateMenuCursorSelection();
  void WaitForItemLoad();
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
static const SceneHandler onShowEntryBadgeAndScore = &Scene::ShowEntryBadgeAndScore;
static const SceneHandler onPressRankingEntry_4 = &Scene::PressRankingEntry;
static const SceneHandler onCloseShopShelf = &Scene::CloseShopShelf;
static const SceneHandler onCloseSalesRanking = &Scene::CloseSalesRanking;
static const SceneHandler onExitShop = &Scene::ExitShop;
static const SceneHandler onReplaceModeAfterScript = &Scene::ReplaceModeAfterScript;
static const SceneHandler onPressRankingEntry_5 = &Scene::PressRankingEntry;
static const SceneHandler onPlayShelfItem = &Scene::PlayShelfItem;
static const SceneHandler onStartBoothSlide = &Scene::StartBoothSlide;
static const SceneHandler onPressRankingEntry_3 = &Scene::PressRankingEntry;
static const SceneHandler onRunUnlockAnnouncement = &Scene::RunUnlockAnnouncement;
static const SceneHandler onPressRankingEntry_2 = &Scene::PressRankingEntry;
static const unsigned callback_021ef7c0[2] = {0xf, 0x1e};
static const SceneHandler onPressRankingEntry = &Scene::PressRankingEntry;
static const SceneHandler onPressRankingEntry_10 = &Scene::PressRankingEntry;
static const SceneHandler onPressRankingEntry_9 = &Scene::PressRankingEntry;
static const SceneHandler onPressRankingEntry_8 = &Scene::PressRankingEntry;
static const SceneHandler onWaitForItemLoad_3 = &Scene::WaitForItemLoad;
static const SceneHandler onSelectEntryIfAvailable_22 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_21 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_20 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_19 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_18 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_17 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_16 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_15 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_14 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_13 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_12 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_11 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onPressRankingEntry_7 = &Scene::PressRankingEntry;
static const SceneHandler onSelectEntryIfAvailable_10 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_9 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_8 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_7 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_6 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_5 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_4 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_3 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSelectEntryIfAvailable_2 = &Scene::SelectEntryIfAvailable;
static const SceneHandler onMoveMenuEntryCursor_3 = &Scene::MoveMenuEntryCursor;
static const SceneHandler onSelectDialogOption_5 = &Scene::SelectDialogOption;
static const SceneHandler onSelectMenuEntryTab_3 = &Scene::SelectMenuEntryTab;
static const SceneHandler onSelectDialogOption_4 = &Scene::SelectDialogOption;
static const SceneHandler onSelectDialogOption_3 = &Scene::SelectDialogOption;
static const SceneHandler onSelectMenuEntryTab_2 = &Scene::SelectMenuEntryTab;
static const SceneHandler onPressBoothOption_14 = &Scene::PressBoothOption;
static const SceneHandler onToggleMenuPanelMode = &Scene::ToggleMenuPanelMode;
static const SceneHandler onFinishStagePlateOpen_2 = &Scene::FinishStagePlateOpen;
static const SceneHandler onExitShop_4 = &Scene::ExitShop;
static const SceneHandler onEnterBooth = &Scene::EnterBooth;
static const SceneHandler onConfirmNameKeyboard = &Scene::ConfirmNameKeyboard;
static const SceneHandler onChooseShelfItem = &Scene::ChooseShelfItem;
static const SceneHandler onCloseShopShelf_3 = &Scene::CloseShopShelf;
static const SceneHandler onAskDeleteShelfItem_3 = &Scene::AskDeleteShelfItem;
static const SceneHandler onEditShelfItem_2 = &Scene::EditShelfItem;
static const SceneHandler onPlayShelfItem_2 = &Scene::PlayShelfItem;
static const SceneHandler onLoadMonitorTilemaps = &Scene::LoadMonitorTilemaps;
static const SceneHandler onExitShop_3 = &Scene::ExitShop;
static const SceneHandler onRefreshAvailableMenuControls = &Scene::RefreshAvailableMenuControls;
static const SceneHandler onAnnounceStageThemes = &Scene::AnnounceStageThemes;
static const SceneHandler onPressBoothOption_13 = &Scene::PressBoothOption;
static const SceneHandler onOpenStageThemeDialog_2 = &Scene::OpenStageThemeDialog;
static const SceneHandler onTickStatRowsDelay = &Scene::TickStatRowsDelay;
static const SceneHandler onFinishShopkeeperChange = &Scene::FinishShopkeeperChange;
static const SceneHandler onTickStageScoresDelay = &Scene::TickStageScoresDelay;
static const SceneHandler onPressBoothOption_12 = &Scene::PressBoothOption;
static const SceneHandler onUpdateMenuCursorSelection_2 = &Scene::UpdateMenuCursorSelection;
static const SceneHandler onFinishBoothSlide = &Scene::FinishBoothSlide;
static const SceneHandler onUnlockStage6 = &Scene::UnlockStage6;
static const SceneHandler onRunUnlockAnnouncement_2 = &Scene::RunUnlockAnnouncement;
static const SceneHandler onReturnToHomeView_2 = &Scene::ReturnToHomeView;
static const SceneHandler onPrepareSelectedEntryPanel = &Scene::PrepareSelectedEntryPanel;
static const SceneHandler onSlideToAdjacentBooth_4 = &Scene::SlideToAdjacentBooth;
static const SceneHandler onSlideToAdjacentBooth_3 = &Scene::SlideToAdjacentBooth;
static const SceneHandler onStartItemEditor = &Scene::StartItemEditor;
static const SceneHandler onPressHomeOption_8 = &Scene::PressHomeOption;
static const SceneHandler onPressBoothOption_11 = &Scene::PressBoothOption;
static const SceneHandler onLeaveShop_5 = &Scene::LeaveShop;
static const SceneHandler onPressBoothOption_10 = &Scene::PressBoothOption;
static const SceneHandler onPressHomeOption_7 = &Scene::PressHomeOption;
static const SceneHandler onOpenNameKeyboard = &Scene::OpenNameKeyboard;
static const SceneHandler onRestoreDisplayAndClearCallback = &Scene::RestoreDisplayAndClearCallback;
static const SceneHandler onStartItemPanelWait_3 = &Scene::StartItemPanelWait;
static const SceneHandler onUnlockStage5 = &Scene::UnlockStage5;
static const SceneHandler onOpenBoothOptionView = &Scene::OpenBoothOptionView;
static const SceneHandler onPressHomeOption_6 = &Scene::PressHomeOption;
static const SceneHandler onPressHomeOption_5 = &Scene::PressHomeOption;
static const SceneHandler onPressHomeOption_4 = &Scene::PressHomeOption;
static const SceneHandler onPressHomeOption_3 = &Scene::PressHomeOption;
static const SceneHandler onPressBoothOption_9 = &Scene::PressBoothOption;
static const SceneHandler onSlideToAdjacentBooth_2 = &Scene::SlideToAdjacentBooth;
static const SceneHandler onPressHomeOption_2 = &Scene::PressHomeOption;
static const SceneHandler onLeaveWithoutPlacingItem = &Scene::LeaveWithoutPlacingItem;
static const SceneHandler onRefreshMenuPanelWhenReady = &Scene::RefreshMenuPanelWhenReady;
static const SceneHandler onStartItemPanelWait_2 = &Scene::StartItemPanelWait;
static const SceneHandler onFinishPlacingItem = &Scene::FinishPlacingItem;
static const SceneHandler onSelectMenuCategoryAndLoad = &Scene::SelectMenuCategoryAndLoad;
static const SceneHandler onSelectFourOptionMenuEntryVisual = &Scene::SelectFourOptionMenuEntryVisual;
static const SceneHandler onStartStagePlay_2 = &Scene::StartStagePlay;
static const SceneHandler onPlayRankedItem_2 = &Scene::PlayRankedItem;
static const SceneHandler onStopWhenItemLoaded_2 = &Scene::StopWhenItemLoaded;
static const SceneHandler onLoadRankedItemWhenIdle_2 = &Scene::LoadRankedItemWhenIdle;
static const SceneHandler onStopWhenItemLoaded = &Scene::StopWhenItemLoaded;
static const SceneHandler onPressBoothOption_8 = &Scene::PressBoothOption;
static const SceneHandler onStartStagePlay = &Scene::StartStagePlay;
static const SceneHandler onDeleteStageScores = &Scene::DeleteStageScores;
static const SceneHandler onApplyStageTheme = &Scene::ApplyStageTheme;
static const SceneHandler onSelectSingleMenuOptionIfChanged_2 = &Scene::SelectSingleMenuOptionIfChanged;
static const SceneHandler onAskDeleteShelfItem_2 = &Scene::AskDeleteShelfItem;
static const SceneHandler onSelectMenuEntryTab = &Scene::SelectMenuEntryTab;
static const SceneHandler onEndShopNotPlaced = &Scene::EndShopNotPlaced;
static const SceneHandler onMoveMenuEntryCursor_2 = &Scene::MoveMenuEntryCursor;
static const SceneHandler onEndShopPlaced = &Scene::EndShopPlaced;
static const SceneHandler onLeaveShop_4 = &Scene::LeaveShop;
static const SceneHandler onOpenShopRecordMusic = &Scene::OpenShopRecordMusic;
static const SceneHandler onLeaveShop_3 = &Scene::LeaveShop;
static const SceneHandler onLeaveShop_2 = &Scene::LeaveShop;
static const SceneHandler onOpenStageThemeDialog = &Scene::OpenStageThemeDialog;
static const SceneHandler onLoadRankedItemWhenIdle = &Scene::LoadRankedItemWhenIdle;
static const SceneHandler onLoadItemUnderRankingCursor = &Scene::LoadItemUnderRankingCursor;
static const SceneHandler onWaitForItemLoad_2 = &Scene::WaitForItemLoad;
static const SceneHandler onStartItemPanelWait = &Scene::StartItemPanelWait;
static const SceneHandler onLeaveShop = &Scene::LeaveShop;
static const SceneHandler onSelectEntryIfAvailable = &Scene::SelectEntryIfAvailable;
static const SceneHandler onSetBgScrollFromControlX_2 = &Scene::SetBgScrollFromControlX;
static const SceneHandler onShowBoothOptionDisplay = &Scene::ShowBoothOptionDisplay;
static const SceneHandler onCallClearBgFlagAndCallbacks = &Scene::CallClearBgFlagAndCallbacks;
static const SceneHandler onSetBgScrollFromControlX = &Scene::SetBgScrollFromControlX;
static const SceneHandler onResetBgScrollAndCallbacks = &Scene::ResetBgScrollAndCallbacks;
static const SceneHandler onSelectDialogOption_2 = &Scene::SelectDialogOption;
static const SceneHandler onFinishItemPanelClose = &Scene::FinishItemPanelClose;
static const SceneHandler onSelectDialogOption = &Scene::SelectDialogOption;
static const SceneHandler onFinishStagePlateClose_2 = &Scene::FinishStagePlateClose;
static const SceneHandler onFinishStagePlateOpen = &Scene::FinishStagePlateOpen;
static const SceneHandler onFinishStagePlateClose = &Scene::FinishStagePlateClose;
static const SceneHandler onSetBgScrollOffsetAndClearCallbacks = &Scene::SetBgScrollOffsetAndClearCallbacks;
static const SceneHandler onCloseNameKeyboard = &Scene::CloseNameKeyboard;
static const SceneHandler onRequestModeAfterScript = &Scene::RequestModeAfterScript;
static const SceneHandler onAskDeleteStageScores_2 = &Scene::AskDeleteStageScores;
static const SceneHandler onLeaveShopAfterSaving = &Scene::LeaveShopAfterSaving;
static const SceneHandler onActivateMenuCursorSelection = &Scene::ActivateMenuCursorSelection;
static const SceneHandler onOnShelfItemDropped = &Scene::OnShelfItemDropped;
static const SceneHandler onSetBgScrollFromObjectPos = &Scene::SetBgScrollFromObjectPos;
static const SceneHandler onCloseUnlockAnnouncement_3 = &Scene::CloseUnlockAnnouncement;
static const SceneHandler onWaitForItemLoad = &Scene::WaitForItemLoad;
static const SceneHandler onPressHomeOption = &Scene::PressHomeOption;
static const SceneHandler onPressBoothOption_7 = &Scene::PressBoothOption;
static const SceneHandler onSlideToAdjacentBooth = &Scene::SlideToAdjacentBooth;
static const SceneHandler onPressBoothOption_6 = &Scene::PressBoothOption;
static const SceneHandler onSelectSingleMenuOptionIfChanged = &Scene::SelectSingleMenuOptionIfChanged;
static const SceneHandler onPressBoothOption_5 = &Scene::PressBoothOption;
static const SceneHandler onShowSelectedMenuMessage = &Scene::ShowSelectedMenuMessage;
static const SceneHandler onPressBoothOption_4 = &Scene::PressBoothOption;
static const SceneHandler onPressBoothOption_3 = &Scene::PressBoothOption;
static const SceneHandler onReturnToHomeView = &Scene::ReturnToHomeView;
static const SceneHandler onCloseSalesRanking_2 = &Scene::CloseSalesRanking;
static const SceneHandler onUpdateMenuCursorSelection = &Scene::UpdateMenuCursorSelection;
static const SceneHandler onAskDeleteShelfItem = &Scene::AskDeleteShelfItem;
static const SceneHandler onStartItemPlayer_2 = &Scene::StartItemPlayer;
static const SceneHandler onCloseShopShelf_2 = &Scene::CloseShopShelf;
static const SceneHandler onDeleteShelfItem = &Scene::DeleteShelfItem;
static const SceneHandler onStartItemPlayer = &Scene::StartItemPlayer;
static const SceneHandler onSaveShelfAndLeave = &Scene::SaveShelfAndLeave;
static const SceneHandler onPlayRankedItem = &Scene::PlayRankedItem;
static const SceneHandler onAskDeleteStageScores = &Scene::AskDeleteStageScores;
static const SceneHandler onCloseStageMenu = &Scene::CloseStageMenu;
static const SceneHandler onPlaySelectedStage = &Scene::PlaySelectedStage;
static const SceneHandler onResetViewFade = &Scene::ResetViewFade;
static const SceneHandler onFinishItemPanelOpen = &Scene::FinishItemPanelOpen;
static const SceneHandler onResetMenuSceneState = &Scene::ResetMenuSceneState;
static const SceneHandler onOpenUnlockAnnouncement = &Scene::OpenUnlockAnnouncement;
static const SceneHandler onExitShop_2 = &Scene::ExitShop;
static const SceneHandler onPressBoothOption_2 = &Scene::PressBoothOption;
static const SceneHandler onEnterView = &Scene::EnterView;
static const SceneHandler onCloseUnlockAnnouncement_2 = &Scene::CloseUnlockAnnouncement;
static const SceneHandler onCloseUnlockAnnouncement = &Scene::CloseUnlockAnnouncement;
static const SceneHandler onPressRankingEntry_6 = &Scene::PressRankingEntry;
static const SceneHandler onOpenBoothOption = &Scene::OpenBoothOption;
static const SceneHandler onEndKeyboardFade = &Scene::EndKeyboardFade;
static const SceneHandler onMoveMenuEntryCursor = &Scene::MoveMenuEntryCursor;
static const SceneHandler onSetScrollOffsetFromWidget = &Scene::SetScrollOffsetFromWidget;
static const SceneHandler onPressBoothOption = &Scene::PressBoothOption;
static const SceneHandler onShowFourOptionMenuScreen = &Scene::ShowFourOptionMenuScreen;
static const SceneHandler onEditShelfItem = &Scene::EditShelfItem;
#pragma force_active reset

#pragma define_section TABLE_021f088c ".wwdata.021f088c" abs32 RW
#pragma section TABLE_021f088c begin
extern "C" { const LayoutRecord data_ov002_021f088c[] = {
  {0x10, 68, 50, 52, 34, {73, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_7)},
  {0x10, 188, 50, 52, 34, {74, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption)},
  {0x10, 68, 126, 52, 34, {75, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_6)},
  {0x10, 188, 126, 52, 34, {76, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_3)},
  {0x10, -128, -96, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 44, 20, 0, 0, {79, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_4)},
  {0x10, 212, 20, 0, 0, {83, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_8)},
  {0x10, 44, 96, 0, 0, {81, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_5)},
  {0x10, 212, 96, 0, 0, {77, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressHomeOption_2)},
}; }
#pragma section TABLE_021f088c end

#pragma define_section TABLE_021f0dcc ".wwdata.021f0dcc" abs32 RW
#pragma section TABLE_021f0dcc begin
extern "C" { const LayoutRecord data_ov002_021f0dcc[] = {
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_11)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_6)},
  {0x10, 132, 120, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_10)},
  {0x10, -128, -96, 0, 0, {104, 105, 0, 0}, -1, -1, 0},
  {0x10, 198, 38, 0, 0, {85, 87, 89, 0}, -1, -1, 0},
  {0x10, 58, 38, 0, 0, {91, 93, 95, 0}, -1, -1, 0},
  {0x10, 96, 94, 0, 0, {97, 99, 97, 0}, -1, -1, 0},
  {0x10, 128, 29, 16, 12, {152, 0, 0, 0}, -1, 236, 0, static_cast<ControlHandler>(onSlideToAdjacentBooth_2)},
  {0x10, 128, 154, 16, 12, {158, 0, 0, 0}, -1, 237, 0, static_cast<ControlHandler>(onSlideToAdjacentBooth)},
  {0x10, 34, 88, 12, 16, {156, 0, 0, 0}, -1, 236, 0, static_cast<ControlHandler>(onSlideToAdjacentBooth_4)},
  {0x10, 222, 88, 12, 16, {154, 0, 0, 0}, -1, 237, 0, static_cast<ControlHandler>(onSlideToAdjacentBooth_3)},
  {0x10, 128, 7, 0, 0, {160, 161, 0, 0}, -1, -1, 0},
  {0x10, 128, 179, 0, 0, {162, 163, 0, 0}, -1, -1, 0},
  {0x10, 9, 88, 0, 0, {160, 162, 0, 0}, -1, -1, 0},
  {0x10, 247, 88, 0, 0, {161, 163, 0, 0}, -1, -1, 0},
  {0x10, 208, 8, 0, 0, {164, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f0dcc end

#pragma define_section TABLE_021f0acc ".wwdata.021f0acc" abs32 RW
#pragma section TABLE_021f0acc begin
extern "C" { const LayoutRecord gShopBoothOptionLayouts[] = {
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_5)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_3)},
  {0x10, 128, 112, 26, 26, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_4)},
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_7)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_2)},
  {0x10, 132, 120, 30, 18, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_9)},
  {0x10, 172, 88, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption)},
  {0x10, 84, 88, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_8)},
  {0x10, 132, 120, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_14)},
  {0x10, 128, 89, 48, 20, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectSingleMenuOptionIfChanged)},
  {0x10, 84, 64, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_13)},
  {0x10, -256, -192, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressBoothOption_12)},
}; }
#pragma section TABLE_021f0acc end

#pragma define_section TABLE_021f0354 ".wwdata.021f0354" abs32 RW
#pragma section TABLE_021f0354 begin
extern "C" { const LayoutRecord data_ov002_021f0354[] = {
  {0x10, 128, 89, 48, 20, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectSingleMenuOptionIfChanged_2)},
  {0x10, -128, -96, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 68, 0, 0, {101, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f0354 end

#pragma define_section TABLE_021f170c ".wwdata.021f170c" abs32 RW
#pragma section TABLE_021f170c begin
extern "C" { const LayoutRecord data_ov002_021f170c[] = {
  {0x10, 34, 13, 28, 8, {168, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMenuEntryTab_2)},
  {0x10, 110, 13, 42, 8, {170, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMenuEntryTab_3)},
  {0x10, 193, 13, 32, 8, {172, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMenuEntryTab)},
  {0x10, 25, 67, 24, 16, {177, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onMoveMenuEntryCursor_3)},
  {0x10, 25, 102, 24, 16, {179, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onMoveMenuEntryCursor)},
  {0x10, 25, 137, 24, 16, {181, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onMoveMenuEntryCursor_2)},
  {0x10, 34, 13, 0, 0, {174, 0, 0, 0}, -1, -1, 0},
  {0x10, 25, 67, 0, 0, {183, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 169, 0, 0, {184, 185, 187, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f170c end

#pragma define_section TABLE_021f11cc ".wwdata.021f11cc" abs32 RW
#pragma section TABLE_021f11cc begin
extern "C" { const LayoutRecord data_ov002_021f11cc[] = {
  {0x10, 153, 40, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_6)},
  {0x10, 153, 53, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_3)},
  {0x10, 153, 66, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry)},
  {0x10, 153, 79, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_2)},
  {0x10, 153, 92, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_4)},
  {0x10, 153, 105, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_5)},
  {0x10, 153, 118, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_7)},
  {0x10, 153, 131, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_10)},
  {0x10, 153, 144, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_9)},
  {0x10, 153, 157, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressRankingEntry_8)},
  {0x10, 61, 40, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 53, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 66, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 79, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 92, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 105, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 118, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 131, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 144, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 157, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 153, 40, 0, 0, {201, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f11cc end

#pragma define_section TABLE_021f1d4c ".wwdata.021f1d4c" abs32 RW
#pragma section TABLE_021f1d4c begin
extern "C" { const LayoutRecord gShopStageTileLayout[] = {
  {0x10, 45, 54, 16, 16, {117, 118, 119, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_22)},
  {0x10, 75, 54, 16, 16, {117, 120, 121, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_21)},
  {0x10, 30, 88, 16, 16, {117, 122, 123, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_20)},
  {0x10, 60, 88, 16, 16, {117, 124, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_19)},
  {0x10, 90, 88, 16, 16, {117, 126, 127, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_18)},
  {0x10, 45, 122, 16, 16, {139, 141, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_17)},
  {0x10, 75, 122, 16, 16, {139, 143, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_16)},
  {0x10, -128, 256, 0, 0, {139, 145, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_15)},
  {0x10, -128, 256, 0, 0, {139, 147, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_14)},
  {0x10, 181, 54, 16, 16, {129, 129, 130, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_13)},
  {0x10, 211, 54, 16, 16, {131, 131, 132, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_12)},
  {0x10, 166, 88, 16, 16, {133, 133, 134, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_11)},
  {0x10, 196, 88, 16, 16, {135, 135, 136, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable)},
  {0x10, 226, 88, 16, 16, {137, 137, 138, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_10)},
  {0x10, 181, 122, 16, 16, {139, 140, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_9)},
  {0x10, 211, 122, 16, 16, {139, 142, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_8)},
  {0x10, -128, 256, 0, 0, {139, 144, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_7)},
  {0x10, -128, 256, 0, 0, {139, 146, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_6)},
  {0x10, 128, 54, 16, 16, {139, 141, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_5)},
  {0x10, 128, 88, 16, 16, {139, 143, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_4)},
  {0x10, 128, 122, 16, 16, {139, 145, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_3)},
  {0x10, -128, 256, 0, 0, {139, 147, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectEntryIfAvailable_2)},
  {0x10, 49, 44, 0, 0, {108, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 22, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 22, 0, 0, {115, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 22, 0, 0, {116, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f1d4c end

#pragma define_section TABLE_021f070c ".wwdata.021f070c" abs32 RW
#pragma section TABLE_021f070c begin
extern "C" { const LayoutRecord data_ov002_021f070c[] = {
  {0x10, 76, 88, 9, 9, {212, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDialogOption_5)},
  {0x10, 108, 88, 9, 9, {213, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDialogOption_2)},
  {0x10, 132, 88, 9, 9, {214, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDialogOption_4)},
  {0x10, 156, 88, 9, 9, {215, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDialogOption_3)},
  {0x10, 180, 88, 9, 9, {216, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectDialogOption)},
  {0x10, 76, 88, 0, 0, {111, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f070c end

#pragma define_section TABLE_021f014c ".wwdata.021f014c" abs32 RW
#pragma section TABLE_021f014c begin
extern "C" { const LayoutRecord data_ov002_021f014c[] = {
  {0x10, 36, 12, 0, 0, {44, 41, 0, 0}, -1, -1, 0},
  {0x10, 239, 12, 12, 8, {148, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onToggleMenuPanelMode)},
}; }
#pragma section TABLE_021f014c end

#pragma define_section TABLE_021f01cc ".wwdata.021f01cc" abs32 RW
#pragma section TABLE_021f01cc begin
extern "C" { const LayoutRecord data_ov002_021f01cc[] = {
  {0x10, 16, 177, 10, 10, {47, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onExitShop_4)},
  {0x10, 224, 177, 29, 16, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onEnterBooth)},
}; }
#pragma section TABLE_021f01cc end

#pragma define_section TABLE_021f060c ".wwdata.021f060c" abs32 RW
#pragma section TABLE_021f060c begin
extern "C" { const LayoutRecord data_ov002_021f060c[] = {
  {0x10, 32, 177, 29, 16, {51, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onCloseShopShelf_3)},
  {0x10, 96, 177, 29, 16, {61, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskDeleteShelfItem_3)},
  {0x10, 160, 177, 29, 16, {59, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onEditShelfItem_2)},
  {0x10, 224, 177, 29, 16, {55, 69, 57, 0}, -1, 7, 0, static_cast<ControlHandler>(onPlayShelfItem_2)},
}; }
#pragma section TABLE_021f060c end

#pragma define_section TABLE_021efff0 ".wwdata.021efff0" abs32 RW
#pragma section TABLE_021efff0 begin
extern "C" { const LayoutRecord data_ov002_021efff0[] = {
  {0x10, 32, 177, 29, 16, {65, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onExitShop_3)},
}; }
#pragma section TABLE_021efff0 end

#pragma define_section TABLE_021f0030 ".wwdata.021f0030" abs32 RW
#pragma section TABLE_021f0030 begin
extern "C" { const LayoutRecord data_ov002_021f0030[] = {
  {0x10, 224, 177, 29, 16, {63, 0, 0, 0}, -1, 7, 0, 0},
}; }
#pragma section TABLE_021f0030 end

#pragma define_section TABLE_021f0070 ".wwdata.021f0070" abs32 RW
#pragma section TABLE_021f0070 begin
extern "C" { const LayoutRecord data_ov002_021f0070[] = {
  {0x10, 96, 177, 29, 16, {67, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onAskDeleteStageScores_2)},
}; }
#pragma section TABLE_021f0070 end

#pragma define_section TABLE_021f00b0 ".wwdata.021f00b0" abs32 RW
#pragma section TABLE_021f00b0 begin
extern "C" { const LayoutRecord data_ov002_021f00b0[] = {
  {0x10, 160, 177, 29, 16, {71, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onOpenStageThemeDialog_2)},
}; }
#pragma section TABLE_021f00b0 end
