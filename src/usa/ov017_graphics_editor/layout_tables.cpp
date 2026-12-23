/* The layout tables of overlay 17 whose handlers its static initializer
 * (__sinit_ov017_022016cc) fills in: each record places one sprite and names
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
  void ActivateGraphicsSelectionButton();
  void ActivateGraphicsTool_021e9d64();
  void ActivateGraphicsTool_021e9e80();
  void ActivateGraphicsTool_021e9f88();
  void AnimateGraphicsFrameCreation();
  void AnimateGraphicsFrameDeletion();
  void ApplyCanvasBrushEllipseStep();
  void ApplyCanvasBrushOutlineStep();
  void ApplyCanvasFilledEllipseStep();
  void ApplyCanvasFloodFillStep();
  void ApplyCanvasInsetEllipseStep();
  void ApplyCanvasSelectionButton();
  void ApplyCanvasToolStep_BrushLine();
  void ApplyCanvasToolStep_BurstParticle();
  void ApplyCanvasToolStep_FreeBuffer();
  void ApplyCanvasToolStep_LineFill();
  void ApplyCanvasToolStep_PatternLine();
  void ApplyCanvasToolStep_ResizeBuffer();
  void ApplyGraphicsEditorToolMode();
  void CallRefreshGraphicsEditorState();
  void CallResetButtonAndStopSoundA();
  void CallResetButtonAndStopSoundB();
  void CancelAddCelPrompt();
  void CancelAnimationSpeed();
  void CancelDeleteCelPrompt();
  void CancelFontColorPrompt();
  void CancelFontStylePrompt();
  void CancelGraphicsSubTool();
  void ClearCanvasSweepRow();
  void ClearFieldAndResetCastSprite_021ea254();
  void ClearFieldAndResetCastSprite_021ea334();
  void ClearFieldAndResetCastSprite_021ea418();
  void ClearFieldAndResetCastSprite_021ea4f8();
  void ClearGraphicsCanvas();
  void CloseFramePicker();
  void CommitGraphicsEditorLayer();
  void ConfigureSelectionPrompt_021eae30();
  void ConfirmOrientation();
  void CycleGraphicsSubModeButton();
  void DrawGraphicsEditorHintText();
  void DrawPickerAnimationName();
  void EnableGraphicsEditorLayerFlags();
  void EnterGraphicsZoomedEditMode();
  void ExitGraphicsZoomedEditMode();
  void FinishAddCelPrompt();
  void FinishAnimationSpeedPrompt();
  void FinishCelImport();
  void FinishDeleteCelPrompt();
  void FinishFontColorPrompt();
  void FinishFontStylePrompt();
  void HandleGraphicsToolOptionButton();
  void HideControlAndSetEntryAnimation_021eecfc();
  void InitEditorControlAnimAndPosition();
  void MoveCanvasSweepWidgets();
  void NextToolListPage();
  void OnGraphicsCanvasTouchDown();
  void OnGraphicsCanvasTouchDrag();
  void OnGraphicsCanvasTouchUp();
  void OnGraphicsMode9OptionSelected();
  void OnGraphicsShapeOptionSelected();
  void OnTextOptionSelected();
  void OpenAnimationSpeedPrompt();
  void OpenCelImportPicker();
  void OpenEditorObjectGridPanel_021ebf90();
  void OpenEditorSubPanelForMode();
  void OpenFontSetPrompt();
  void OpenGraphicsEditorModeSubPanel();
  void OpenGraphicsPrompt_021eac60();
  void OpenTextColorPrompt();
  void PasteSelectedGraphicsFrame();
  void PressAddFrameButton();
  void PressFlipHorizontalButton();
  void PressOrientationFlip();
  void PressOrientationRotate();
  void PressZoomInButton();
  void PressZoomOutButton();
  void PreviousToolListPage();
  void ProcessFieldB318();
  void RefreshGraphicsEditorState();
  void ReleaseScrollArrow();
  void RenderGraphicsSelectionFrames();
  void ResetAnimationAndClearSceneFlag_021eec68();
  void ResetButtonAndStopSound();
  void ResetObjectAndRefreshPanel131c();
  void RestoreGraphicsSelectionButton();
  void ReturnToFramePickerAnimations();
  void SaveSelectionAndExitScene();
  void ScaleInFontHintIcon();
  void SelectAnimationSpeed();
  void SelectFramePickerFrame();
  void SelectFramePickerObject();
  void SelectGraphicsColor();
  void SelectGraphicsFontSet();
  void SelectGraphicsPageItem();
  void SelectGraphicsStampCategory();
  void SelectGraphicsTextColor();
  void SelectNextAnimationFrameButton();
  void SelectPrevAnimationFrameButton();
  void SetEnabledFalse();
  void SetEnabledTrue();
  void SetWidgetAnimationForEditorMode();
  void ShowFramePickerFrames();
  void ShowFramePickerPrompt();
  void ShowGraphicsEditorConfirmPrompt();
  void ShowGraphicsEditorMainControls();
  void ShowGraphicsModePrompt();
  void ShowPrompt_021e7c58();
  void StartCanvasScrollXNegative();
  void StartCanvasScrollXPositive();
  void StartCanvasScrollYNegative();
  void StartCanvasScrollYPositive();
  void StartCanvasSweepClear();
  void StartFontStylePrompt();
  void StartScrollArrowXNegative();
  void StartScrollArrowXPositive();
  void StartScrollArrowYNegative();
  void StartScrollArrowYPositive();
  void StepAnimationPlayer();
  void StopGraphicsToolSound();
  void StopSoundForStates();
  void SwapCanvasUndoBuffer();
  void ToggleAnimationPlayback();
  void ToggleBackgroundLayerButton();
  void ToggleBrushPanelButton();
  void ToggleFrameOverlayButton();
  void ToggleGuideButton();
  void TogglePatternTilingButton();
  void UpdateCanvasEdgeScroll();
  void UpdateGraphicsEditorControlVisibility();
  void ZoomInGraphicsCanvas();
  void ZoomOutGraphicsCanvas();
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
static const SceneHandler onShowGraphicsModePrompt = &Scene::ShowGraphicsModePrompt;
static const SceneHandler onApplyCanvasToolStep_BurstParticle = &Scene::ApplyCanvasToolStep_BurstParticle;
static const SceneHandler onStartCanvasScrollYNegative = &Scene::StartCanvasScrollYNegative;
static const SceneHandler onHandleGraphicsToolOptionButton = &Scene::HandleGraphicsToolOptionButton;
static const SceneHandler onRestoreGraphicsSelectionButton = &Scene::RestoreGraphicsSelectionButton;
static const SceneHandler onPreviousToolListPage = &Scene::PreviousToolListPage;
static const SceneHandler onClearFieldAndResetCastSprite_021ea254_2 = &Scene::ClearFieldAndResetCastSprite_021ea254;
static const SceneHandler onStartCanvasScrollYNegative_2 = &Scene::StartCanvasScrollYNegative;
static const SceneHandler onStartCanvasScrollYPositive_2 = &Scene::StartCanvasScrollYPositive;
static const SceneHandler onClearFieldAndResetCastSprite_021ea334_2 = &Scene::ClearFieldAndResetCastSprite_021ea334;
static const SceneHandler onClearFieldAndResetCastSprite_021ea334 = &Scene::ClearFieldAndResetCastSprite_021ea334;
static const SceneHandler onStartCanvasScrollYPositive = &Scene::StartCanvasScrollYPositive;
static const SceneHandler onStartCanvasScrollXNegative_2 = &Scene::StartCanvasScrollXNegative;
static const SceneHandler onClearFieldAndResetCastSprite_021ea418_2 = &Scene::ClearFieldAndResetCastSprite_021ea418;
static const SceneHandler onClearFieldAndResetCastSprite_021ea418 = &Scene::ClearFieldAndResetCastSprite_021ea418;
static const SceneHandler onStartCanvasScrollXNegative = &Scene::StartCanvasScrollXNegative;
static const SceneHandler onStartCanvasScrollXPositive_2 = &Scene::StartCanvasScrollXPositive;
static const SceneHandler onClearFieldAndResetCastSprite_021ea4f8_2 = &Scene::ClearFieldAndResetCastSprite_021ea4f8;
static const SceneHandler onClearFieldAndResetCastSprite_021ea4f8 = &Scene::ClearFieldAndResetCastSprite_021ea4f8;
static const SceneHandler onStartCanvasScrollXPositive = &Scene::StartCanvasScrollXPositive;
static const SceneHandler onStopSoundForStates = &Scene::StopSoundForStates;
static const SceneHandler onPressAddFrameButton = &Scene::PressAddFrameButton;
static const SceneHandler onOpenGraphicsPrompt_021eac60 = &Scene::OpenGraphicsPrompt_021eac60;
static const SceneHandler onConfigureSelectionPrompt_021eae30 = &Scene::ConfigureSelectionPrompt_021eae30;
static const SceneHandler onToggleAnimationPlayback = &Scene::ToggleAnimationPlayback;
static const SceneHandler onOpenAnimationSpeedPrompt = &Scene::OpenAnimationSpeedPrompt;
static const SceneHandler onToggleBackgroundLayerButton = &Scene::ToggleBackgroundLayerButton;
static const SceneHandler onToggleFrameOverlayButton = &Scene::ToggleFrameOverlayButton;
static const SceneHandler onSelectPrevAnimationFrameButton_2 = &Scene::SelectPrevAnimationFrameButton;
static const SceneHandler onSelectNextAnimationFrameButton_2 = &Scene::SelectNextAnimationFrameButton;
static const SceneHandler onStartScrollArrowYNegative_2 = &Scene::StartScrollArrowYNegative;
static const SceneHandler onResetButtonAndStopSound_2 = &Scene::ResetButtonAndStopSound;
static const SceneHandler onResetButtonAndStopSound = &Scene::ResetButtonAndStopSound;
static const SceneHandler onStartScrollArrowYNegative = &Scene::StartScrollArrowYNegative;
static const SceneHandler onStartScrollArrowYPositive_2 = &Scene::StartScrollArrowYPositive;
static const SceneHandler onReleaseScrollArrow_2 = &Scene::ReleaseScrollArrow;
static const SceneHandler onReleaseScrollArrow = &Scene::ReleaseScrollArrow;
static const SceneHandler onStartScrollArrowYPositive = &Scene::StartScrollArrowYPositive;
static const SceneHandler onStartScrollArrowXNegative_2 = &Scene::StartScrollArrowXNegative;
static const SceneHandler onCallResetButtonAndStopSoundA_2 = &Scene::CallResetButtonAndStopSoundA;
static const SceneHandler onCallResetButtonAndStopSoundA = &Scene::CallResetButtonAndStopSoundA;
static const SceneHandler onStartScrollArrowXNegative = &Scene::StartScrollArrowXNegative;
static const SceneHandler onStartScrollArrowXPositive_2 = &Scene::StartScrollArrowXPositive;
static const SceneHandler onCallResetButtonAndStopSoundB_2 = &Scene::CallResetButtonAndStopSoundB;
static const SceneHandler onCallResetButtonAndStopSoundB = &Scene::CallResetButtonAndStopSoundB;
static const SceneHandler onStartScrollArrowXPositive = &Scene::StartScrollArrowXPositive;
static const SceneHandler onEnableGraphicsEditorLayerFlags_5 = &Scene::EnableGraphicsEditorLayerFlags;
static const SceneHandler onClearFieldAndResetCastSprite_021ea254 = &Scene::ClearFieldAndResetCastSprite_021ea254;
static const SceneHandler onRefreshGraphicsEditorState_5 = &Scene::RefreshGraphicsEditorState;
static const SceneHandler onPressOrientationFlip = &Scene::PressOrientationFlip;
static const SceneHandler onPressOrientationRotate = &Scene::PressOrientationRotate;
static const SceneHandler onRefreshGraphicsEditorState_4 = &Scene::RefreshGraphicsEditorState;
static const SceneHandler onSelectGraphicsTextColor_14 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsTextColor_13 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onZoomOutGraphicsCanvas = &Scene::ZoomOutGraphicsCanvas;
static const SceneHandler onSwapCanvasUndoBuffer_2 = &Scene::SwapCanvasUndoBuffer;
static const SceneHandler onZoomInGraphicsCanvas = &Scene::ZoomInGraphicsCanvas;
static const SceneHandler onActivateGraphicsTool_021e9d64 = &Scene::ActivateGraphicsTool_021e9d64;
static const SceneHandler onSelectAnimationSpeed_5 = &Scene::SelectAnimationSpeed;
static const SceneHandler onSelectGraphicsFontSet_6 = &Scene::SelectGraphicsFontSet;
static const SceneHandler onOpenGraphicsEditorModeSubPanel = &Scene::OpenGraphicsEditorModeSubPanel;
static const SceneHandler onSelectGraphicsFontSet_5 = &Scene::SelectGraphicsFontSet;
static const SceneHandler onOpenEditorSubPanelForMode_4 = &Scene::OpenEditorSubPanelForMode;
static const SceneHandler onCancelFontColorPrompt = &Scene::CancelFontColorPrompt;
static const SceneHandler onSelectGraphicsFontSet_4 = &Scene::SelectGraphicsFontSet;
static const SceneHandler onSelectFramePickerObject_4 = &Scene::SelectFramePickerObject;
static const SceneHandler onSelectFramePickerObject_3 = &Scene::SelectFramePickerObject;
static const SceneHandler onFinishAddCelPrompt = &Scene::FinishAddCelPrompt;
static const SceneHandler onSelectGraphicsTextColor_12 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onShowGraphicsEditorConfirmPrompt = &Scene::ShowGraphicsEditorConfirmPrompt;
static const SceneHandler onOnTextOptionSelected = &Scene::OnTextOptionSelected;
static const SceneHandler onSelectGraphicsTextColor_11 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onDrawGraphicsEditorHintText = &Scene::DrawGraphicsEditorHintText;
static const SceneHandler onSelectGraphicsTextColor_10 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectFramePickerObject_2 = &Scene::SelectFramePickerObject;
static const SceneHandler onResetAnimationAndClearSceneFlag_021eec68_2 = &Scene::ResetAnimationAndClearSceneFlag_021eec68;
static const SceneHandler onSelectAnimationSpeed_4 = &Scene::SelectAnimationSpeed;
static const SceneHandler onSelectAnimationSpeed_3 = &Scene::SelectAnimationSpeed;
static const SceneHandler onApplyGraphicsEditorToolMode = &Scene::ApplyGraphicsEditorToolMode;
static const SceneHandler onCancelFontStylePrompt = &Scene::CancelFontStylePrompt;
static const SceneHandler onSelectAnimationSpeed_2 = &Scene::SelectAnimationSpeed;
static const SceneHandler onShowFramePickerFrames_2 = &Scene::ShowFramePickerFrames;
static const SceneHandler onOpenEditorObjectGridPanel_021ebf90 = &Scene::OpenEditorObjectGridPanel_021ebf90;
static const SceneHandler onSelectGraphicsFontSet_3 = &Scene::SelectGraphicsFontSet;
static const SceneHandler onScaleInFontHintIcon = &Scene::ScaleInFontHintIcon;
static const SceneHandler onStartCanvasSweepClear = &Scene::StartCanvasSweepClear;
static const SceneHandler onSetEnabledTrue_2 = &Scene::SetEnabledTrue;
static const SceneHandler onCommitGraphicsEditorLayer = &Scene::CommitGraphicsEditorLayer;
static const SceneHandler onSetEnabledTrue = &Scene::SetEnabledTrue;
static const SceneHandler onSwapCanvasUndoBuffer = &Scene::SwapCanvasUndoBuffer;
static const SceneHandler onOpenEditorSubPanelForMode_3 = &Scene::OpenEditorSubPanelForMode;
static const SceneHandler onApplyCanvasToolStep_LineFill = &Scene::ApplyCanvasToolStep_LineFill;
static const SceneHandler onOnGraphicsMode9OptionSelected = &Scene::OnGraphicsMode9OptionSelected;
static const SceneHandler onSelectGraphicsColor = &Scene::SelectGraphicsColor;
static const SceneHandler onSelectGraphicsPageItem = &Scene::SelectGraphicsPageItem;
static const SceneHandler onPreviousToolListPage_2 = &Scene::PreviousToolListPage;
static const SceneHandler onNextToolListPage_2 = &Scene::NextToolListPage;
static const SceneHandler onPressZoomInButton = &Scene::PressZoomInButton;
static const SceneHandler onPressZoomOutButton = &Scene::PressZoomOutButton;
static const SceneHandler onSelectPrevAnimationFrameButton = &Scene::SelectPrevAnimationFrameButton;
static const SceneHandler onSelectNextAnimationFrameButton = &Scene::SelectNextAnimationFrameButton;
static const SceneHandler onSetWidgetAnimationForEditorMode = &Scene::SetWidgetAnimationForEditorMode;
static const SceneHandler onSelectFramePickerFrame = &Scene::SelectFramePickerFrame;
static const SceneHandler onDrawPickerAnimationName = &Scene::DrawPickerAnimationName;
static const SceneHandler onHideControlAndSetEntryAnimation_021eecfc = &Scene::HideControlAndSetEntryAnimation_021eecfc;
static const SceneHandler onUpdateGraphicsEditorControlVisibility = &Scene::UpdateGraphicsEditorControlVisibility;
static const SceneHandler onProcessFieldB318 = &Scene::ProcessFieldB318;
static const SceneHandler onEnableGraphicsEditorLayerFlags_4 = &Scene::EnableGraphicsEditorLayerFlags;
static const SceneHandler onOnGraphicsCanvasTouchDown_2 = &Scene::OnGraphicsCanvasTouchDown;
static const SceneHandler onOnGraphicsCanvasTouchDown = &Scene::OnGraphicsCanvasTouchDown;
static const SceneHandler onOnGraphicsCanvasTouchUp = &Scene::OnGraphicsCanvasTouchUp;
static const SceneHandler onOnGraphicsCanvasTouchDrag = &Scene::OnGraphicsCanvasTouchDrag;
static const SceneHandler onUpdateCanvasEdgeScroll = &Scene::UpdateCanvasEdgeScroll;
static const SceneHandler onShowFramePickerFrames = &Scene::ShowFramePickerFrames;
static const SceneHandler onApplyCanvasFloodFillStep_2 = &Scene::ApplyCanvasFloodFillStep;
static const SceneHandler onApplyCanvasFloodFillStep = &Scene::ApplyCanvasFloodFillStep;
static const SceneHandler onApplyCanvasToolStep_BrushLine = &Scene::ApplyCanvasToolStep_BrushLine;
static const SceneHandler onApplyCanvasBrushOutlineStep = &Scene::ApplyCanvasBrushOutlineStep;
static const SceneHandler onApplyCanvasToolStep_PatternLine = &Scene::ApplyCanvasToolStep_PatternLine;
static const SceneHandler onApplyCanvasBrushEllipseStep = &Scene::ApplyCanvasBrushEllipseStep;
static const SceneHandler onApplyCanvasInsetEllipseStep = &Scene::ApplyCanvasInsetEllipseStep;
static const SceneHandler onApplyCanvasFilledEllipseStep = &Scene::ApplyCanvasFilledEllipseStep;
static const SceneHandler onEnableGraphicsEditorLayerFlags_3 = &Scene::EnableGraphicsEditorLayerFlags;
static const SceneHandler onRefreshGraphicsEditorState_3 = &Scene::RefreshGraphicsEditorState;
static const SceneHandler onEnableGraphicsEditorLayerFlags_2 = &Scene::EnableGraphicsEditorLayerFlags;
static const SceneHandler onRefreshGraphicsEditorState_2 = &Scene::RefreshGraphicsEditorState;
static const SceneHandler onFinishCelImport = &Scene::FinishCelImport;
static const SceneHandler onResetAnimationAndClearSceneFlag_021eec68 = &Scene::ResetAnimationAndClearSceneFlag_021eec68;
static const SceneHandler onEnableGraphicsEditorLayerFlags = &Scene::EnableGraphicsEditorLayerFlags;
static const SceneHandler onOpenCelImportPicker = &Scene::OpenCelImportPicker;
static const SceneHandler onSelectGraphicsTextColor_9 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onOpenEditorSubPanelForMode_2 = &Scene::OpenEditorSubPanelForMode;
static const SceneHandler onSelectAnimationSpeed = &Scene::SelectAnimationSpeed;
static const SceneHandler onFinishFontColorPrompt = &Scene::FinishFontColorPrompt;
static const SceneHandler onSelectGraphicsFontSet_2 = &Scene::SelectGraphicsFontSet;
static const SceneHandler onRefreshGraphicsEditorState = &Scene::RefreshGraphicsEditorState;
static const SceneHandler onEnterGraphicsZoomedEditMode = &Scene::EnterGraphicsZoomedEditMode;
static const SceneHandler onCancelGraphicsSubTool = &Scene::CancelGraphicsSubTool;
static const SceneHandler onExitGraphicsZoomedEditMode = &Scene::ExitGraphicsZoomedEditMode;
static const SceneHandler onStartFontStylePrompt = &Scene::StartFontStylePrompt;
static const SceneHandler onApplyCanvasToolStep_ResizeBuffer = &Scene::ApplyCanvasToolStep_ResizeBuffer;
static const SceneHandler onOpenEditorSubPanelForMode = &Scene::OpenEditorSubPanelForMode;
static const SceneHandler onFinishFontStylePrompt = &Scene::FinishFontStylePrompt;
static const SceneHandler onCloseFramePicker_2 = &Scene::CloseFramePicker;
static const SceneHandler onSelectGraphicsFontSet = &Scene::SelectGraphicsFontSet;
static const SceneHandler onActivateGraphicsTool_021e9e80 = &Scene::ActivateGraphicsTool_021e9e80;
static const SceneHandler onActivateGraphicsTool_021e9f88 = &Scene::ActivateGraphicsTool_021e9f88;
static const SceneHandler onSelectGraphicsTextColor_8 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsTextColor_7 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onAnimateGraphicsFrameCreation = &Scene::AnimateGraphicsFrameCreation;
static const SceneHandler onFinishDeleteCelPrompt = &Scene::FinishDeleteCelPrompt;
static const SceneHandler onCancelDeleteCelPrompt = &Scene::CancelDeleteCelPrompt;
static const SceneHandler onSetEnabledFalse = &Scene::SetEnabledFalse;
static const SceneHandler onAnimateGraphicsFrameDeletion = &Scene::AnimateGraphicsFrameDeletion;
static const SceneHandler onInitEditorControlAnimAndPosition = &Scene::InitEditorControlAnimAndPosition;
static const SceneHandler onCallRefreshGraphicsEditorState = &Scene::CallRefreshGraphicsEditorState;
static const SceneHandler onFinishAnimationSpeedPrompt = &Scene::FinishAnimationSpeedPrompt;
static const SceneHandler onCancelAnimationSpeed = &Scene::CancelAnimationSpeed;
static const SceneHandler onStopGraphicsToolSound = &Scene::StopGraphicsToolSound;
static const SceneHandler onSelectGraphicsTextColor_6 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onCloseFramePicker = &Scene::CloseFramePicker;
static const SceneHandler onPasteSelectedGraphicsFrame = &Scene::PasteSelectedGraphicsFrame;
static const SceneHandler onReturnToFramePickerAnimations = &Scene::ReturnToFramePickerAnimations;
static const SceneHandler onRenderGraphicsSelectionFrames = &Scene::RenderGraphicsSelectionFrames;
static const SceneHandler onShowFramePickerPrompt = &Scene::ShowFramePickerPrompt;
static const SceneHandler onShowGraphicsEditorMainControls = &Scene::ShowGraphicsEditorMainControls;
static const SceneHandler onSelectGraphicsTextColor_5 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsStampCategory = &Scene::SelectGraphicsStampCategory;
static const SceneHandler onApplyCanvasSelectionButton = &Scene::ApplyCanvasSelectionButton;
static const SceneHandler onCancelAddCelPrompt = &Scene::CancelAddCelPrompt;
static const SceneHandler onOnGraphicsShapeOptionSelected = &Scene::OnGraphicsShapeOptionSelected;
static const SceneHandler onNextToolListPage = &Scene::NextToolListPage;
static const SceneHandler onResetObjectAndRefreshPanel131c = &Scene::ResetObjectAndRefreshPanel131c;
static const SceneHandler onSelectFramePickerObject = &Scene::SelectFramePickerObject;
static const SceneHandler onTogglePatternTilingButton = &Scene::TogglePatternTilingButton;
static const SceneHandler onOpenTextColorPrompt = &Scene::OpenTextColorPrompt;
static const SceneHandler onOpenFontSetPrompt = &Scene::OpenFontSetPrompt;
static const SceneHandler onConfirmOrientation = &Scene::ConfirmOrientation;
static const SceneHandler onStepAnimationPlayer = &Scene::StepAnimationPlayer;
static const SceneHandler onSaveSelectionAndExitScene = &Scene::SaveSelectionAndExitScene;
static const SceneHandler onSelectGraphicsTextColor_4 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsTextColor_3 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsTextColor_2 = &Scene::SelectGraphicsTextColor;
static const SceneHandler onSelectGraphicsTextColor = &Scene::SelectGraphicsTextColor;
static const SceneHandler onApplyCanvasToolStep_FreeBuffer = &Scene::ApplyCanvasToolStep_FreeBuffer;
static const SceneHandler onClearCanvasSweepRow = &Scene::ClearCanvasSweepRow;
static const SceneHandler onClearGraphicsCanvas = &Scene::ClearGraphicsCanvas;
static const SceneHandler onPressFlipHorizontalButton = &Scene::PressFlipHorizontalButton;
static const SceneHandler onToggleBrushPanelButton = &Scene::ToggleBrushPanelButton;
static const SceneHandler onActivateGraphicsSelectionButton = &Scene::ActivateGraphicsSelectionButton;
static const SceneHandler onToggleGuideButton = &Scene::ToggleGuideButton;
static const SceneHandler onCycleGraphicsSubModeButton = &Scene::CycleGraphicsSubModeButton;
static const SceneHandler onMoveCanvasSweepWidgets = &Scene::MoveCanvasSweepWidgets;
static const SceneHandler onShowPrompt_021e7c58 = &Scene::ShowPrompt_021e7c58;
#pragma force_active reset

#pragma define_section TABLE_02204184 ".wwdata.02204184" abs32 RW
#pragma section TABLE_02204184 begin
extern "C" { const LayoutRecord data_ov017_02204184[] = {
  {0x10, 16, 177, 10, 10, {191, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onShowPrompt_021e7c58)},
  {0x10, 16, 177, 10, 10, {220, 191, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onShowGraphicsEditorConfirmPrompt)},
  {0x10, 16, 177, 10, 10, {218, 0, 0, 0}, -1, 174, 0, static_cast<ControlHandler>(onCancelGraphicsSubTool)},
  {0x10, 16, 177, 10, 10, {222, 0, 0, 0}, 983147, 175, 0, static_cast<ControlHandler>(onExitGraphicsZoomedEditMode)},
  {0x10, 240, 74, 0, 0, {229, 0, 0, 0}, -1, -1, 0},
  {0x10, 15, 44, 10, 10, {95, 0, 0, 0}, 983089, 5, 0, static_cast<ControlHandler>(onEnterGraphicsZoomedEditMode)},
  {0x10, 90, 16, 10, 10, {267, 0, 0, 0}, 983145, 156, 0, static_cast<ControlHandler>(onPressFlipHorizontalButton)},
  {0x10, 111, 16, 10, 10, {269, 0, 0, 0}, 983146, 157, 0, static_cast<ControlHandler>(onResetObjectAndRefreshPanel131c)},
  {0x10, 188, 16, 10, 10, {330, 0, 0, 0}, 983144, 5, 0, static_cast<ControlHandler>(onApplyCanvasSelectionButton)},
  {0x10, 188, 16, 18, 10, {0, 0, 0, 0}, 983143, -1, 0, static_cast<ControlHandler>(onActivateGraphicsSelectionButton)},
  {0x10, 150, 16, 18, 10, {3, 0, 0, 0}, 983142, -1, 0, static_cast<ControlHandler>(onRestoreGraphicsSelectionButton)},
  {0x10, 142, 16, 10, 10, {257, 0, 0, 0}, 983040, 228, 0, static_cast<ControlHandler>(onClearGraphicsCanvas)},
  {0x10, 163, 16, 10, 10, {259, 0, 0, 0}, 983041, 229, 0, static_cast<ControlHandler>(onStartCanvasSweepClear)},
  {0x10, 184, 16, 10, 10, {261, 0, 0, 0}, 983042, 230, 0, static_cast<ControlHandler>(onActivateGraphicsTool_021e9d64)},
  {0x10, 205, 16, 10, 10, {263, 0, 0, 0}, 983043, 231, 0, static_cast<ControlHandler>(onActivateGraphicsTool_021e9e80)},
  {0x10, 226, 16, 10, 10, {265, 0, 0, 0}, 983044, 232, 0, static_cast<ControlHandler>(onActivateGraphicsTool_021e9f88)},
  {0x10, 15, 94, 10, 10, {309, 0, 0, 0}, 983098, -1, 0, static_cast<ControlHandler>(onOpenTextColorPrompt)},
  {0x10, 15, 119, 10, 10, {311, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onOpenFontSetPrompt)},
  {0x10, 15, 144, 10, 10, {323, 0, 0, 0}, 983099, 102, 0, static_cast<ControlHandler>(onCycleGraphicsSubModeButton)},
  {0x10, 7, 16, 7, 8, {193, 0, 0, 0}, 983123, -1, 0, static_cast<ControlHandler>(onPreviousToolListPage)},
  {0x10, 249, 16, 7, 8, {195, 0, 0, 0}, 983123, -1, 0, static_cast<ControlHandler>(onNextToolListPage)},
  {0x10, 15, 69, 10, 10, {234, 0, 0, 0}, 983086, 5, 0, static_cast<ControlHandler>(onShowGraphicsModePrompt)},
  {0x10, 241, 121, 10, 10, {350, 352, 0, 0}, 983102, 114, 0, static_cast<ControlHandler>(onToggleBrushPanelButton)},
  {0x10, 241, 121, 10, 10, {354, 356, 0, 0}, 983149, 114, 0, static_cast<ControlHandler>(onToggleGuideButton)},
  {0x10, 15, 94, 10, 10, {243, 245, 0, 0}, 983203, 183, 0, static_cast<ControlHandler>(onTogglePatternTilingButton)},
  {0x10, 240, 152, 10, 10, {211, 0, 0, 0}, 983205, -1, 0, static_cast<ControlHandler>(onHandleGraphicsToolOptionButton)},
  {0x10, 240, 57, 11, 6, {203, 0, 0, 0}, 983208, -1, 0, static_cast<ControlHandler>(onZoomInGraphicsCanvas)},
  {0x10, 240, 91, 11, 6, {207, 0, 0, 0}, 983213, -1, 0, static_cast<ControlHandler>(onZoomOutGraphicsCanvas)},
  {0x10, 128, 33, 13, 7, {358, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartCanvasScrollYNegative), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea254), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea254_2), static_cast<ControlHandler>(onStartCanvasScrollYNegative_2)},
  {0x10, 128, 159, 13, 7, {360, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartCanvasScrollYPositive_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea334_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea334), static_cast<ControlHandler>(onStartCanvasScrollYPositive)},
  {0x10, 32, 96, 7, 13, {362, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartCanvasScrollXNegative_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea418_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea418), static_cast<ControlHandler>(onStartCanvasScrollXNegative)},
  {0x10, 224, 96, 7, 13, {364, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onStartCanvasScrollXPositive_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea4f8_2), static_cast<ControlHandler>(onClearFieldAndResetCastSprite_021ea4f8), static_cast<ControlHandler>(onStartCanvasScrollXPositive)},
}; }
#pragma section TABLE_02204184 end

#pragma define_section TABLE_02203d04 ".wwdata.02203d04" abs32 RW
#pragma section TABLE_02203d04 begin
extern "C" { const LayoutRecord data_ov017_02203d04[] = {
  {0x10, 216, 38, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x10, 216, 38, 0, 0, {132, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 56, 0, 0, {63, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 67, 0, 0, {228, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 67, 0, 0, {224, 0, 0, 0}, -1, -1, 0},
  {0x10, 185, 84, 9, 9, {366, 368, 0, 0}, 983107, -1, 0, static_cast<ControlHandler>(onPressAddFrameButton)},
  {0x10, 207, 84, 9, 9, {369, 371, 0, 0}, 983115, -1, 0, static_cast<ControlHandler>(onOpenGraphicsPrompt_021eac60)},
  {0x10, 196, 105, 20, 9, {372, 0, 0, 0}, 983114, -1, 0, static_cast<ControlHandler>(onConfigureSelectionPrompt_021eae30)},
  {0x10, 185, 130, 9, 9, {374, 377, 0, 0}, 983109, 5, 0, static_cast<ControlHandler>(onToggleAnimationPlayback)},
  {0x10, 207, 130, 9, 8, {383, 0, 0, 0}, 983122, -1, 0, static_cast<ControlHandler>(onOpenAnimationSpeedPrompt)},
  {0x10, 185, 152, 9, 9, {379, 381, 0, 0}, 983112, 5, 0, static_cast<ControlHandler>(onToggleBackgroundLayerButton)},
  {0x10, 207, 152, 9, 9, {398, 400, 0, 0}, 983117, 5, 0, static_cast<ControlHandler>(onToggleFrameOverlayButton)},
  {0x10, 178, 56, 8, 8, {197, 0, 0, 0}, 983120, 170, 0, static_cast<ControlHandler>(onSelectPrevAnimationFrameButton_2)},
  {0x10, 214, 56, 8, 8, {200, 0, 0, 0}, 983121, 171, 0, static_cast<ControlHandler>(onSelectNextAnimationFrameButton_2)},
  {0x10, 96, 42, 12, 12, {424, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(onStartScrollArrowYNegative_2), static_cast<ControlHandler>(onResetButtonAndStopSound_2), static_cast<ControlHandler>(onResetButtonAndStopSound), static_cast<ControlHandler>(onStartScrollArrowYNegative)},
  {0x10, 96, 150, 12, 12, {427, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(onStartScrollArrowYPositive_2), static_cast<ControlHandler>(onReleaseScrollArrow_2), static_cast<ControlHandler>(onReleaseScrollArrow), static_cast<ControlHandler>(onStartScrollArrowYPositive)},
  {0x10, 42, 96, 12, 12, {430, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(onStartScrollArrowXNegative_2), static_cast<ControlHandler>(onCallResetButtonAndStopSoundA_2), static_cast<ControlHandler>(onCallResetButtonAndStopSoundA), static_cast<ControlHandler>(onStartScrollArrowXNegative)},
  {0x10, 150, 96, 12, 12, {433, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(onStartScrollArrowXPositive_2), static_cast<ControlHandler>(onCallResetButtonAndStopSoundB_2), static_cast<ControlHandler>(onCallResetButtonAndStopSoundB), static_cast<ControlHandler>(onStartScrollArrowXPositive)},
}; }
#pragma section TABLE_02203d04 end

#pragma define_section TABLE_0220328c ".wwdata.0220328c" abs32 RW
#pragma section TABLE_0220328c begin
extern "C" { const LayoutRecord data_ov017_0220328c[] = {
  {0x10, 96, 96, 21, 11, {267, 0, 0, 0}, 983059, 154, 0, static_cast<ControlHandler>(onPressOrientationFlip)},
  {0x10, 160, 96, 21, 11, {269, 0, 0, 0}, 983062, 155, 0, static_cast<ControlHandler>(onPressOrientationRotate)},
  {0x10, 128, 104, 0, 0, {71, 0, 0, 0}, 0, 0, 0},
}; }
#pragma section TABLE_0220328c end

#pragma define_section TABLE_02203944 ".wwdata.02203944" abs32 RW
#pragma section TABLE_02203944 begin
extern "C" { const LayoutRecord data_ov017_02203944[] = {
  {0x10, 67, 83, 8, 8, {336, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_14)},
  {0x10, 87, 83, 8, 8, {337, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_13)},
  {0x10, 107, 83, 8, 8, {338, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_10)},
  {0x10, 127, 83, 8, 8, {339, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_11)},
  {0x10, 147, 83, 8, 8, {340, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_8)},
  {0x10, 167, 83, 8, 8, {341, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_5)},
  {0x10, 187, 83, 8, 8, {342, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_6)},
  {0x10, 67, 103, 8, 8, {343, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_7)},
  {0x10, 87, 103, 8, 8, {344, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_4)},
  {0x10, 107, 103, 8, 8, {345, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_9)},
  {0x10, 127, 103, 8, 8, {346, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_12)},
  {0x10, 147, 103, 8, 8, {347, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_3)},
  {0x10, 167, 103, 8, 8, {348, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor)},
  {0x10, 187, 103, 8, 8, {349, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(onSelectGraphicsTextColor_2)},
  {0x10, 67, 83, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02203944 end

#pragma define_section TABLE_02203704 ".wwdata.02203704" abs32 RW
#pragma section TABLE_02203704 begin
extern "C" { const LayoutRecord data_ov017_02203704[] = {
  {0x10, 68, 120, 8, 8, {415, 0, 0, 0}, 983065, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet_3)},
  {0x10, 92, 120, 8, 8, {416, 0, 0, 0}, 983066, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet_5)},
  {0x10, 116, 120, 8, 8, {417, 0, 0, 0}, 983067, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet_2)},
  {0x10, 140, 120, 8, 8, {418, 0, 0, 0}, 983068, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet_4)},
  {0x10, 164, 120, 8, 8, {419, 0, 0, 0}, 983069, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet)},
  {0x10, 188, 120, 8, 8, {420, 0, 0, 0}, 983070, 100, 0, static_cast<ControlHandler>(onSelectGraphicsFontSet_6)},
  {0x10, 80, 120, 0, 0, {109, 0, 0, 0}, -1, -1, 0},
  {0x10, 209, 95, 0, 0, {423, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 80, 0, 0, {422, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02203704 end

#pragma define_section TABLE_02203544 ".wwdata.02203544" abs32 RW
#pragma section TABLE_02203544 begin
extern "C" { const LayoutRecord data_ov017_02203544[] = {
  {0x10, 80, 111, 8, 8, {410, 0, 0, 0}, 983079, 90, 0, static_cast<ControlHandler>(onSelectAnimationSpeed_5)},
  {0x10, 104, 111, 8, 8, {411, 0, 0, 0}, 983080, 91, 0, static_cast<ControlHandler>(onSelectAnimationSpeed)},
  {0x10, 128, 111, 8, 8, {412, 0, 0, 0}, 983081, 92, 0, static_cast<ControlHandler>(onSelectAnimationSpeed_4)},
  {0x10, 152, 111, 8, 8, {413, 0, 0, 0}, 983082, 93, 0, static_cast<ControlHandler>(onSelectAnimationSpeed_2)},
  {0x10, 176, 111, 8, 8, {414, 0, 0, 0}, 983083, 94, 0, static_cast<ControlHandler>(onSelectAnimationSpeed_3)},
  {0x10, 80, 111, 0, 0, {109, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 79, 0, 0, {407, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02203544 end

#pragma define_section TABLE_02204984 ".wwdata.02204984" abs32 RW
#pragma section TABLE_02204984 begin
extern "C" { const LayoutRecord data_ov017_02204984[] = {
  {0x10, 88, 61, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 61, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 61, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 141, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 141, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectFramePickerObject)},
  {0x10, 169, 61, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectFramePickerObject_2)},
  {0x10, 88, 141, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectFramePickerObject_3)},
  {0x10, 169, 141, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onSelectFramePickerObject_4)},
  {0x10, 93, 61, 0, 0, {153, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 61, 0, 0, {154, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 141, 0, 0, {155, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 141, 0, 0, {156, 0, 0, 0}, -1, -1, 0},
  {0x10, 92, 101, 0, 0, {131, 0, 0, 0}, -1, -1, 0},
  {0x10, 164, 101, 0, 0, {132, 0, 0, 0}, -1, -1, 0},
  {0x10, 92, 181, 0, 0, {133, 0, 0, 0}, -1, -1, 0},
  {0x10, 164, 181, 0, 0, {134, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {113, 109, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onShowFramePickerFrames_2)},
  {0x10, 22, 181, 18, 8, {3, 6, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onCloseFramePicker_2)},
  {0x20, 240, 60, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x20, 224, 60, 0, 0, {133, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02204984 end
