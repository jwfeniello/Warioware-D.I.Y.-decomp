/* The layout tables of overlay 9 whose handlers its static initializer
 * (__sinit_ov009_021e1798) fills in: each record places one sprite and names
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
  void BeginScrollBarDrag();
  void EndScrollBarDrag();
  void LeaveMessageBoard();
  void PageScrollBarAtTouch();
  void PressMessageBoardBack();
  void ReleaseScrollDownArrow();
  void ReleaseScrollUpArrow();
  void RepeatBoardScrollUp();
  void RepeatScrollBarPage();
  void RepeatScrollDown();
  void ScrollMenuListDown();
  void ScrollMenuListUp();
  void SelectTouchedThread();
  void StopScrollBarPaging();
  void UpdateScrollBarDrag();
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
static const SceneHandler onBeginScrollBarDrag = &Scene::BeginScrollBarDrag;
static const SceneHandler onPageScrollBarAtTouch = &Scene::PageScrollBarAtTouch;
static const SceneHandler onBeginScrollBarDrag_9 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_8 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_7 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_6 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_5 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_4 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_3 = &Scene::BeginScrollBarDrag;
static const SceneHandler onBeginScrollBarDrag_2 = &Scene::BeginScrollBarDrag;
static const SceneHandler onScrollMenuListUp = &Scene::ScrollMenuListUp;
static const SceneHandler onScrollMenuListDown = &Scene::ScrollMenuListDown;
static const SceneHandler onSelectTouchedThread_20 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_19 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_18 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_17 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_16 = &Scene::SelectTouchedThread;
static const SceneHandler onReleaseScrollUpArrow_2 = &Scene::ReleaseScrollUpArrow;
static const SceneHandler onReleaseScrollUpArrow = &Scene::ReleaseScrollUpArrow;
static const SceneHandler onRepeatBoardScrollUp = &Scene::RepeatBoardScrollUp;
static const SceneHandler onReleaseScrollDownArrow_2 = &Scene::ReleaseScrollDownArrow;
static const SceneHandler onReleaseScrollDownArrow = &Scene::ReleaseScrollDownArrow;
static const SceneHandler onRepeatScrollDown = &Scene::RepeatScrollDown;
static const SceneHandler onStopScrollBarPaging_2 = &Scene::StopScrollBarPaging;
static const SceneHandler onStopScrollBarPaging = &Scene::StopScrollBarPaging;
static const SceneHandler onEndScrollBarDrag = &Scene::EndScrollBarDrag;
static const SceneHandler onUpdateScrollBarDrag = &Scene::UpdateScrollBarDrag;
static const SceneHandler onLeaveMessageBoard = &Scene::LeaveMessageBoard;
static const SceneHandler onPressMessageBoardBack = &Scene::PressMessageBoardBack;
static const SceneHandler onSelectTouchedThread_15 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_14 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_13 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_12 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_11 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_10 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_9 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_8 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_7 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_6 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_5 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_4 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_3 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread_2 = &Scene::SelectTouchedThread;
static const SceneHandler onSelectTouchedThread = &Scene::SelectTouchedThread;
static const SceneHandler onRepeatScrollBarPage = &Scene::RepeatScrollBarPage;
#pragma force_active reset

#pragma define_section TABLE_021e1d2c ".wwdata.021e1d2c" abs32 RW
#pragma section TABLE_021e1d2c begin
extern "C" { const LayoutRecord data_ov009_021e1d2c[] = {
  {0x10, 32, 177, 32, 16, {238, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onPressMessageBoardBack)},
}; }
#pragma section TABLE_021e1d2c end

#pragma define_section TABLE_021e236c ".wwdata.021e236c" abs32 RW
#pragma section TABLE_021e236c begin
extern "C" { const LayoutRecord SetUpMessageBoard_data_021e236c[] = {
  {0x10, 138, 24, 0, 0, {161, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 43, 0, 0, {162, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 62, 0, 0, {163, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 81, 0, 0, {164, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 100, 0, 0, {165, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 119, 0, 0, {166, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 138, 0, 0, {167, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 157, 0, 0, {168, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 176, 0, 0, {169, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 195, 0, 0, {170, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 214, 0, 0, {171, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 233, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 252, 0, 0, {173, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 271, 0, 0, {174, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 290, 0, 0, {175, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 309, 0, 0, {176, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 328, 0, 0, {177, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 347, 0, 0, {178, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 366, 0, 0, {179, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 385, 0, 0, {180, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 24, 0, 0, {33, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 43, 0, 0, {34, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 62, 0, 0, {35, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 81, 0, 0, {36, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 100, 0, 0, {37, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 119, 0, 0, {38, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 138, 0, 0, {39, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 157, 0, 0, {40, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 176, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 195, 0, 0, {42, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 214, 0, 0, {43, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 233, 0, 0, {44, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 252, 0, 0, {45, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 271, 0, 0, {46, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 290, 0, 0, {47, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 309, 0, 0, {48, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 328, 0, 0, {49, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 347, 0, 0, {50, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 366, 0, 0, {51, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 385, 0, 0, {52, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 24, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 43, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 62, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 81, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 100, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 119, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 138, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 157, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 176, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 195, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 214, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 233, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 252, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 271, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 290, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 309, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 328, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 347, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 366, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 385, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 24, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 43, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 62, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 81, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 100, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 119, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 138, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 157, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 176, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 195, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 214, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 233, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 252, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 271, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 290, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 309, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 328, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 347, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 366, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 385, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 24, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_15)},
  {0x10, 122, 43, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_16)},
  {0x10, 122, 62, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_9)},
  {0x10, 122, 81, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_5)},
  {0x10, 122, 100, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_19)},
  {0x10, 122, 119, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_18)},
  {0x10, 122, 138, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_17)},
  {0x10, 122, 157, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_13)},
  {0x10, 122, 176, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_11)},
  {0x10, 122, 195, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_20)},
  {0x10, 122, 214, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_8)},
  {0x10, 122, 233, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_12)},
  {0x10, 122, 252, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_14)},
  {0x10, 122, 271, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_7)},
  {0x10, 122, 290, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_6)},
  {0x10, 122, 309, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread)},
  {0x10, 122, 328, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_10)},
  {0x10, 122, 347, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_4)},
  {0x10, 122, 366, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_2)},
  {0x10, 122, 385, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectTouchedThread_3)},
}; }
#pragma section TABLE_021e236c end

#pragma define_section TABLE_021e206c ".wwdata.021e206c" abs32 RW
#pragma section TABLE_021e206c begin
extern "C" { const LayoutRecord data_ov009_021e206c[] = {
  {0x10, 234, 81, 8, 59, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPageScrollBarAtTouch)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_9)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_8)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_7)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_6)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_5)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_4)},
  {0x10, 234, 25, 8, 4, {200, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_3)},
  {0x10, 234, 41, 8, 4, {204, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onBeginScrollBarDrag_2)},
  {0x10, 234, 16, 8, 8, {206, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onScrollMenuListUp)},
  {0x10, 234, 144, 8, 8, {208, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onScrollMenuListDown)},
}; }
#pragma section TABLE_021e206c end
