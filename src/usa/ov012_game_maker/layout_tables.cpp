/* The layout tables of overlay 12 whose handlers its static initializer
 * (__sinit_ov012_021ec558) fills in: each record places one sprite and names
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
  void AskDiscardMakerChanges();
  void AskImportMakerObject();
  void AskQuitMaker();
  void BeginObjectCopy();
  void CallOpenMakerImportAnimationChooser();
  void CallShowCreationModePanelA();
  void CallShowCreationModePanelB();
  void CancelMakerGameLength();
  void CancelMakerImportAnimations();
  void CancelMakerTextEdit();
  void CancelObjectCopy();
  void CloseMicrogameMaker();
  void CommitEditorTextField();
  void ConfirmMakerGameLength();
  void ConfirmMakerImportAnimations();
  void ConfirmMakerImportObject();
  void ConfirmObjectCopyTarget();
  void ConfirmQuitMaker();
  void CopyMakerObjectWithRules();
  void CopyMakerObjectWithoutRules();
  void CountMakerImportCost();
  void CycleObjectAnimationPreview();
  void DeclineImportMakerBackground();
  void DrawEditedCommandText();
  void DrawMakerImportCostWindow();
  void DrawMakerObjectRefundWindow();
  void DrawMakerObjectSpendWindow();
  void EndLengthPreviewPass();
  void FinishMakerSave();
  void FinishMakerSaveAndQuit();
  void HoldLengthPickerFrame();
  void ImportMakerBackground();
  void ImportMakerObject();
  void LeaveMakerObjectImport();
  void OpenEditorTextField();
  void OpenGameLengthPicker();
  void OpenMakerImportSource();
  void OpenMakerPartEditor();
  void OpenShipScreenForGame();
  void PauseSongPreview();
  void PressMakerCopyCancelButton();
  void PressMakerDeleteButton();
  void PressMakerEditButton();
  void PressMakerImportButton();
  void PressMakerObjectNameButton();
  void PressMakerQuitButton();
  void PressMakerSaveButton();
  void PressMakerShipButton();
  void PressMakerTestPlayButton();
  void PressObjectCopyButton();
  void QuitMaker();
  void RedrawObjectCostStep();
  void RedrawObjectNameStep();
  void ReopenMakerImportSource();
  void ResetMakerTabContent();
  void RestartControlSpriteAnimation();
  void RestoreMakerPanels();
  void ReturnToMakerImportObjectPicker();
  void ReturnToMakerImportPicker();
  void SaveAndQuitMaker();
  void SaveMakerGame();
  void SelectArtItem();
  void SelectMakerAssemblyItem();
  void SelectMakerGameLength();
  void SelectMakerImportObject();
  void SelectMakerInfoItem();
  void SelectMakerTab();
  void ShowControlsAndClearCallback();
  void ShowMakerImportedPart();
  void ShowMakerItemIconIfSet();
  void StartLengthPreview();
  void StartMakerShipping();
  void StartMakerTestPlay();
  void StartSongPreview();
  void StepLengthPickerBlink();
  void StepMakerObjectCopy();
  void StepMakerObjectDelete();
  void StopSongPreview();
  void StoreMakerGameLength();
  void ToggleMakerImportAnimation();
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
static const SceneHandler onToggleMakerImportAnimation_3 = &Scene::ToggleMakerImportAnimation;
static const SceneHandler onConfirmObjectCopyTarget = &Scene::ConfirmObjectCopyTarget;
static const SceneHandler onSelectMakerImportObject_2 = &Scene::SelectMakerImportObject;
static const SceneHandler onConfirmMakerImportAnimations = &Scene::ConfirmMakerImportAnimations;
static const SceneHandler onSaveAndQuitMaker = &Scene::SaveAndQuitMaker;
static const SceneHandler onLeaveMakerObjectImport = &Scene::LeaveMakerObjectImport;
static const SceneHandler onSelectMakerImportObject = &Scene::SelectMakerImportObject;
static const SceneHandler onToggleMakerImportAnimation_2 = &Scene::ToggleMakerImportAnimation;
static const SceneHandler onSelectMakerImportObject_3 = &Scene::SelectMakerImportObject;
static const SceneHandler onRestartControlSpriteAnimation = &Scene::RestartControlSpriteAnimation;
static const SceneHandler onToggleMakerImportAnimation = &Scene::ToggleMakerImportAnimation;
static const SceneHandler onCancelMakerImportAnimations = &Scene::CancelMakerImportAnimations;
static const SceneHandler onCopyMakerObjectWithoutRules = &Scene::CopyMakerObjectWithoutRules;
static const SceneHandler onToggleMakerImportAnimation_4 = &Scene::ToggleMakerImportAnimation;
static const SceneHandler onStepMakerObjectCopy_3 = &Scene::StepMakerObjectCopy;
static const SceneHandler onSelectArtItem_16 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_15 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_14 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_13 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_12 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_11 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_10 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_9 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_8 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_7 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_6 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_5 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_4 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_3 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem_2 = &Scene::SelectArtItem;
static const SceneHandler onSelectArtItem = &Scene::SelectArtItem;
static const SceneHandler onSelectMakerImportObject_15 = &Scene::SelectMakerImportObject;
static const SceneHandler onSaveMakerGame = &Scene::SaveMakerGame;
static const SceneHandler onStoreMakerGameLength = &Scene::StoreMakerGameLength;
static const SceneHandler onCallShowCreationModePanelB_2 = &Scene::CallShowCreationModePanelB;
static const SceneHandler onStopSongPreview = &Scene::StopSongPreview;
static const SceneHandler onStartSongPreview_3 = &Scene::StartSongPreview;
static const SceneHandler onPressMakerEditButton_3 = &Scene::PressMakerEditButton;
static const SceneHandler onOpenMakerPartEditor = &Scene::OpenMakerPartEditor;
static const SceneHandler onDrawMakerObjectSpendWindow_3 = &Scene::DrawMakerObjectSpendWindow;
static const SceneHandler onCallOpenMakerImportAnimationChooser = &Scene::CallOpenMakerImportAnimationChooser;
static const SceneHandler onSelectMakerAssemblyItem_2 = &Scene::SelectMakerAssemblyItem;
static const SceneHandler onStartMakerShipping = &Scene::StartMakerShipping;
static const SceneHandler onStepLengthPickerBlink_2 = &Scene::StepLengthPickerBlink;
static const SceneHandler onSelectMakerInfoItem_2 = &Scene::SelectMakerInfoItem;
static const SceneHandler onSelectMakerInfoItem = &Scene::SelectMakerInfoItem;
static const SceneHandler onReopenMakerImportSource_2 = &Scene::ReopenMakerImportSource;
static const SceneHandler onSelectMakerGameLength_3 = &Scene::SelectMakerGameLength;
static const SceneHandler onSelectMakerGameLength_2 = &Scene::SelectMakerGameLength;
static const SceneHandler onSelectMakerGameLength = &Scene::SelectMakerGameLength;
static const SceneHandler onConfirmMakerGameLength = &Scene::ConfirmMakerGameLength;
static const SceneHandler onCancelMakerGameLength = &Scene::CancelMakerGameLength;
static const SceneHandler onCallShowCreationModePanelB = &Scene::CallShowCreationModePanelB;
static const SceneHandler onImportMakerObject = &Scene::ImportMakerObject;
static const SceneHandler onPressMakerSaveButton = &Scene::PressMakerSaveButton;
static const SceneHandler onReturnToMakerImportPicker = &Scene::ReturnToMakerImportPicker;
static const SceneHandler onCycleObjectAnimationPreview = &Scene::CycleObjectAnimationPreview;
static const SceneHandler onSelectMakerTab = &Scene::SelectMakerTab;
static const SceneHandler onShowMakerItemIconIfSet_2 = &Scene::ShowMakerItemIconIfSet;
static const SceneHandler onRedrawObjectNameStep_2 = &Scene::RedrawObjectNameStep;
static const SceneHandler onRedrawObjectCostStep_2 = &Scene::RedrawObjectCostStep;
static const SceneHandler onQuitMaker_2 = &Scene::QuitMaker;
static const SceneHandler onShowMakerImportedPart_2 = &Scene::ShowMakerImportedPart;
static const SceneHandler onRedrawObjectNameStep = &Scene::RedrawObjectNameStep;
static const SceneHandler onStartMakerTestPlay = &Scene::StartMakerTestPlay;
static const SceneHandler onSelectMakerImportObject_14 = &Scene::SelectMakerImportObject;
static const SceneHandler onSelectMakerImportObject_13 = &Scene::SelectMakerImportObject;
static const SceneHandler onImportMakerBackground = &Scene::ImportMakerBackground;
static const SceneHandler onOpenGameLengthPicker = &Scene::OpenGameLengthPicker;
static const SceneHandler onDeclineImportMakerBackground = &Scene::DeclineImportMakerBackground;
static const SceneHandler onPressMakerImportButton = &Scene::PressMakerImportButton;
static const SceneHandler onPressMakerQuitButton = &Scene::PressMakerQuitButton;
static const SceneHandler onShowMakerImportedPart = &Scene::ShowMakerImportedPart;
static const SceneHandler onStepMakerObjectDelete = &Scene::StepMakerObjectDelete;
static const SceneHandler onResetMakerTabContent_4 = &Scene::ResetMakerTabContent;
static const SceneHandler onStepMakerObjectCopy_2 = &Scene::StepMakerObjectCopy;
static const SceneHandler onDrawMakerObjectSpendWindow_2 = &Scene::DrawMakerObjectSpendWindow;
static const SceneHandler onOpenMakerImportSource = &Scene::OpenMakerImportSource;
static const SceneHandler onDrawMakerObjectSpendWindow = &Scene::DrawMakerObjectSpendWindow;
static const SceneHandler onBeginObjectCopy = &Scene::BeginObjectCopy;
static const SceneHandler onOpenEditorTextField_3 = &Scene::OpenEditorTextField;
static const SceneHandler onStartSongPreview_2 = &Scene::StartSongPreview;
static const SceneHandler onSelectMakerImportObject_12 = &Scene::SelectMakerImportObject;
static const SceneHandler onStartSongPreview = &Scene::StartSongPreview;
static const SceneHandler onEndLengthPreviewPass = &Scene::EndLengthPreviewPass;
static const SceneHandler onFinishMakerSaveAndQuit = &Scene::FinishMakerSaveAndQuit;
static const SceneHandler onHoldLengthPickerFrame = &Scene::HoldLengthPickerFrame;
static const SceneHandler onStartLengthPreview = &Scene::StartLengthPreview;
static const SceneHandler onCopyMakerObjectWithRules = &Scene::CopyMakerObjectWithRules;
static const SceneHandler onAskQuitMaker = &Scene::AskQuitMaker;
static const SceneHandler onShowControlsAndClearCallback = &Scene::ShowControlsAndClearCallback;
static const SceneHandler onCancelObjectCopy = &Scene::CancelObjectCopy;
static const SceneHandler onCommitEditorTextField = &Scene::CommitEditorTextField;
static const SceneHandler onCancelMakerTextEdit = &Scene::CancelMakerTextEdit;
static const SceneHandler onDrawEditedCommandText = &Scene::DrawEditedCommandText;
static const SceneHandler onCallShowCreationModePanelA = &Scene::CallShowCreationModePanelA;
static const SceneHandler onOpenEditorTextField_2 = &Scene::OpenEditorTextField;
static const SceneHandler onOpenShipScreenForGame = &Scene::OpenShipScreenForGame;
static const SceneHandler onStepLengthPickerBlink = &Scene::StepLengthPickerBlink;
static const SceneHandler onRestoreMakerPanels = &Scene::RestoreMakerPanels;
static const SceneHandler onFinishMakerSave = &Scene::FinishMakerSave;
static const SceneHandler onPressMakerObjectNameButton = &Scene::PressMakerObjectNameButton;
static const SceneHandler onPressMakerShipButton = &Scene::PressMakerShipButton;
static const SceneHandler onSelectMakerAssemblyItem = &Scene::SelectMakerAssemblyItem;
static const SceneHandler onDrawMakerImportCostWindow_3 = &Scene::DrawMakerImportCostWindow;
static const SceneHandler onPressMakerEditButton_2 = &Scene::PressMakerEditButton;
static const SceneHandler onAskImportMakerObject_2 = &Scene::AskImportMakerObject;
static const SceneHandler onDrawMakerImportCostWindow_2 = &Scene::DrawMakerImportCostWindow;
static const SceneHandler onReturnToMakerImportObjectPicker = &Scene::ReturnToMakerImportObjectPicker;
static const SceneHandler onResetMakerTabContent_3 = &Scene::ResetMakerTabContent;
static const SceneHandler onShowMakerItemIconIfSet = &Scene::ShowMakerItemIconIfSet;
static const SceneHandler onDrawMakerImportCostWindow = &Scene::DrawMakerImportCostWindow;
static const SceneHandler onCountMakerImportCost = &Scene::CountMakerImportCost;
static const SceneHandler onPressMakerTestPlayButton = &Scene::PressMakerTestPlayButton;
static const SceneHandler onResetMakerTabContent_2 = &Scene::ResetMakerTabContent;
static const SceneHandler onSelectMakerImportObject_11 = &Scene::SelectMakerImportObject;
static const SceneHandler onOpenEditorTextField = &Scene::OpenEditorTextField;
static const SceneHandler onResetMakerTabContent = &Scene::ResetMakerTabContent;
static const SceneHandler onPressMakerEditButton = &Scene::PressMakerEditButton;
static const SceneHandler onReopenMakerImportSource = &Scene::ReopenMakerImportSource;
static const SceneHandler onPressObjectCopyButton = &Scene::PressObjectCopyButton;
static const SceneHandler onStepMakerObjectCopy = &Scene::StepMakerObjectCopy;
static const SceneHandler onConfirmQuitMaker = &Scene::ConfirmQuitMaker;
static const SceneHandler onPauseSongPreview = &Scene::PauseSongPreview;
static const SceneHandler onAskDiscardMakerChanges = &Scene::AskDiscardMakerChanges;
static const SceneHandler onPressMakerDeleteButton_2 = &Scene::PressMakerDeleteButton;
static const SceneHandler onQuitMaker = &Scene::QuitMaker;
static const SceneHandler onRedrawObjectCostStep = &Scene::RedrawObjectCostStep;
static const SceneHandler onCloseMicrogameMaker_2 = &Scene::CloseMicrogameMaker;
static const SceneHandler onCloseMicrogameMaker = &Scene::CloseMicrogameMaker;
static const SceneHandler onDrawMakerObjectRefundWindow = &Scene::DrawMakerObjectRefundWindow;
static const SceneHandler onSelectMakerImportObject_10 = &Scene::SelectMakerImportObject;
static const SceneHandler onSelectMakerImportObject_9 = &Scene::SelectMakerImportObject;
static const SceneHandler onAskImportMakerObject = &Scene::AskImportMakerObject;
static const SceneHandler onSelectMakerImportObject_8 = &Scene::SelectMakerImportObject;
static const SceneHandler onPressMakerCopyCancelButton = &Scene::PressMakerCopyCancelButton;
static const SceneHandler onPressMakerDeleteButton = &Scene::PressMakerDeleteButton;
static const SceneHandler onSelectMakerImportObject_7 = &Scene::SelectMakerImportObject;
static const SceneHandler onSelectMakerImportObject_6 = &Scene::SelectMakerImportObject;
static const SceneHandler onConfirmMakerImportObject = &Scene::ConfirmMakerImportObject;
static const SceneHandler onSelectMakerImportObject_5 = &Scene::SelectMakerImportObject;
static const SceneHandler onSelectMakerImportObject_4 = &Scene::SelectMakerImportObject;
#pragma force_active reset

#pragma define_section TABLE_021ed7d0 ".wwdata.021ed7d0" abs32 RW
#pragma section TABLE_021ed7d0 begin
extern "C" { const LayoutRecord data_ov012_021ed7d0[] = {
  {0x10, 32, 180, 32, 13, {42, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerQuitButton)},
  {0x10, 96, 180, 32, 13, {45, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSaveButton)},
  {0x10, 160, 180, 32, 13, {48, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerTestPlayButton)},
  {0x10, 224, 180, 32, 13, {51, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerShipButton)},
}; }
#pragma section TABLE_021ed7d0 end

#pragma define_section TABLE_021ed250 ".wwdata.021ed250" abs32 RW
#pragma section TABLE_021ed250 begin
extern "C" { const LayoutRecord data_ov012_021ed250[] = {
  {0x10, 218, 150, 24, 8, {54, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerEditButton_2)},
  {0x10, 95, 150, 24, 8, {57, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerImportButton)},
}; }
#pragma section TABLE_021ed250 end

#pragma define_section TABLE_021ed2d0 ".wwdata.021ed2d0" abs32 RW
#pragma section TABLE_021ed2d0 begin
extern "C" { const LayoutRecord data_ov012_021ed2d0[] = {
  {0x10, 218, 150, 24, 8, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerEditButton_3)},
  {0x10, 95, 150, 24, 8, {69, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(onPressMakerDeleteButton)},
}; }
#pragma section TABLE_021ed2d0 end

#pragma define_section TABLE_021ed8d0 ".wwdata.021ed8d0" abs32 RW
#pragma section TABLE_021ed8d0 begin
extern "C" { const LayoutRecord data_ov012_021ed8d0[] = {
  {0x10, 218, 150, 24, 8, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerEditButton)},
  {0x10, 41, 150, 24, 8, {60, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressObjectCopyButton)},
  {0x10, 95, 150, 24, 8, {69, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(onPressMakerDeleteButton_2)},
  {0x10, 151, 150, 24, 8, {67, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerObjectNameButton)},
}; }
#pragma section TABLE_021ed8d0 end

#pragma define_section TABLE_021ed350 ".wwdata.021ed350" abs32 RW
#pragma section TABLE_021ed350 begin
extern "C" { const LayoutRecord data_ov012_021ed350[] = {
  {0x10, 221, 150, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onConfirmObjectCopyTarget)},
  {0x10, 35, 150, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressMakerCopyCancelButton)},
}; }
#pragma section TABLE_021ed350 end

#pragma define_section TABLE_021edcd0 ".wwdata.021edcd0" abs32 RW
#pragma section TABLE_021edcd0 begin
extern "C" { const LayoutRecord data_ov012_021edcd0[] = {
  {0x10, 80, 80, 9, 9, {89, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_8)},
  {0x10, 104, 80, 9, 9, {90, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_6)},
  {0x10, 128, 80, 9, 9, {91, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_3)},
  {0x10, 152, 80, 9, 9, {92, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_15)},
  {0x10, 176, 80, 9, 9, {93, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_7)},
  {0x10, 80, 104, 9, 9, {94, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_5)},
  {0x10, 104, 104, 9, 9, {95, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_14)},
  {0x10, 128, 104, 9, 9, {96, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_9)},
  {0x10, 152, 104, 9, 9, {97, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject)},
  {0x10, 176, 104, 9, 9, {98, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_13)},
  {0x10, 80, 128, 9, 9, {99, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_4)},
  {0x10, 104, 128, 9, 9, {100, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_12)},
  {0x10, 128, 128, 9, 9, {101, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_2)},
  {0x10, 152, 128, 9, 9, {102, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_10)},
  {0x10, 176, 128, 9, 9, {103, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerImportObject_11)},
  {0x10, 80, 80, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 94, 52, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onConfirmMakerImportObject)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onLeaveMakerObjectImport)},
}; }
#pragma section TABLE_021edcd0 end

#pragma define_section TABLE_021ee190 ".wwdata.021ee190" abs32 RW
#pragma section TABLE_021ee190 begin
extern "C" { const LayoutRecord data_ov012_021ee190[] = {
  {0x10, 79, 65, 32, 40, {372, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleMakerImportAnimation)},
  {0x10, 160, 65, 32, 40, {372, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleMakerImportAnimation_2)},
  {0x10, 79, 148, 32, 40, {372, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleMakerImportAnimation_3)},
  {0x10, 160, 148, 32, 40, {372, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleMakerImportAnimation_4)},
  {0x10, 79, 65, 0, 0, {378, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 65, 0, 0, {379, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 148, 0, 0, {380, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 148, 0, 0, {381, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 37, 0, 0, {121, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 37, 0, 0, {122, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 120, 0, 0, {123, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 120, 0, 0, {124, 0, 0, 0}, -1, -1, 0},
  {0x10, 23, 73, 0, 0, {374, 0, 0, 0}, -1, -1, 0},
  {0x10, 222, 73, 0, 0, {376, 0, 0, 0}, -1, -1, 0},
  {0x10, 23, 150, 0, 0, {374, 0, 0, 0}, -1, -1, 0},
  {0x10, 222, 150, 0, 0, {376, 0, 0, 0}, -1, -1, 0},
  {0x10, 57, 91, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 91, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 57, 174, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 174, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 85, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 166, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 85, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 166, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onConfirmMakerImportAnimations)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onCancelMakerImportAnimations)},
}; }
#pragma section TABLE_021ee190 end

#pragma define_section TABLE_021ee910 ".wwdata.021ee910" abs32 RW
#pragma section TABLE_021ee910 begin
extern "C" { const LayoutRecord data_ov012_021ee910[] = {
  {0x10, 48, 96, 24, 16, {88, 104, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_16)},
  {0x10, 116, 72, 9, 9, {89, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_15)},
  {0x10, 140, 72, 9, 9, {90, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_14)},
  {0x10, 164, 72, 9, 9, {91, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_13)},
  {0x10, 188, 72, 9, 9, {92, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_12)},
  {0x10, 212, 72, 9, 9, {93, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_11)},
  {0x10, 116, 96, 9, 9, {94, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_10)},
  {0x10, 140, 96, 9, 9, {95, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_9)},
  {0x10, 164, 96, 9, 9, {96, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_8)},
  {0x10, 188, 96, 9, 9, {97, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_7)},
  {0x10, 212, 96, 9, 9, {98, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_6)},
  {0x10, 116, 120, 9, 9, {99, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_5)},
  {0x10, 140, 120, 9, 9, {100, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_4)},
  {0x10, 164, 120, 9, 9, {101, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_3)},
  {0x10, 188, 120, 9, 9, {102, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem_2)},
  {0x10, 212, 120, 9, 9, {103, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectArtItem)},
  {0x10, 0, 0, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {80, 81, 0, 0}, -1, -1, 0},
  {0x10, 122, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 44, 0, 0, {180, 0, 0, 0}, -1, -1, 0},
  {0x10, 120, 44, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ee910 end

#pragma define_section TABLE_021edb50 ".wwdata.021edb50" abs32 RW
#pragma section TABLE_021edb50 begin
extern "C" { const LayoutRecord data_ov012_021edb50[] = {
  {0x10, 124, 92, 48, 32, {234, 0, 0, 0}, -1, -1, 0},
  {0x10, 124, 92, 0, 0, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 76, 92, 0, 0, {371, 0, 0, 0}, -1, -1, 0},
  {0x10, 204, 92, 0, 0, {236, 0, 0, 0}, -1, -1, 0},
  {0x10, 195, 92, 6, 6, {111, 0, 0, 0}, -1, 27, 0, static_cast<ControlHandler>(onStopSongPreview)},
  {0x10, 212, 92, 6, 6, {109, 113, 0, 0}, -1, 26, 0, static_cast<ControlHandler>(onStartSongPreview_3)},
}; }
#pragma section TABLE_021edb50 end

#pragma define_section TABLE_021ed458 ".wwdata.021ed458" abs32 RW
#pragma section TABLE_021ed458 begin
extern "C" { const LayoutRecord data_ov012_021ed458[] = {
  {0x10, 48, 96, 24, 16, {88, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerAssemblyItem_2)},
  {0x10, 172, 96, 64, 8, {125, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerAssemblyItem)},
  {0x10, 48, 96, 0, 0, {80, 84, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ed458 end

#pragma define_section TABLE_021ed518 ".wwdata.021ed518" abs32 RW
#pragma section TABLE_021ed518 begin
extern "C" { const LayoutRecord data_ov012_021ed518[] = {
  {0x10, 92, 96, 66, 8, {126, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerInfoItem_2)},
  {0x10, 200, 96, 26, 8, {192, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMakerInfoItem)},
  {0x10, 88, 96, 0, 0, {85, 86, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ed518 end

#pragma define_section TABLE_021ed9d0 ".wwdata.021ed9d0" abs32 RW
#pragma section TABLE_021ed9d0 begin
extern "C" { const LayoutRecord data_ov012_021ed9d0[] = {
  {0x10, 72, 119, 32, 32, {195, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerGameLength_3)},
  {0x10, 184, 119, 32, 32, {196, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerGameLength_2)},
  {0x10, 208, 119, 32, 32, {197, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerGameLength)},
  {0x10, 72, 119, 32, 32, {87, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 8, 0, static_cast<ControlHandler>(onConfirmMakerGameLength)},
  {0x10, 22, 181, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onCancelMakerGameLength)},
}; }
#pragma section TABLE_021ed9d0 end
