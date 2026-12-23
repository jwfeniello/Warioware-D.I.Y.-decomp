/* The layout tables of overlay 8 whose handlers its static initializer
 * (__sinit_ov008_021e52c8) fills in: each record places one sprite and names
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
  void AskDeleteMakerSlot();
  void BlinkGameLengthFrame();
  void CancelMakerName();
  void CancelMakerSlotCopy();
  void ChooseMakerCategory();
  void ConfirmMakerName();
  void CopyMakerSlot();
  void DeleteMakerSlot();
  void EndMakerSlotCopy();
  void ExitMakerMatic();
  void LeaveMakerMatic();
  void MoveGameLengthDemoRunner();
  void OpenCategorySelectionScreen();
  void OpenComicMaker();
  void OpenGameLengthScreen();
  void OpenGameMaker();
  void OpenMakerNameEntry();
  void OpenMakerRenameEntry();
  void OpenRecordMaker();
  void OpenShopForImport();
  void PressMakerSlotBack();
  void PressMakerSlotCopy();
  void PressMakerSlotEditOrNew();
  void PressMakerSlotImport();
  void PressMakerSlotRename();
  void ReturnFromMakerNameEntry();
  void ReturnToMakerCategories();
  void SelectMakerMaticGameLength();
  void SelectMakerMaticKind();
  void SelectMakerSlot();
  void ShowMakerSlotScreen();
  void StartGameLengthDemo();
  void StartMakerSlotCopy();
  void StartMakerSlotScreen();
  void StepMakerSlotTitle();
  void ToggleMakerMaticMusic();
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
static const SceneHandler onCancelMakerSlotCopy = &Scene::CancelMakerSlotCopy;
static const SceneHandler onSelectMakerMaticGameLength = &Scene::SelectMakerMaticGameLength;
static const SceneHandler onSelectMakerSlot = &Scene::SelectMakerSlot;
static const SceneHandler onPressMakerSlotEditOrNew_3 = &Scene::PressMakerSlotEditOrNew;
static const SceneHandler onPressMakerSlotBack = &Scene::PressMakerSlotBack;
static const SceneHandler onOpenGameMaker_2 = &Scene::OpenGameMaker;
static const SceneHandler onBlinkGameLengthFrame = &Scene::BlinkGameLengthFrame;
static const SceneHandler onSelectMakerMaticKind_3 = &Scene::SelectMakerMaticKind;
static const SceneHandler onOpenRecordMaker_2 = &Scene::OpenRecordMaker;
static const SceneHandler onOpenMakerRenameEntry = &Scene::OpenMakerRenameEntry;
static const SceneHandler onStepMakerSlotTitle = &Scene::StepMakerSlotTitle;
static const SceneHandler onToggleMakerMaticMusic = &Scene::ToggleMakerMaticMusic;
static const SceneHandler onSelectMakerMaticKind_2 = &Scene::SelectMakerMaticKind;
static const SceneHandler onChooseMakerCategory = &Scene::ChooseMakerCategory;
static const SceneHandler onOpenCategorySelectionScreen = &Scene::OpenCategorySelectionScreen;
static const SceneHandler onDeleteMakerSlot = &Scene::DeleteMakerSlot;
static const SceneHandler onStartMakerSlotCopy = &Scene::StartMakerSlotCopy;
static const SceneHandler onEndMakerSlotCopy_2 = &Scene::EndMakerSlotCopy;
static const SceneHandler onEndMakerSlotCopy = &Scene::EndMakerSlotCopy;
static const SceneHandler onConfirmMakerName = &Scene::ConfirmMakerName;
static const SceneHandler onCancelMakerName = &Scene::CancelMakerName;
static const SceneHandler onOpenRecordMaker = &Scene::OpenRecordMaker;
static const SceneHandler onExitMakerMatic = &Scene::ExitMakerMatic;
static const SceneHandler onReturnFromMakerNameEntry = &Scene::ReturnFromMakerNameEntry;
static const SceneHandler onShowMakerSlotScreen = &Scene::ShowMakerSlotScreen;
static const SceneHandler onPressMakerSlotCopy = &Scene::PressMakerSlotCopy;
static const SceneHandler onMoveGameLengthDemoRunner = &Scene::MoveGameLengthDemoRunner;
static const SceneHandler onAskDeleteMakerSlot = &Scene::AskDeleteMakerSlot;
static const SceneHandler onOpenMakerNameEntry = &Scene::OpenMakerNameEntry;
static const SceneHandler onSelectMakerMaticKind = &Scene::SelectMakerMaticKind;
static const SceneHandler onLeaveMakerMatic = &Scene::LeaveMakerMatic;
static const SceneHandler onOpenGameLengthScreen = &Scene::OpenGameLengthScreen;
static const SceneHandler onPressMakerSlotRename = &Scene::PressMakerSlotRename;
static const SceneHandler onStartMakerSlotScreen = &Scene::StartMakerSlotScreen;
static const SceneHandler onOpenGameMaker = &Scene::OpenGameMaker;
static const SceneHandler onReturnToMakerCategories = &Scene::ReturnToMakerCategories;
static const SceneHandler onPressMakerSlotImport = &Scene::PressMakerSlotImport;
static const SceneHandler onStartGameLengthDemo = &Scene::StartGameLengthDemo;
static const SceneHandler onOpenComicMaker_2 = &Scene::OpenComicMaker;
static const SceneHandler onCopyMakerSlot = &Scene::CopyMakerSlot;
static const SceneHandler onPressMakerSlotEditOrNew_2 = &Scene::PressMakerSlotEditOrNew;
static const SceneHandler onPressMakerSlotEditOrNew = &Scene::PressMakerSlotEditOrNew;
static const SceneHandler onSelectMakerSlot_2 = &Scene::SelectMakerSlot;
static const SceneHandler onOpenComicMaker = &Scene::OpenComicMaker;
static const SceneHandler onOpenShopForImport = &Scene::OpenShopForImport;
static const SceneHandler onSelectMakerMaticGameLength_2 = &Scene::SelectMakerMaticGameLength;
#pragma force_active reset

#pragma define_section TABLE_021e5da4 ".wwdata.021e5da4" abs32 RW
#pragma section TABLE_021e5da4 begin
extern "C" { const LayoutRecord data_ov008_021e5da4[] = {
  {0x10, 128, 40, 95, 24, {54, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerMaticKind_3)},
  {0x10, 128, 88, 95, 24, {56, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerMaticKind)},
  {0x10, 128, 136, 95, 24, {55, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerMaticKind_2)},
  {0x10, 128, 136, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x20, 128, 26, 0, 0, {220, 0, 0, 0}, -1, -1, 0},
  {0x20, 100, 78, 0, 0, {221, 0, 0, 0}, -1, -1, 0},
  {0x20, 161, 80, 0, 0, {222, 0, 0, 0}, -1, -1, 0},
  {0x20, 128, 139, 0, 0, {223, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 168, 23, 10, {215, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onToggleMakerMaticMusic)},
  {0x10, 224, 177, 29, 16, {35, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onChooseMakerCategory)},
  {0x10, 32, 177, 29, 16, {37, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onLeaveMakerMatic)},
}; }
#pragma section TABLE_021e5da4 end

#pragma define_section TABLE_021e6064 ".wwdata.021e6064" abs32 RW
#pragma section TABLE_021e6064 begin
extern "C" { const LayoutRecord data_ov008_021e6064[] = {
  {0x10, 16, 181, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotBack)},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotEditOrNew)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressMakerSlotRename)},
  {0x10, 228, 181, 24, 8, {39, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotEditOrNew_3)},
  {0x10, 228, 181, 24, 8, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotEditOrNew_2)},
  {0x10, 158, 181, 24, 8, {43, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onAskDeleteMakerSlot)},
  {0x10, 98, 181, 24, 8, {45, 45, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotCopy)},
  {0x10, 98, 181, 24, 8, {47, 47, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onPressMakerSlotImport)},
  {0x20, 12, 11, 0, 0, {219, 0, 0, 0}, -1, -1, 0},
  {0x20, 67, 17, 0, 0, {89, 0, 0, 0}, -1, -1, 0},
  {0x20, 32, 176, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 181, 18, 8, {3, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onCancelMakerSlotCopy)},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(onCopyMakerSlot)},
}; }
#pragma section TABLE_021e6064 end

#pragma define_section TABLE_021e5c64 ".wwdata.021e5c64" abs32 RW
#pragma section TABLE_021e5c64 begin
extern "C" { const LayoutRecord data_ov008_021e5c64[] = {
  {0x10, 72, 119, 32, 32, {58, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerSlot_2)},
  {0x10, 184, 119, 32, 32, {61, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerSlot)},
  {0x10, 72, 119, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 68, 0, 0, {98, 0, 0, 0}, -1, -1, 0},
  {0x10, 184, 68, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e5c64 end

#pragma define_section TABLE_021e5b64 ".wwdata.021e5b64" abs32 RW
#pragma section TABLE_021e5b64 begin
extern "C" { const LayoutRecord data_ov008_021e5b64[] = {
  {0x10, 72, 119, 32, 32, {76, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerMaticGameLength)},
  {0x10, 184, 119, 32, 32, {77, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(onSelectMakerMaticGameLength_2)},
  {0x10, 72, 119, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x20, 80, 104, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e5b64 end
