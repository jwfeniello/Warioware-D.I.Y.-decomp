/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_02207008) fills in: each record places one sprite and names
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
  void ActivateArrangementPanel();
  void AnimateArrangementPanFigure();
  void AnimateArrangementUndoButton();
  void ApplyArrangementInstrument();
  void ApplyFirstSoundPatternAndPrompt();
  void ApplySecondSoundPatternAndPrompt();
  void ApplySoundControlAndRefresh();
  void BeginPatternCopySelection();
  void BeginSoundControlEdit();
  void BeginSoundSelection();
  void CallWithFlagTrue_021f3264();
  void CallWithFlagTrue_021f32dc();
  void ChooseSoundPanelPosition();
  void CloseArrangementInstrumentPicker();
  void CloseArrangementPanPicker();
  void CloseArrangementVolumePicker();
  void ConfirmSoundEditorSaveRoute();
  void DragArrangementEndMarker();
  void DragArrangementPattern_021f0e64();
  void DragTempoSlider();
  void DrawArrangementInstrumentFrame();
  void DrawArrangementPickerFrame();
  void DropArrangementEndMarker();
  void DropArrangementPattern();
  void ExitMusicEditorToSceneMode4_Style3();
  void ExitMusicEditorToSceneMode4_Style5();
  void ExitMusicEditorToSceneMode4_Style5_Flag1();
  void ExitSceneAndClearFlag_021f3438();
  void GrabArrangementEndMarker();
  void HandleArrangementPauseButton();
  void HandleArrangementPlayButton();
  void HandleArrangementStopButton();
  void InitSoundControlPositionAndHide();
  void MoveArrangementPattern();
  void OpenArrangementBarMenu();
  void OpenPromptWithModeFlag_021f3378();
  void OpenSoundControlSelectionPrompt_021f1c64();
  void OpenTrackSettingPicker();
  void PasteCopiedSoundPattern();
  void PrepareSongEditorExit();
  void RedoArrangementEdit();
  void RefreshSoundPatternArrangement_021efb48();
  void RefreshSoundPatternPrompt();
  void ResetAnimationAndClearSceneFlag_021f4ac0();
  void ResetButtonAndUpdatePatternToggle();
  void ResetCallbackAndClearFlags();
  void ResetPanelCursorPositions();
  void ResetSoundControlState();
  void ResetSoundPromptControls();
  void RestoreSoundPanel();
  void SelectArrangementBar();
  void SelectArrangementPickerKind();
  void SelectArrangementPickerTrack();
  void SelectArrangementVolumeOption();
  void SelectAvailableSlot();
  void SelectPanPickerOption();
  void SetVisibleFalse_021f32ec();
  void SetVisibleFalse_021f330c();
  void SetVisibleTrue_021f32fc();
  void SetVisibleTrue_021f331c();
  void SetupPanelPrompt_021ef5b0();
  void SetupSoundPanel();
  void ShowSoundEditorControls();
  void ShowSoundPanelPrompt();
  void StartTransitionAndSetCursor_021ef888();
  void SwitchSelectedSoundTrack();
  void TogglePlayButton();
  void ToggleSongOptionButton();
  void UndoArrangementEdit();
  void UnlockArrangementPicker();
  void UnlockArrangementPickerB();
  void UnlockArrangementPickerC();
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
static const SceneHandler onSelectArrangementBar_5 = &Scene::SelectArrangementBar;
static const SceneHandler onAnimateArrangementUndoButton = &Scene::AnimateArrangementUndoButton;
static const SceneHandler onOpenSoundControlSelectionPrompt_021f1c64 = &Scene::OpenSoundControlSelectionPrompt_021f1c64;
static const SceneHandler onResetSoundPromptControls = &Scene::ResetSoundPromptControls;
static const SceneHandler onSelectArrangementBar_6 = &Scene::SelectArrangementBar;
static const SceneHandler onOpenArrangementBarMenu = &Scene::OpenArrangementBarMenu;
static const SceneHandler onSelectArrangementBar_3 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_4 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_2 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_24 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_23 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_22 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_21 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_20 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_19 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_18 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_17 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_16 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_15 = &Scene::SelectArrangementBar;
static const SceneHandler onToggleSongOptionButton = &Scene::ToggleSongOptionButton;
static const SceneHandler onMoveArrangementPattern = &Scene::MoveArrangementPattern;
static const SceneHandler onResetSoundControlState = &Scene::ResetSoundControlState;
static const SceneHandler onSelectArrangementPickerTrack_5 = &Scene::SelectArrangementPickerTrack;
static const SceneHandler onSelectArrangementPickerTrack_4 = &Scene::SelectArrangementPickerTrack;
static const SceneHandler onSelectArrangementPickerTrack_3 = &Scene::SelectArrangementPickerTrack;
static const SceneHandler onSelectArrangementPickerTrack_2 = &Scene::SelectArrangementPickerTrack;
static const SceneHandler onSelectArrangementPickerTrack = &Scene::SelectArrangementPickerTrack;
static const SceneHandler onSelectArrangementPickerKind_3 = &Scene::SelectArrangementPickerKind;
static const SceneHandler onSelectArrangementPickerKind_2 = &Scene::SelectArrangementPickerKind;
static const SceneHandler onSelectArrangementPickerKind = &Scene::SelectArrangementPickerKind;
static const SceneHandler onOpenTrackSettingPicker = &Scene::OpenTrackSettingPicker;
static const SceneHandler onSelectArrangementVolumeOption_5 = &Scene::SelectArrangementVolumeOption;
static const SceneHandler onSelectArrangementVolumeOption_4 = &Scene::SelectArrangementVolumeOption;
static const SceneHandler onSelectArrangementVolumeOption_3 = &Scene::SelectArrangementVolumeOption;
static const SceneHandler onSelectArrangementVolumeOption_2 = &Scene::SelectArrangementVolumeOption;
static const SceneHandler onSelectArrangementVolumeOption = &Scene::SelectArrangementVolumeOption;
static const SceneHandler onSelectArrangementBar_14 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectPanPickerOption_5 = &Scene::SelectPanPickerOption;
static const SceneHandler onSelectPanPickerOption_4 = &Scene::SelectPanPickerOption;
static const SceneHandler onSelectPanPickerOption_3 = &Scene::SelectPanPickerOption;
static const SceneHandler onSelectPanPickerOption_2 = &Scene::SelectPanPickerOption;
static const SceneHandler onSelectPanPickerOption = &Scene::SelectPanPickerOption;
static const SceneHandler onDrawArrangementInstrumentFrame = &Scene::DrawArrangementInstrumentFrame;
static const SceneHandler onCallWithFlagTrue_021f32dc = &Scene::CallWithFlagTrue_021f32dc;
static const SceneHandler onUnlockArrangementPickerB_2 = &Scene::UnlockArrangementPickerB;
static const SceneHandler onApplyArrangementInstrument = &Scene::ApplyArrangementInstrument;
static const SceneHandler onOpenPromptWithModeFlag_021f3378 = &Scene::OpenPromptWithModeFlag_021f3378;
static const SceneHandler onAnimateArrangementPanFigure = &Scene::AnimateArrangementPanFigure;
static const SceneHandler onSetupSoundPanel = &Scene::SetupSoundPanel;
static const SceneHandler onUnlockArrangementPickerC = &Scene::UnlockArrangementPickerC;
static const SceneHandler onSelectArrangementBar_13 = &Scene::SelectArrangementBar;
static const SceneHandler onSetVisibleTrue_021f32fc = &Scene::SetVisibleTrue_021f32fc;
static const SceneHandler onHandleArrangementPlayButton_4 = &Scene::HandleArrangementPlayButton;
static const SceneHandler onCloseArrangementPanPicker = &Scene::CloseArrangementPanPicker;
static const SceneHandler onDragTempoSlider = &Scene::DragTempoSlider;
static const SceneHandler onApplySecondSoundPatternAndPrompt = &Scene::ApplySecondSoundPatternAndPrompt;
static const SceneHandler onRefreshSoundPatternArrangement_021efb48 = &Scene::RefreshSoundPatternArrangement_021efb48;
static const SceneHandler onBeginSoundControlEdit = &Scene::BeginSoundControlEdit;
static const SceneHandler onSetVisibleFalse_021f330c = &Scene::SetVisibleFalse_021f330c;
static const SceneHandler onExitMusicEditorToSceneMode4_Style5_Flag1 = &Scene::ExitMusicEditorToSceneMode4_Style5_Flag1;
static const SceneHandler onSetVisibleTrue_021f331c = &Scene::SetVisibleTrue_021f331c;
static const SceneHandler onSwitchSelectedSoundTrack = &Scene::SwitchSelectedSoundTrack;
static const SceneHandler onExitSceneAndClearFlag_021f3438_4 = &Scene::ExitSceneAndClearFlag_021f3438;
static const SceneHandler onBeginSoundSelection = &Scene::BeginSoundSelection;
static const SceneHandler onPrepareSongEditorExit = &Scene::PrepareSongEditorExit;
static const SceneHandler onExitMusicEditorToSceneMode4_Style5 = &Scene::ExitMusicEditorToSceneMode4_Style5;
static const SceneHandler onConfirmSoundEditorSaveRoute = &Scene::ConfirmSoundEditorSaveRoute;
static const SceneHandler onShowSoundEditorControls = &Scene::ShowSoundEditorControls;
static const SceneHandler onExitSceneAndClearFlag_021f3438_3 = &Scene::ExitSceneAndClearFlag_021f3438;
static const SceneHandler onSelectArrangementBar_12 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_11 = &Scene::SelectArrangementBar;
static const SceneHandler onUnlockArrangementPickerB = &Scene::UnlockArrangementPickerB;
static const SceneHandler onDropArrangementPattern = &Scene::DropArrangementPattern;
static const SceneHandler onDragArrangementPattern_021f0e64 = &Scene::DragArrangementPattern_021f0e64;
static const SceneHandler onDropArrangementEndMarker = &Scene::DropArrangementEndMarker;
static const SceneHandler onDragArrangementEndMarker = &Scene::DragArrangementEndMarker;
static const SceneHandler onResetCallbackAndClearFlags = &Scene::ResetCallbackAndClearFlags;
static const SceneHandler onExitMusicEditorToSceneMode4_Style3 = &Scene::ExitMusicEditorToSceneMode4_Style3;
static const SceneHandler onUndoArrangementEdit = &Scene::UndoArrangementEdit;
static const SceneHandler onRedoArrangementEdit = &Scene::RedoArrangementEdit;
static const SceneHandler onResetAnimationAndClearSceneFlag_021f4ac0 = &Scene::ResetAnimationAndClearSceneFlag_021f4ac0;
static const SceneHandler onHandleArrangementPlayButton_3 = &Scene::HandleArrangementPlayButton;
static const SceneHandler onResetPanelCursorPositions = &Scene::ResetPanelCursorPositions;
static const SceneHandler onDrawArrangementPickerFrame = &Scene::DrawArrangementPickerFrame;
static const SceneHandler onCallWithFlagTrue_021f3264 = &Scene::CallWithFlagTrue_021f3264;
static const SceneHandler onCloseArrangementInstrumentPicker = &Scene::CloseArrangementInstrumentPicker;
static const SceneHandler onRefreshSoundPatternPrompt = &Scene::RefreshSoundPatternPrompt;
static const SceneHandler onInitSoundControlPositionAndHide = &Scene::InitSoundControlPositionAndHide;
static const SceneHandler onShowSoundPanelPrompt = &Scene::ShowSoundPanelPrompt;
static const SceneHandler onCloseArrangementVolumePicker = &Scene::CloseArrangementVolumePicker;
static const SceneHandler onApplyFirstSoundPatternAndPrompt = &Scene::ApplyFirstSoundPatternAndPrompt;
static const SceneHandler onHandleArrangementPlayButton_2 = &Scene::HandleArrangementPlayButton;
static const SceneHandler onOpenArrangementBarMenu_2 = &Scene::OpenArrangementBarMenu;
static const SceneHandler onStartTransitionAndSetCursor_021ef888 = &Scene::StartTransitionAndSetCursor_021ef888;
static const SceneHandler onPasteCopiedSoundPattern = &Scene::PasteCopiedSoundPattern;
static const SceneHandler onSetupPanelPrompt_021ef5b0 = &Scene::SetupPanelPrompt_021ef5b0;
static const SceneHandler onSelectAvailableSlot = &Scene::SelectAvailableSlot;
static const SceneHandler onHandleArrangementPlayButton = &Scene::HandleArrangementPlayButton;
static const SceneHandler onResetButtonAndUpdatePatternToggle_2 = &Scene::ResetButtonAndUpdatePatternToggle;
static const SceneHandler onUnlockArrangementPicker = &Scene::UnlockArrangementPicker;
static const SceneHandler onRestoreSoundPanel = &Scene::RestoreSoundPanel;
static const SceneHandler onSelectArrangementBar_10 = &Scene::SelectArrangementBar;
static const SceneHandler onGrabArrangementEndMarker = &Scene::GrabArrangementEndMarker;
static const SceneHandler onTogglePlayButton = &Scene::TogglePlayButton;
static const SceneHandler onSelectArrangementBar_9 = &Scene::SelectArrangementBar;
static const SceneHandler onApplySoundControlAndRefresh = &Scene::ApplySoundControlAndRefresh;
static const SceneHandler onHandleArrangementStopButton_2 = &Scene::HandleArrangementStopButton;
static const SceneHandler onHandleArrangementPauseButton = &Scene::HandleArrangementPauseButton;
static const SceneHandler onHandleArrangementStopButton = &Scene::HandleArrangementStopButton;
static const SceneHandler onBeginPatternCopySelection = &Scene::BeginPatternCopySelection;
static const SceneHandler onSetVisibleFalse_021f32ec = &Scene::SetVisibleFalse_021f32ec;
static const SceneHandler onChooseSoundPanelPosition = &Scene::ChooseSoundPanelPosition;
static const SceneHandler onExitSceneAndClearFlag_021f3438_2 = &Scene::ExitSceneAndClearFlag_021f3438;
static const SceneHandler onActivateArrangementPanel = &Scene::ActivateArrangementPanel;
static const SceneHandler onExitSceneAndClearFlag_021f3438 = &Scene::ExitSceneAndClearFlag_021f3438;
static const SceneHandler onResetButtonAndUpdatePatternToggle = &Scene::ResetButtonAndUpdatePatternToggle;
static const SceneHandler onSelectArrangementBar_8 = &Scene::SelectArrangementBar;
static const SceneHandler onSelectArrangementBar_7 = &Scene::SelectArrangementBar;
#pragma force_active reset

#pragma define_section TABLE_0220ad1c ".wwdata.0220ad1c" abs32 RW
#pragma section TABLE_0220ad1c begin
extern "C" { const LayoutRecord gSongSettingsLayout[] = {
  {0x10, 16, 177, 10, 10, {140, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onShowSoundPanelPrompt)},
  {0x10, 93, 176, 10, 10, {166, 167, 166, 0}, 1507334, 5, 0, static_cast<ControlHandler>(onToggleSongOptionButton)},
  {0x10, 138, 176, 10, 10, {390, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 176, 10, 10, {391, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 176, 10, 10, {389, 0, 0, 0}, -1, -1, 0},
  {0x10, 207, 179, 10, 10, {163, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onBeginSoundControlEdit)},
}; }
#pragma section TABLE_0220ad1c end

#pragma define_section TABLE_0220a8a4 ".wwdata.0220a8a4" abs32 RW
#pragma section TABLE_0220a8a4 begin
extern "C" { const LayoutRecord gUsedSlotLayout[] = {
  {0x10, 106, 143, 24, 8, {134, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onBeginPatternCopySelection)},
  {0x10, 164, 143, 24, 8, {136, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(onSetupPanelPrompt_021ef5b0)},
  {0x10, 223, 143, 24, 8, {130, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onOpenArrangementBarMenu)},
}; }
#pragma section TABLE_0220a8a4 end

#pragma define_section TABLE_0220a69c ".wwdata.0220a69c" abs32 RW
#pragma section TABLE_0220a69c begin
extern "C" { const LayoutRecord gBlankSlotLayout[] = {
  {0x10, 164, 143, 24, 8, {138, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onBeginSoundSelection)},
  {0x10, 223, 143, 24, 8, {128, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onOpenArrangementBarMenu_2)},
}; }
#pragma section TABLE_0220a69c end

#pragma define_section TABLE_0220a964 ".wwdata.0220a964" abs32 RW
#pragma section TABLE_0220a964 begin
extern "C" { const LayoutRecord gArrangementC1FCLayout[] = {
  {0x10, 218, 143, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onStartTransitionAndSetCursor_021ef888)},
  {0x10, 111, 143, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onActivateArrangementPanel)},
  {0x10, 18, 67, 10, 10, {173, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220a964 end

#pragma define_section TABLE_0220a71c ".wwdata.0220a71c" abs32 RW
#pragma section TABLE_0220a71c begin
extern "C" { const LayoutRecord gArrangementC724Layout[] = {
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onInitSoundControlPositionAndHide)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onChooseSoundPanelPosition)},
}; }
#pragma section TABLE_0220a71c end

#pragma define_section TABLE_0220ac1c ".wwdata.0220ac1c" abs32 RW
#pragma section TABLE_0220ac1c begin
extern "C" { const LayoutRecord gArrangementPlaybackLayout[] = {
  {0x10, 48, 177, 10, 10, {155, 0, 0, 0}, 1507342, 27, 0, static_cast<ControlHandler>(onHandleArrangementStopButton)},
  {0x10, 66, 177, 10, 10, {152, 158, 152, 0}, 1507342, 26, 0, static_cast<ControlHandler>(onHandleArrangementPlayButton)},
  {0x10, 93, 208, 10, 10, {148, 150, 0, 0}, 1245289, -1, 0, static_cast<ControlHandler>(onTogglePlayButton)},
  {0x10, 72, 177, 0, 0, {412, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220ac1c end

#pragma define_section TABLE_0220a79c ".wwdata.0220a79c" abs32 RW
#pragma section TABLE_0220a79c begin
extern "C" { const LayoutRecord gUndoButtonLayout[] = {
  {0x10, 22, 144, 16, 16, {401, 0, 0, 0}, 1507339, 27, 0, static_cast<ControlHandler>(onAnimateArrangementUndoButton)},
  {0x10, 52, 144, 16, 16, {408, 0, 0, 0}, -1, 26, 0, static_cast<ControlHandler>(onOpenSoundControlSelectionPrompt_021f1c64)},
}; }
#pragma section TABLE_0220a79c end

#pragma define_section TABLE_0220b5dc ".wwdata.0220b5dc" abs32 RW
#pragma section TABLE_0220b5dc begin
extern "C" { const LayoutRecord gArrangementLayout[] = {
  {0x10, 18, 47, 0, 0, {177, 0, 0, 0}, -1, -1, 0},
  {0x10, 38, 47, 0, 0, {179, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 47, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
  {0x10, 78, 47, 0, 0, {183, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 47, 0, 0, {185, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 47, 0, 0, {187, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 47, 0, 0, {189, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 47, 0, 0, {191, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 47, 0, 0, {193, 0, 0, 0}, -1, -1, 0},
  {0x10, 198, 47, 0, 0, {195, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 47, 0, 0, {197, 0, 0, 0}, -1, -1, 0},
  {0x10, 238, 47, 0, 0, {199, 0, 0, 0}, -1, -1, 0},
  {0x10, 18, 95, 0, 0, {201, 0, 0, 0}, -1, -1, 0},
  {0x10, 38, 95, 0, 0, {203, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 95, 0, 0, {205, 0, 0, 0}, -1, -1, 0},
  {0x10, 78, 95, 0, 0, {207, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 95, 0, 0, {209, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 95, 0, 0, {211, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 95, 0, 0, {213, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 95, 0, 0, {215, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 95, 0, 0, {217, 0, 0, 0}, -1, -1, 0},
  {0x10, 198, 95, 0, 0, {219, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 95, 0, 0, {221, 0, 0, 0}, -1, -1, 0},
  {0x10, 238, 95, 0, 0, {223, 0, 0, 0}, -1, -1, 0},
  {0x10, 10, 58, 32, 32, {161, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onGrabArrangementEndMarker)},
  {0x10, 18, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_9)},
  {0x10, 38, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_3)},
  {0x10, 58, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_11)},
  {0x10, 78, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_5)},
  {0x10, 98, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_7)},
  {0x10, 118, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_10)},
  {0x10, 138, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_6)},
  {0x10, 158, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_12)},
  {0x10, 178, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_13)},
  {0x10, 198, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_2)},
  {0x10, 218, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_14)},
  {0x10, 238, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_8)},
  {0x10, 18, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_4)},
  {0x10, 38, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar)},
  {0x10, 58, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_24)},
  {0x10, 78, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_23)},
  {0x10, 98, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_22)},
  {0x10, 118, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_21)},
  {0x10, 138, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_20)},
  {0x10, 158, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_19)},
  {0x10, 178, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_18)},
  {0x10, 198, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_17)},
  {0x10, 218, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_16)},
  {0x10, 238, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementBar_15)},
  {0x10, 18, 67, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
  {0x10, 10, 67, 0, 0, {175, 0, 0, 0}, -1, -1, 0},
  {0x10, 18, 57, 0, 0, {400, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220b5dc end

#pragma define_section TABLE_0220b29c ".wwdata.0220b29c" abs32 RW
#pragma section TABLE_0220b29c begin
extern "C" { const LayoutRecord gTrackPickerLayout[] = {
  {0x10, 48, 60, 16, 8, {416, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerTrack_5)},
  {0x10, 88, 60, 16, 8, {417, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerTrack_4)},
  {0x10, 128, 60, 16, 8, {418, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerTrack_3)},
  {0x10, 168, 60, 16, 8, {419, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerTrack_2)},
  {0x10, 208, 60, 16, 8, {420, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerTrack)},
  {0x10, 48, 60, 0, 0, {414, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerKind_3)},
  {0x10, 128, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerKind_2)},
  {0x10, 184, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArrangementPickerKind)},
  {0x10, 72, 120, 0, 0, {422, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 120, 0, 0, {423, 0, 0, 0}, -1, -1, 0},
  {0x10, 184, 120, 0, 0, {424, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 120, 0, 0, {415, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220b29c end

#pragma define_section TABLE_0220ae9c ".wwdata.0220ae9c" abs32 RW
#pragma section TABLE_0220ae9c begin
extern "C" { const LayoutRecord gVolumePickerLayout[] = {
  {0x10, 80, 108, 8, 8, {121, 0, 0, 0}, 1245262, 97, 0, static_cast<ControlHandler>(onSelectArrangementVolumeOption_5)},
  {0x10, 104, 108, 8, 8, {122, 0, 0, 0}, 1245263, 97, 0, static_cast<ControlHandler>(onSelectArrangementVolumeOption_4)},
  {0x10, 128, 108, 8, 8, {123, 0, 0, 0}, 1245264, 97, 0, static_cast<ControlHandler>(onSelectArrangementVolumeOption_3)},
  {0x10, 152, 108, 8, 8, {124, 0, 0, 0}, 1245265, 97, 0, static_cast<ControlHandler>(onSelectArrangementVolumeOption_2)},
  {0x10, 176, 108, 8, 8, {125, 0, 0, 0}, 1245266, 97, 0, static_cast<ControlHandler>(onSelectArrangementVolumeOption)},
  {0x10, 80, 108, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 80, 0, 0, {108, 0, 0, 0}, -1, -1, 0},
  {0x10, 145, 78, 0, 0, {112, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220ae9c end

#pragma define_section TABLE_0220b09c ".wwdata.0220b09c" abs32 RW
#pragma section TABLE_0220b09c begin
extern "C" { const LayoutRecord gPanPickerLayout[] = {
  {0x10, 80, 108, 8, 8, {116, 0, 0, 0}, 1245185, 97, 0, static_cast<ControlHandler>(onSelectPanPickerOption_5)},
  {0x10, 104, 108, 8, 8, {117, 0, 0, 0}, 1245186, 97, 0, static_cast<ControlHandler>(onSelectPanPickerOption_4)},
  {0x10, 128, 108, 8, 8, {118, 0, 0, 0}, 1245187, 97, 0, static_cast<ControlHandler>(onSelectPanPickerOption_3)},
  {0x10, 152, 108, 8, 8, {119, 0, 0, 0}, 1245188, 97, 0, static_cast<ControlHandler>(onSelectPanPickerOption_2)},
  {0x10, 176, 108, 8, 8, {120, 0, 0, 0}, 1245189, 97, 0, static_cast<ControlHandler>(onSelectPanPickerOption)},
  {0x10, 80, 108, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 84, 0, 0, {115, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 85, 0, 0, {105, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220b09c end
