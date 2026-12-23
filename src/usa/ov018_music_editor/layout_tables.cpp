/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_022065b4) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void HandleInstrumentGroupTab();
  void PressRandomInstrumentButton();
  void PreviewInstrumentKeyNote();
  void RestartPickerDemo();
  void SelectTrackInstrument();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void ActivateSoundEditorPanel();
  void ActivateSoundPanelControl();
  void AdvanceInstrumentDemoPlayback_021dfc94();
  void AnimateSelectedSoundSlot();
  void AnimateTilemapRevealStep();
  void AnimateTrackSliderTowardValue();
  void AnimateUndoButton();
  void ApplyNoteEditorTool();
  void ChangeSceneAndSetFlag();
  void CommitTrackInstrumentSelection();
  void CommitTrackPanSelection();
  void CommitTrackVolumeSelection();
  void ComposeAndRefreshMusicTrack_021e794c();
  void ConfigureSelectionPrompt_021e6170();
  void DismissSoundPanelControls();
  void DoNothing_021e8f00();
  void DragScoreNoteOrSelection();
  void EraseScoreNoteAtTouch();
  void ForgetTouchedKey();
  void HandleMusicPromptButtonNo();
  void HandleMusicPromptButtonYes();
  void HandleNoteEditorPauseButton();
  void HandleNoteEditorPlayButton();
  void HandleNoteEditorResumeButton();
  void HandleNoteEditorStopButton();
  void HandleNoteEditorUndoButton();
  void HandleScoreGridNoteTouch_021e7b4c();
  void HandleScoreTouchRelease();
  void HandleSoundEditorPasteAction_021e4e90();
  void HandleSoundEditorPasteNotes_021e6724();
  void HandleSoundPanelListTouch();
  void HideControlAndSetEntryAnimation_021e96cc();
  void HideOffscreenParticles();
  void KeepMusicSettings();
  void LoadSoundPanelPalette();
  void MarkSoundEditorSceneDirty();
  void OpenInstrumentPickerPrompt();
  void OpenPanPickerPrompt();
  void OpenPromptWithModeFlag_021e77bc();
  void OpenSongGenerator();
  void OpenVolumePickerPrompt();
  void PlayAnimIfFlagSet();
  void PlayTouchedKeyboardNote();
  void PositionSoundTrackSelection();
  void PressSoundPanelTrackList();
  void PreviewTrackInstrument();
  void PreviewTrackPan();
  void PreviewTrackVolume();
  void RedrawScoreGridAndHideNotes();
  void ResetAnimationAndClearSceneFlag_021e9690();
  void RestoreScoreScreenGraphics();
  void RestoreTrackSettingsFromBackup();
  void ReturnToScoreFromPrompt();
  void ReturnToScoreFromPromptB();
  void ScrollScorePageLeft();
  void ScrollScorePageRight();
  void SelectSecondSoundSetting();
  void SelectSoundPanelEntry_021e50c4();
  void SelectVolumePickerOption();
  void SetAllNoteControlsDirtyFlag();
  void SetMusicSettingAndApply();
  void ShowPrompt_021e4f78();
  void ShowSoundEditorControl_021e77e4();
  void ShowSoundEditorPromptWindow();
  void ShowSoundSubPanel();
  void StartKeyboardTouch();
  void StopPlaybackAndShowControl();
  void StopSongPlayback();
  void ToggleSoundEditorMode();
  void ToggleSoundSubPanel();
  void UpdateSoundPanelControl();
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
static const ControlHandler onPreviewInstrumentKeyNote_5 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_3 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_2 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_4 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onRestartPickerDemo = &Control::RestartPickerDemo;
static const ControlHandler onSelectTrackInstrument = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onSelectTrackInstrument_16 = &Control::SelectTrackInstrument;
static const ControlHandler onSelectTrackInstrument_15 = &Control::SelectTrackInstrument;
static const ControlHandler onSelectTrackInstrument_14 = &Control::SelectTrackInstrument;
static const ControlHandler onSelectTrackInstrument_13 = &Control::SelectTrackInstrument;
static const ControlHandler onSelectTrackInstrument_12 = &Control::SelectTrackInstrument;
static const ControlHandler onSelectTrackInstrument_11 = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote_52 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_51 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_50 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_49 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_48 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_47 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_46 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_45 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_44 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_43 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_42 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_41 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_40 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_39 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_38 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_37 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_36 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_35 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_34 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_33 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_32 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_31 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_30 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_29 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_28 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_27 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_26 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_25 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPressRandomInstrumentButton_2 = &Control::PressRandomInstrumentButton;
static const ControlHandler onRestartPickerDemo_2 = &Control::RestartPickerDemo;
static const SceneHandler onForgetTouchedKey = &Scene::ForgetTouchedKey;
static const SceneHandler onMarkSoundEditorSceneDirty = &Scene::MarkSoundEditorSceneDirty;
static const SceneHandler onPlayTouchedKeyboardNote = &Scene::PlayTouchedKeyboardNote;
static const SceneHandler onShowPrompt_021e4f78 = &Scene::ShowPrompt_021e4f78;
static const SceneHandler onShowSoundEditorPromptWindow = &Scene::ShowSoundEditorPromptWindow;
static const SceneHandler onAnimateSelectedSoundSlot = &Scene::AnimateSelectedSoundSlot;
static const SceneHandler onOpenInstrumentPickerPrompt = &Scene::OpenInstrumentPickerPrompt;
static const SceneHandler onOpenVolumePickerPrompt = &Scene::OpenVolumePickerPrompt;
static const SceneHandler onOpenPanPickerPrompt = &Scene::OpenPanPickerPrompt;
static const SceneHandler onOpenSongGenerator = &Scene::OpenSongGenerator;
static const SceneHandler onConfigureSelectionPrompt_021e6170 = &Scene::ConfigureSelectionPrompt_021e6170;
static const SceneHandler onHandleMusicPromptButtonNo_3 = &Scene::HandleMusicPromptButtonNo;
static const SceneHandler onAnimateUndoButton = &Scene::AnimateUndoButton;
static const SceneHandler onHandleSoundEditorPasteNotes_021e6724 = &Scene::HandleSoundEditorPasteNotes_021e6724;
static const SceneHandler onActivateSoundPanelControl = &Scene::ActivateSoundPanelControl;
static const SceneHandler onActivateSoundEditorPanel = &Scene::ActivateSoundEditorPanel;
static const ControlHandler onPressRandomInstrumentButton = &Control::PressRandomInstrumentButton;
static const SceneHandler onHandleNoteEditorPlayButton_3 = &Scene::HandleNoteEditorPlayButton;
static const SceneHandler onToggleSoundEditorMode = &Scene::ToggleSoundEditorMode;
static const SceneHandler onStopPlaybackAndShowControl_2 = &Scene::StopPlaybackAndShowControl;
static const SceneHandler onHandleNoteEditorPlayButton_2 = &Scene::HandleNoteEditorPlayButton;
static const SceneHandler onAnimateTilemapRevealStep = &Scene::AnimateTilemapRevealStep;
static const SceneHandler onPressSoundPanelTrackList = &Scene::PressSoundPanelTrackList;
static const SceneHandler onPlayAnimIfFlagSet = &Scene::PlayAnimIfFlagSet;
static const SceneHandler onToggleSoundSubPanel_2 = &Scene::ToggleSoundSubPanel;
static const SceneHandler onToggleSoundSubPanel = &Scene::ToggleSoundSubPanel;
static const SceneHandler onReturnToScoreFromPrompt_2 = &Scene::ReturnToScoreFromPrompt;
static const SceneHandler onHandleNoteEditorPlayButton = &Scene::HandleNoteEditorPlayButton;
static const ControlHandler onHandleInstrumentGroupTab_6 = &Control::HandleInstrumentGroupTab;
static const SceneHandler onHandleMusicPromptButtonYes_2 = &Scene::HandleMusicPromptButtonYes;
static const SceneHandler onHandleNoteEditorPauseButton_2 = &Scene::HandleNoteEditorPauseButton;
static const ControlHandler onHandleInstrumentGroupTab_5 = &Control::HandleInstrumentGroupTab;
static const ControlHandler onSelectTrackInstrument_10 = &Control::SelectTrackInstrument;
static const ControlHandler onHandleInstrumentGroupTab_4 = &Control::HandleInstrumentGroupTab;
static const SceneHandler onHandleNoteEditorPauseButton = &Scene::HandleNoteEditorPauseButton;
static const SceneHandler onSelectVolumePickerOption_5 = &Scene::SelectVolumePickerOption;
static const SceneHandler onSelectVolumePickerOption_4 = &Scene::SelectVolumePickerOption;
static const SceneHandler onSelectVolumePickerOption_3 = &Scene::SelectVolumePickerOption;
static const SceneHandler onSelectVolumePickerOption_2 = &Scene::SelectVolumePickerOption;
static const SceneHandler onSelectVolumePickerOption = &Scene::SelectVolumePickerOption;
static const SceneHandler onRedrawScoreGridAndHideNotes = &Scene::RedrawScoreGridAndHideNotes;
static const SceneHandler onSelectSecondSoundSetting_5 = &Scene::SelectSecondSoundSetting;
static const SceneHandler onSelectSecondSoundSetting_4 = &Scene::SelectSecondSoundSetting;
static const SceneHandler onSelectSecondSoundSetting_3 = &Scene::SelectSecondSoundSetting;
static const SceneHandler onSelectSecondSoundSetting_2 = &Scene::SelectSecondSoundSetting;
static const SceneHandler onSelectSecondSoundSetting = &Scene::SelectSecondSoundSetting;
static const SceneHandler onCommitTrackVolumeSelection = &Scene::CommitTrackVolumeSelection;
static const SceneHandler onPreviewTrackPan = &Scene::PreviewTrackPan;
static const ControlHandler onPreviewInstrumentKeyNote_24 = &Control::PreviewInstrumentKeyNote;
static const SceneHandler onCommitTrackPanSelection = &Scene::CommitTrackPanSelection;
static const SceneHandler onAdvanceInstrumentDemoPlayback_021dfc94 = &Scene::AdvanceInstrumentDemoPlayback_021dfc94;
static const SceneHandler onShowSoundEditorControl_021e77e4 = &Scene::ShowSoundEditorControl_021e77e4;
static const SceneHandler onPositionSoundTrackSelection_2 = &Scene::PositionSoundTrackSelection;
static const SceneHandler onPositionSoundTrackSelection = &Scene::PositionSoundTrackSelection;
static const SceneHandler onShowSoundSubPanel_2 = &Scene::ShowSoundSubPanel;
static const ControlHandler onSelectTrackInstrument_9 = &Control::SelectTrackInstrument;
static const SceneHandler onUpdateSoundPanelControl = &Scene::UpdateSoundPanelControl;
static const SceneHandler onHideOffscreenParticles = &Scene::HideOffscreenParticles;
static const SceneHandler onReturnToScoreFromPrompt = &Scene::ReturnToScoreFromPrompt;
static const SceneHandler onApplyNoteEditorTool = &Scene::ApplyNoteEditorTool;
static const SceneHandler onHandleSoundEditorPasteAction_021e4e90 = &Scene::HandleSoundEditorPasteAction_021e4e90;
static const SceneHandler onHandleSoundPanelListTouch_2 = &Scene::HandleSoundPanelListTouch;
static const SceneHandler onHandleSoundPanelListTouch = &Scene::HandleSoundPanelListTouch;
static const SceneHandler onHandleScoreGridNoteTouch_021e7b4c_2 = &Scene::HandleScoreGridNoteTouch_021e7b4c;
static const SceneHandler onHandleScoreGridNoteTouch_021e7b4c = &Scene::HandleScoreGridNoteTouch_021e7b4c;
static const SceneHandler onHandleScoreTouchRelease = &Scene::HandleScoreTouchRelease;
static const SceneHandler onEraseScoreNoteAtTouch = &Scene::EraseScoreNoteAtTouch;
static const SceneHandler onDragScoreNoteOrSelection = &Scene::DragScoreNoteOrSelection;
static const SceneHandler onDoNothing_021e8f00 = &Scene::DoNothing_021e8f00;
static const SceneHandler onStartKeyboardTouch_2 = &Scene::StartKeyboardTouch;
static const SceneHandler onStartKeyboardTouch = &Scene::StartKeyboardTouch;
static const SceneHandler onChangeSceneAndSetFlag = &Scene::ChangeSceneAndSetFlag;
static const SceneHandler onSelectSoundPanelEntry_021e50c4 = &Scene::SelectSoundPanelEntry_021e50c4;
static const SceneHandler onHideControlAndSetEntryAnimation_021e96cc = &Scene::HideControlAndSetEntryAnimation_021e96cc;
static const SceneHandler onSetMusicSettingAndApply = &Scene::SetMusicSettingAndApply;
static const SceneHandler onOpenPromptWithModeFlag_021e77bc = &Scene::OpenPromptWithModeFlag_021e77bc;
static const SceneHandler onHandleNoteEditorStopButton = &Scene::HandleNoteEditorStopButton;
static const SceneHandler onKeepMusicSettings = &Scene::KeepMusicSettings;
static const SceneHandler onComposeAndRefreshMusicTrack_021e794c = &Scene::ComposeAndRefreshMusicTrack_021e794c;
static const SceneHandler onRestoreTrackSettingsFromBackup = &Scene::RestoreTrackSettingsFromBackup;
static const SceneHandler onLoadSoundPanelPalette = &Scene::LoadSoundPanelPalette;
static const SceneHandler onRestoreScoreScreenGraphics = &Scene::RestoreScoreScreenGraphics;
static const SceneHandler onStopPlaybackAndShowControl = &Scene::StopPlaybackAndShowControl;
static const ControlHandler onHandleInstrumentGroupTab_3 = &Control::HandleInstrumentGroupTab;
static const ControlHandler onSelectTrackInstrument_8 = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote_23 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_22 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onSelectTrackInstrument_7 = &Control::SelectTrackInstrument;
static const SceneHandler onPreviewTrackInstrument = &Scene::PreviewTrackInstrument;
static const SceneHandler onCommitTrackInstrumentSelection = &Scene::CommitTrackInstrumentSelection;
static const ControlHandler onHandleInstrumentGroupTab_2 = &Control::HandleInstrumentGroupTab;
static const SceneHandler onSetAllNoteControlsDirtyFlag = &Scene::SetAllNoteControlsDirtyFlag;
static const SceneHandler onPreviewTrackVolume = &Scene::PreviewTrackVolume;
static const ControlHandler onPreviewInstrumentKeyNote_21 = &Control::PreviewInstrumentKeyNote;
static const SceneHandler onHandleNoteEditorResumeButton = &Scene::HandleNoteEditorResumeButton;
static const ControlHandler onPreviewInstrumentKeyNote_20 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onSelectTrackInstrument_6 = &Control::SelectTrackInstrument;
static const SceneHandler onReturnToScoreFromPromptB = &Scene::ReturnToScoreFromPromptB;
static const SceneHandler onShowSoundSubPanel = &Scene::ShowSoundSubPanel;
static const SceneHandler onScrollScorePageRight = &Scene::ScrollScorePageRight;
static const SceneHandler onHandleMusicPromptButtonNo_2 = &Scene::HandleMusicPromptButtonNo;
static const SceneHandler onScrollScorePageLeft = &Scene::ScrollScorePageLeft;
static const SceneHandler onResetAnimationAndClearSceneFlag_021e9690_2 = &Scene::ResetAnimationAndClearSceneFlag_021e9690;
static const SceneHandler onHandleNoteEditorUndoButton_2 = &Scene::HandleNoteEditorUndoButton;
static const SceneHandler onHandleNoteEditorUndoButton = &Scene::HandleNoteEditorUndoButton;
static const SceneHandler onDismissSoundPanelControls = &Scene::DismissSoundPanelControls;
static const ControlHandler onSelectTrackInstrument_5 = &Control::SelectTrackInstrument;
static const SceneHandler onAnimateTrackSliderTowardValue = &Scene::AnimateTrackSliderTowardValue;
static const SceneHandler onHandleMusicPromptButtonNo = &Scene::HandleMusicPromptButtonNo;
static const SceneHandler onStopSongPlayback = &Scene::StopSongPlayback;
static const ControlHandler onPreviewInstrumentKeyNote_19 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_18 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onHandleInstrumentGroupTab = &Control::HandleInstrumentGroupTab;
static const ControlHandler onSelectTrackInstrument_4 = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote_17 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onSelectTrackInstrument_3 = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote_16 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_15 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_14 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_13 = &Control::PreviewInstrumentKeyNote;
static const SceneHandler onHandleMusicPromptButtonYes = &Scene::HandleMusicPromptButtonYes;
static const ControlHandler onSelectTrackInstrument_2 = &Control::SelectTrackInstrument;
static const ControlHandler onPreviewInstrumentKeyNote_12 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_11 = &Control::PreviewInstrumentKeyNote;
static const SceneHandler onResetAnimationAndClearSceneFlag_021e9690 = &Scene::ResetAnimationAndClearSceneFlag_021e9690;
static const ControlHandler onPreviewInstrumentKeyNote_10 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_9 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_8 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_7 = &Control::PreviewInstrumentKeyNote;
static const ControlHandler onPreviewInstrumentKeyNote_6 = &Control::PreviewInstrumentKeyNote;
#pragma force_active reset

#pragma define_section TABLE_02208ad8 ".wwdata.02208ad8" abs32 RW
#pragma section TABLE_02208ad8 begin
extern "C" { const LayoutRecord data_ov018_02208ad8[] = {
  {0x10, 41, 120, 8, 8, {150, 0, 0, 0}, -1, -1, 0},
  {0x10, 176, 36, 8, 8, {71, 0, 0, 0}, 1245259, -1, 0, onHandleInstrumentGroupTab_3},
  {0x10, 160, 36, 8, 8, {70, 0, 0, 0}, 1245258, -1, 0, onHandleInstrumentGroupTab_4},
  {0x10, 144, 36, 8, 8, {69, 0, 0, 0}, 1245257, -1, 0, onHandleInstrumentGroupTab_2},
  {0x10, 128, 36, 8, 8, {68, 0, 0, 0}, 1245256, -1, 0, onHandleInstrumentGroupTab_6},
  {0x10, 112, 36, 8, 8, {67, 0, 0, 0}, 1245255, -1, 0, onHandleInstrumentGroupTab_5},
  {0x10, 96, 36, 8, 8, {66, 0, 0, 0}, 1245254, -1, 0, onHandleInstrumentGroupTab},
  {0x10, 0, 17, 0, 0, {116, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 41, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 52, 0, 0, {72, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 63, 8, 8, {73, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_8},
  {0x10, 120, 63, 8, 8, {74, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_2},
  {0x10, 152, 63, 8, 8, {75, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_10},
  {0x10, 184, 63, 8, 8, {76, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_4},
  {0x10, 88, 81, 8, 8, {77, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_7},
  {0x10, 120, 81, 8, 8, {78, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_5},
  {0x10, 152, 81, 8, 8, {79, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_3},
  {0x10, 184, 81, 8, 8, {80, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_6},
  {0x10, 41, 120, 8, 8, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 72, 8, 8, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 72, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 120, 0, 0, {101, 0, 0, 0}, -1, -1, 0},
  {0x10, 212, 120, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_24, 0, 0, onPreviewInstrumentKeyNote_15},
  {0x10, 104, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_23, 0, 0, onPreviewInstrumentKeyNote_18},
  {0x10, 120, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_21, 0, 0, onPreviewInstrumentKeyNote_9},
  {0x10, 136, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_8, 0, 0, onPreviewInstrumentKeyNote_14},
  {0x10, 152, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_20, 0, 0, onPreviewInstrumentKeyNote_22},
  {0x10, 168, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_16, 0, 0, onPreviewInstrumentKeyNote_17},
  {0x10, 184, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_13, 0, 0, onPreviewInstrumentKeyNote_12},
  {0x10, 96, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_5, 0, 0, onPreviewInstrumentKeyNote_11},
  {0x10, 112, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_6, 0, 0, onPreviewInstrumentKeyNote_2},
  {0x10, 144, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_19, 0, 0, onPreviewInstrumentKeyNote_10},
  {0x10, 160, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote, 0, 0, onPreviewInstrumentKeyNote_7},
  {0x10, 176, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_4, 0, 0, onPreviewInstrumentKeyNote_3},
  {0x10, 0, 0, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 226, 142, 8, 12, {113, 115, 0, 0}, 1245252, 7, 0, onPressRandomInstrumentButton},
  {0x10, 213, 148, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {118, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 120, 8, 8, {-1, 0, 0, 0}, -1, -1, 0, onRestartPickerDemo},
}; }
#pragma section TABLE_02208ad8 end

#pragma define_section TABLE_022094d8 ".wwdata.022094d8" abs32 RW
#pragma section TABLE_022094d8 begin
extern "C" { const LayoutRecord data_ov018_022094d8[] = {
  {0x10, 41, 104, 8, 8, {150, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 47, 8, 8, {73, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument},
  {0x10, 120, 47, 8, 8, {74, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_11},
  {0x10, 152, 47, 8, 8, {75, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_16},
  {0x10, 184, 47, 8, 8, {76, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_15},
  {0x10, 88, 65, 8, 8, {77, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_14},
  {0x10, 120, 65, 8, 8, {78, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_13},
  {0x10, 152, 65, 8, 8, {79, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_12},
  {0x10, 184, 65, 8, 8, {80, 0, 0, 0}, 1245192, -1, 0, onSelectTrackInstrument_9},
  {0x10, 41, 104, 8, 8, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 56, 8, 8, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 56, 0, 0, {105, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 104, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
  {0x10, 212, 104, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 81, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_52, 0, 0, onPreviewInstrumentKeyNote_51},
  {0x10, 99, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_50, 0, 0, onPreviewInstrumentKeyNote_49},
  {0x10, 117, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_48, 0, 0, onPreviewInstrumentKeyNote_47},
  {0x10, 135, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_46, 0, 0, onPreviewInstrumentKeyNote_45},
  {0x10, 153, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_44, 0, 0, onPreviewInstrumentKeyNote_43},
  {0x10, 171, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_42, 0, 0, onPreviewInstrumentKeyNote_41},
  {0x10, 189, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_40, 0, 0, onPreviewInstrumentKeyNote_39},
  {0x10, 81, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_38, 0, 0, onPreviewInstrumentKeyNote_37},
  {0x10, 99, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_36, 0, 0, onPreviewInstrumentKeyNote_35},
  {0x10, 117, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_34, 0, 0, onPreviewInstrumentKeyNote_33},
  {0x10, 135, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_32, 0, 0, onPreviewInstrumentKeyNote_31},
  {0x10, 153, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_30, 0, 0, onPreviewInstrumentKeyNote_29},
  {0x10, 171, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_28, 0, 0, onPreviewInstrumentKeyNote_27},
  {0x10, 189, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, onPreviewInstrumentKeyNote_26, 0, 0, onPreviewInstrumentKeyNote_25},
  {0x10, 82, 120, 8, 8, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 100, 120, 8, 8, {84, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 120, 8, 8, {85, 0, 0, 0}, -1, -1, 0},
  {0x10, 136, 120, 8, 8, {86, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 120, 8, 8, {87, 0, 0, 0}, -1, -1, 0},
  {0x10, 172, 120, 8, 8, {88, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 120, 8, 8, {89, 0, 0, 0}, -1, -1, 0},
  {0x10, 82, 102, 8, 8, {90, 0, 0, 0}, -1, -1, 0},
  {0x10, 100, 102, 8, 8, {91, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 102, 8, 8, {92, 0, 0, 0}, -1, -1, 0},
  {0x10, 136, 102, 8, 8, {93, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 102, 8, 8, {94, 0, 0, 0}, -1, -1, 0},
  {0x10, 172, 102, 8, 8, {95, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 102, 0, 0, {96, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 226, 142, 8, 12, {113, 115, 0, 0}, 1245252, 7, 0, onPressRandomInstrumentButton_2},
  {0x10, 213, 148, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {118, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 104, 8, 8, {-1, 0, 0, 0}, -1, -1, 0, onRestartPickerDemo_2},
}; }
#pragma section TABLE_022094d8 end

#pragma define_section TABLE_02208798 ".wwdata.02208798" abs32 RW
#pragma section TABLE_02208798 begin
extern "C" { const LayoutRecord data_ov018_02208798[] = {
  {0x10, 16, 177, 10, 10, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onShowPrompt_021e4f78)},
  {0x10, 16, 177, 10, 10, {183, 63, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onShowSoundEditorPromptWindow)},
  {0x10, 16, 177, 10, 10, {181, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectSoundPanelEntry_021e50c4)},
  {0x10, 237, 41, 10, 10, {218, 0, 0, 0}, 1245192, 5, 0, static_cast<ControlHandler>(onOpenInstrumentPickerPrompt)},
  {0x10, 237, 64, 10, 10, {198, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onOpenVolumePickerPrompt)},
  {0x10, 237, 87, 10, 10, {208, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onOpenPanPickerPrompt)},
  {0x10, 237, 177, 14, 14, {345, 0, 0, 0}, 1245295, 5, 0, static_cast<ControlHandler>(onOpenSongGenerator)},
  {0x10, 232, 177, 19, 10, {347, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onConfigureSelectionPrompt_021e6170)},
  {0x10, 234, 116, 10, 10, {168, 166, 0, 0}, 1245274, 81, 0, static_cast<ControlHandler>(onHandleMusicPromptButtonNo_3)},
  {0x10, 237, 150, 10, 10, {174, 0, 0, 0}, 1245301, 5, 0, static_cast<ControlHandler>(onAnimateUndoButton)},
  {0x10, 234, 177, 10, 10, {192, 0, 0, 0}, 1245286, 87, 0, static_cast<ControlHandler>(onHandleSoundEditorPasteNotes_021e6724)},
  {0x10, 234, 177, 18, 10, {194, 0, 0, 0}, 1245285, -1, 0, static_cast<ControlHandler>(onActivateSoundPanelControl)},
  {0x10, 196, 177, 18, 10, {196, 0, 0, 0}, 1245283, -1, 0, static_cast<ControlHandler>(onActivateSoundEditorPanel)},
}; }
#pragma section TABLE_02208798 end

#pragma define_section TABLE_02208158 ".wwdata.02208158" abs32 RW
#pragma section TABLE_02208158 begin
extern "C" { const LayoutRecord data_ov018_02208158[] = {
  {0x10, 48, 177, 10, 10, {223, 0, 0, 0}, 1245292, 27, 0, static_cast<ControlHandler>(onHandleNoteEditorStopButton)},
  {0x10, 66, 177, 10, 10, {221, 225, 221, 0}, 1245276, 26, 0, static_cast<ControlHandler>(onHandleNoteEditorPlayButton_3)},
  {0x10, 87, 177, 10, 10, {260, 262, 0, 0}, 1245289, 74, 0, static_cast<ControlHandler>(onToggleSoundEditorMode)},
  {0x10, 69, 177, 0, 0, {313, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208158 end

#pragma define_section TABLE_02207dc4 ".wwdata.02207dc4" abs32 RW
#pragma section TABLE_02207dc4 begin
extern "C" { const LayoutRecord data_ov018_02207dc4[] = {
  {0x10, 66, 177, 10, 10, {227, 230, 229, 0}, 1245279, 26, 0, static_cast<ControlHandler>(onHandleNoteEditorPlayButton_2)},
}; }
#pragma section TABLE_02207dc4 end

#pragma define_section TABLE_02208258 ".wwdata.02208258" abs32 RW
#pragma section TABLE_02208258 begin
extern "C" { const LayoutRecord data_ov018_02208258[] = {
  {0x10, 237, -12, 12, 32, {267, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPressSoundPanelTrackList), static_cast<ControlHandler>(onPlayAnimIfFlagSet)},
  {0x10, 237, 27, 14, 4, {270, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleSoundSubPanel_2)},
  {0x10, 237, -12, 0, 0, {272, 0, 0, 0}, -1, -1, 0},
  {0x10, 237, 16, 10, 10, {264, 0, 0, 0}, -1, 83, 0, static_cast<ControlHandler>(onToggleSoundSubPanel)},
  {0x10, 237, 16, 0, 0, {276, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208258 end

#pragma define_section TABLE_02208398 ".wwdata.02208398" abs32 RW
#pragma section TABLE_02208398 begin
extern "C" { const LayoutRecord data_ov018_02208398[] = {
  {0x10, 128, 81, 0, 0, {130, 0, 0, 0}, -1, -1, 0},
  {0x10, 145, 78, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 108, 8, 8, {145, 0, 0, 0}, 1245262, 97, 0, static_cast<ControlHandler>(onSelectVolumePickerOption_5)},
  {0x10, 104, 108, 8, 8, {146, 0, 0, 0}, 1245263, 97, 0, static_cast<ControlHandler>(onSelectVolumePickerOption_4)},
  {0x10, 128, 108, 8, 8, {147, 0, 0, 0}, 1245264, 97, 0, static_cast<ControlHandler>(onSelectVolumePickerOption_3)},
  {0x10, 152, 108, 8, 8, {148, 0, 0, 0}, 1245265, 97, 0, static_cast<ControlHandler>(onSelectVolumePickerOption_2)},
  {0x10, 176, 108, 8, 8, {149, 0, 0, 0}, 1245266, 97, 0, static_cast<ControlHandler>(onSelectVolumePickerOption)},
  {0x10, 152, 108, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208398 end

#pragma define_section TABLE_02208598 ".wwdata.02208598" abs32 RW
#pragma section TABLE_02208598 begin
extern "C" { const LayoutRecord data_ov018_02208598[] = {
  {0x10, 128, 84, 0, 0, {139, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 85, 0, 0, {129, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 108, 8, 8, {140, 0, 0, 0}, 1245185, 97, 0, static_cast<ControlHandler>(onSelectSecondSoundSetting_5)},
  {0x10, 104, 108, 8, 8, {141, 0, 0, 0}, 1245186, 97, 0, static_cast<ControlHandler>(onSelectSecondSoundSetting_4)},
  {0x10, 128, 108, 8, 8, {142, 0, 0, 0}, 1245187, 97, 0, static_cast<ControlHandler>(onSelectSecondSoundSetting_3)},
  {0x10, 152, 108, 8, 8, {143, 0, 0, 0}, 1245188, 97, 0, static_cast<ControlHandler>(onSelectSecondSoundSetting_2)},
  {0x10, 176, 108, 8, 8, {144, 0, 0, 0}, 1245189, 97, 0, static_cast<ControlHandler>(onSelectSecondSoundSetting)},
  {0x10, 152, 108, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208598 end
