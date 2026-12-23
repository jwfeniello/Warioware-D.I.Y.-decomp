/* The layout tables of overlay 16 whose handlers its static initializer
 * (__sinit_ov016_021e5130) fills in: each record places one sprite and names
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
  void BringShipTruck();
  void CheckShipSaved();
  void CloseShipFinaleBox();
  void CloseShippedMessage();
  void DrawTypedDescription();
  void DriveShipTruck();
  void DropNextShipPair();
  void EnterNextShipPage();
  void EnterPreviousShipPage();
  void FinishShipFadeIn();
  void FinishShipIntro();
  void FinishShipSaving();
  void FinishShipTruck();
  void GoToShopForShipping();
  void LiftShipFinaleBox();
  void LoadShipTruck();
  void OpenShipPageAfterFade();
  void PlayShipIntroFirst();
  void PlayShipIntroSecond();
  void PrepareShippedMessage();
  void PressShipBack();
  void PressShipColor();
  void PressShipLock();
  void PressShipLogoColor();
  void PressShipLogoStyle();
  void PressShipNext();
  void PressShipShape();
  void QuitShipping();
  void ReturnFromShipScreen();
  void ReturnToCreationEditor();
  void ShowShipFinaleBox();
  void ShowShippedMessage();
  void StartShipConveyor();
  void StartShipFinaleTiles();
  void StepShipFinaleBackground();
  void StepShipTruckBackground();
  void StepShippedMessage();
  void UpdateWidgetAbsoluteYAnimation();
  void WaitForShipSave();
  void ZoomInToCase();
  void ZoomOutFromCase();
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
static const SceneHandler onStepShippedMessage = &Scene::StepShippedMessage;
static const SceneHandler onPressShipLogoStyle = &Scene::PressShipLogoStyle;
static const SceneHandler onPressShipLogoStyle_2 = &Scene::PressShipLogoStyle;
static const SceneHandler onPressShipLogoStyle_8 = &Scene::PressShipLogoStyle;
static const SceneHandler onPressShipLock_2 = &Scene::PressShipLock;
static const SceneHandler onPressShipLogoStyle_7 = &Scene::PressShipLogoStyle;
static const SceneHandler onZoomOutFromCase = &Scene::ZoomOutFromCase;
static const SceneHandler onReturnFromShipScreen_2 = &Scene::ReturnFromShipScreen;
static const SceneHandler onFinishShipSaving_2 = &Scene::FinishShipSaving;
static const SceneHandler onFinishShipSaving = &Scene::FinishShipSaving;
static const SceneHandler onPressShipBack_2 = &Scene::PressShipBack;
static const SceneHandler onDrawTypedDescription = &Scene::DrawTypedDescription;
static const SceneHandler onPressShipNext_2 = &Scene::PressShipNext;
static const SceneHandler onFinishShipIntro = &Scene::FinishShipIntro;
static const SceneHandler onPlayShipIntroSecond = &Scene::PlayShipIntroSecond;
static const SceneHandler onShowShipFinaleBox = &Scene::ShowShipFinaleBox;
static const SceneHandler onStepShipTruckBackground = &Scene::StepShipTruckBackground;
static const SceneHandler onPressShipShape_9 = &Scene::PressShipShape;
static const SceneHandler onPressShipShape_8 = &Scene::PressShipShape;
static const SceneHandler onStepShipFinaleBackground = &Scene::StepShipFinaleBackground;
static const SceneHandler onLiftShipFinaleBox = &Scene::LiftShipFinaleBox;
static const SceneHandler onZoomInToCase = &Scene::ZoomInToCase;
static const SceneHandler onPlayShipIntroFirst = &Scene::PlayShipIntroFirst;
static const SceneHandler onEnterNextShipPage_2 = &Scene::EnterNextShipPage;
static const SceneHandler onGoToShopForShipping = &Scene::GoToShopForShipping;
static const SceneHandler onPressShipNext = &Scene::PressShipNext;
static const SceneHandler onReturnToCreationEditor = &Scene::ReturnToCreationEditor;
static const SceneHandler onStartShipConveyor = &Scene::StartShipConveyor;
static const SceneHandler onDropNextShipPair = &Scene::DropNextShipPair;
static const SceneHandler onWaitForShipSave = &Scene::WaitForShipSave;
static const SceneHandler onCheckShipSaved = &Scene::CheckShipSaved;
static const SceneHandler onBringShipTruck = &Scene::BringShipTruck;
static const SceneHandler onLoadShipTruck = &Scene::LoadShipTruck;
static const SceneHandler onDriveShipTruck = &Scene::DriveShipTruck;
static const SceneHandler onFinishShipTruck = &Scene::FinishShipTruck;
static const SceneHandler onPrepareShippedMessage = &Scene::PrepareShippedMessage;
static const SceneHandler onReturnFromShipScreen = &Scene::ReturnFromShipScreen;
static const SceneHandler onShowShippedMessage = &Scene::ShowShippedMessage;
static const SceneHandler onPressShipLock = &Scene::PressShipLock;
static const SceneHandler onCloseShippedMessage = &Scene::CloseShippedMessage;
static const SceneHandler onStartShipFinaleTiles = &Scene::StartShipFinaleTiles;
static const SceneHandler onEnterNextShipPage = &Scene::EnterNextShipPage;
static const SceneHandler onCloseShipFinaleBox = &Scene::CloseShipFinaleBox;
static const SceneHandler onPressShipBack = &Scene::PressShipBack;
static const SceneHandler onUpdateWidgetAbsoluteYAnimation = &Scene::UpdateWidgetAbsoluteYAnimation;
static const SceneHandler onPressShipLogoColor = &Scene::PressShipLogoColor;
static const SceneHandler onPressShipShape_7 = &Scene::PressShipShape;
static const SceneHandler onPressShipShape_6 = &Scene::PressShipShape;
static const SceneHandler onQuitShipping = &Scene::QuitShipping;
static const SceneHandler onPressShipShape_5 = &Scene::PressShipShape;
static const SceneHandler onPressShipShape_4 = &Scene::PressShipShape;
static const SceneHandler onEnterPreviousShipPage_2 = &Scene::EnterPreviousShipPage;
static const SceneHandler onPressShipColor = &Scene::PressShipColor;
static const SceneHandler onEnterPreviousShipPage = &Scene::EnterPreviousShipPage;
static const SceneHandler onOpenShipPageAfterFade_3 = &Scene::OpenShipPageAfterFade;
static const SceneHandler onPressShipLogoStyle_6 = &Scene::PressShipLogoStyle;
static const SceneHandler onFinishShipFadeIn = &Scene::FinishShipFadeIn;
static const SceneHandler onPressShipLogoStyle_5 = &Scene::PressShipLogoStyle;
static const SceneHandler onOpenShipPageAfterFade_2 = &Scene::OpenShipPageAfterFade;
static const SceneHandler onPressShipShape_3 = &Scene::PressShipShape;
static const SceneHandler onPressShipShape_2 = &Scene::PressShipShape;
static const SceneHandler onPressShipLogoStyle_4 = &Scene::PressShipLogoStyle;
static const SceneHandler onPressShipShape = &Scene::PressShipShape;
static const SceneHandler onOpenShipPageAfterFade = &Scene::OpenShipPageAfterFade;
static const SceneHandler onPressShipLogoStyle_3 = &Scene::PressShipLogoStyle;
#pragma force_active reset

#pragma define_section TABLE_021e58d0 ".wwdata.021e58d0" abs32 RW
#pragma section TABLE_021e58d0 begin
extern "C" { const LayoutRecord data_ov016_021e58d0[] = {
  {0x10, 28, 181, 24, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onQuitShipping)},
  {0x10, 28, 181, 24, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressShipBack)},
  {0x10, 228, 181, 24, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressShipNext_2)},
}; }
#pragma section TABLE_021e58d0 end

#pragma define_section TABLE_021e5e88 ".wwdata.021e5e88" abs32 RW
#pragma section TABLE_021e5e88 begin
extern "C" { const LayoutRecord data_ov016_021e5e88[] = {
  {0x10, 100, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_5)},
  {0x10, 140, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_4)},
  {0x10, 180, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_6)},
  {0x10, 220, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_8)},
  {0x10, 100, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_9)},
  {0x10, 140, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_7)},
  {0x10, 180, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_2)},
  {0x10, 220, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape_3)},
  {0x10, 40, 88, 16, 16, {46, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipShape)},
  {0x10, 0, 0, 0, 0, {59, 68, 59, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e5e88 end

#pragma define_section TABLE_021e5c48 ".wwdata.021e5c48" abs32 RW
#pragma section TABLE_021e5c48 begin
extern "C" { const LayoutRecord data_ov016_021e5c48[] = {
  {0x10, 100, 56, 12, 8, {75, 91, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_6)},
  {0x10, 140, 56, 12, 8, {77, 93, 127, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_5)},
  {0x10, 180, 56, 12, 8, {79, 95, 129, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_3)},
  {0x10, 220, 56, 12, 8, {81, 97, 131, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_7)},
  {0x10, 100, 88, 12, 8, {83, 99, 133, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_4)},
  {0x10, 140, 88, 12, 8, {85, 101, 135, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle)},
  {0x10, 180, 88, 12, 8, {87, 103, 137, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_2)},
  {0x10, 220, 88, 12, 8, {89, 105, 139, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLogoStyle_8)},
  {0x10, 0, 0, 0, 0, {70, 71, 72, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e5c48 end

#pragma define_section TABLE_021e5990 ".wwdata.021e5990" abs32 RW
#pragma section TABLE_021e5990 begin
extern "C" { const LayoutRecord data_ov016_021e5990[] = {
  {0x10, 76, 92, 28, 28, {141, 143, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLock)},
  {0x10, 180, 92, 28, 28, {142, 144, 146, 0}, -1, 14, 0, static_cast<ControlHandler>(onPressShipLock_2)},
  {0x10, 0, 0, 0, 0, {74, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e5990 end
