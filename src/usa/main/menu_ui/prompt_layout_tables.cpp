/* The layout tables of main whose handlers its static initializer
 * (__sinit_020b71c4) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void ShowHeldSpriteNormal();
  void ShowHeldSpritePressed();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void ChoosePromptPairFirst();
  void ChoosePromptPairSecond();
  void ChoosePromptSingle();
  void ClearPendingBarText();
  void ClosePromptChoiceFirst();
  void ClosePromptChoiceSecond();
  void ClosePromptChoiceThird();
  void ClosePromptPairFirst();
  void ClosePromptPairSecond();
  void ClosePromptSingle();
  void ClosePromptSingleAlt();
  void ConfirmPromptChoiceFirst();
  void ConfirmPromptChoiceSecond();
  void ConfirmPromptChoiceThird();
  void DrawMessageBarText();
  void OpenPromptChoice2Window();
  void OpenPromptChoice3Window();
  void OpenPromptPairWindow();
  void OpenPromptPlainWindow();
  void OpenPromptSingleWindowA();
  void OpenPromptSingleWindowB();
  void PressPromptChoiceFirst();
  void PressPromptChoiceSecond();
  void PressPromptChoiceThird();
  void ScrollMainBg2WithObject();
  void ScrollSubBg1WithObject();
  void ScrollSubBg2WithObject();
  void UpdateMessageBar();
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
static const SceneHandler onUpdateMessageBar = &Scene::UpdateMessageBar;
static const SceneHandler onPressPromptChoiceThird = &Scene::PressPromptChoiceThird;
static const ControlHandler onShowHeldSpritePressed = &Control::ShowHeldSpritePressed;
static const ControlHandler onShowHeldSpritePressed_3 = &Control::ShowHeldSpritePressed;
static const ControlHandler onShowHeldSpriteNormal = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_2 = &Control::ShowHeldSpritePressed;
static const SceneHandler onChoosePromptSingle_2 = &Scene::ChoosePromptSingle;
static const SceneHandler onUpdateMessageBar_3 = &Scene::UpdateMessageBar;
static const ControlHandler onShowHeldSpritePressed_14 = &Control::ShowHeldSpritePressed;
static const ControlHandler onShowHeldSpriteNormal_7 = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_13 = &Control::ShowHeldSpritePressed;
static const SceneHandler onChoosePromptSingle = &Scene::ChoosePromptSingle;
static const ControlHandler onShowHeldSpriteNormal_6 = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_12 = &Control::ShowHeldSpritePressed;
static const SceneHandler onClosePromptPairFirst = &Scene::ClosePromptPairFirst;
static const SceneHandler onClosePromptPairSecond = &Scene::ClosePromptPairSecond;
static const SceneHandler onConfirmPromptChoiceFirst = &Scene::ConfirmPromptChoiceFirst;
static const SceneHandler onConfirmPromptChoiceSecond = &Scene::ConfirmPromptChoiceSecond;
static const SceneHandler onConfirmPromptChoiceThird = &Scene::ConfirmPromptChoiceThird;
static const SceneHandler onClosePromptSingle = &Scene::ClosePromptSingle;
static const SceneHandler onClosePromptChoiceFirst = &Scene::ClosePromptChoiceFirst;
static const SceneHandler onClosePromptChoiceThird = &Scene::ClosePromptChoiceThird;
static const SceneHandler onClearPendingBarText = &Scene::ClearPendingBarText;
static const SceneHandler onClosePromptChoiceSecond = &Scene::ClosePromptChoiceSecond;
static const SceneHandler onOpenPromptPairWindow = &Scene::OpenPromptPairWindow;
static const SceneHandler onChoosePromptPairFirst = &Scene::ChoosePromptPairFirst;
static const SceneHandler onOpenPromptChoice3Window = &Scene::OpenPromptChoice3Window;
static const SceneHandler onOpenPromptSingleWindowA = &Scene::OpenPromptSingleWindowA;
static const ControlHandler onShowHeldSpritePressed_11 = &Control::ShowHeldSpritePressed;
static const SceneHandler onOpenPromptPlainWindow = &Scene::OpenPromptPlainWindow;
static const ControlHandler onShowHeldSpriteNormal_5 = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_10 = &Control::ShowHeldSpritePressed;
static const SceneHandler onOpenPromptSingleWindowB = &Scene::OpenPromptSingleWindowB;
static const SceneHandler onOpenPromptChoice2Window = &Scene::OpenPromptChoice2Window;
static const SceneHandler onScrollSubBg2WithObject = &Scene::ScrollSubBg2WithObject;
static const SceneHandler onDrawMessageBarText_2 = &Scene::DrawMessageBarText;
static const SceneHandler onUpdateMessageBar_2 = &Scene::UpdateMessageBar;
static const SceneHandler onScrollMainBg2WithObject = &Scene::ScrollMainBg2WithObject;
static const SceneHandler onPressPromptChoiceFirst = &Scene::PressPromptChoiceFirst;
static const ControlHandler onShowHeldSpriteNormal_4 = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_9 = &Control::ShowHeldSpritePressed;
static const ControlHandler onShowHeldSpritePressed_8 = &Control::ShowHeldSpritePressed;
static const ControlHandler onShowHeldSpritePressed_7 = &Control::ShowHeldSpritePressed;
static const SceneHandler onChoosePromptPairSecond = &Scene::ChoosePromptPairSecond;
static const ControlHandler onShowHeldSpritePressed_6 = &Control::ShowHeldSpritePressed;
static const SceneHandler onDrawMessageBarText = &Scene::DrawMessageBarText;
static const SceneHandler onScrollSubBg1WithObject = &Scene::ScrollSubBg1WithObject;
static const ControlHandler onShowHeldSpriteNormal_3 = &Control::ShowHeldSpriteNormal;
static const ControlHandler onShowHeldSpritePressed_5 = &Control::ShowHeldSpritePressed;
static const SceneHandler onPressPromptChoiceSecond = &Scene::PressPromptChoiceSecond;
static const ControlHandler onShowHeldSpriteNormal_2 = &Control::ShowHeldSpriteNormal;
static const SceneHandler onClosePromptSingleAlt = &Scene::ClosePromptSingleAlt;
static const ControlHandler onShowHeldSpritePressed_4 = &Control::ShowHeldSpritePressed;
#pragma force_active reset

#pragma define_section TABLE_020c173c ".wwdata.020c173c" abs32 RW
#pragma section TABLE_020c173c begin
extern "C" { const LayoutRecord gPromptButton0Layout[] = {
  {0x10, 156, 108, 18, 8, {15, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_7, 0, onShowHeldSpriteNormal_5, onShowHeldSpritePressed_4, static_cast<ControlHandler>(onChoosePromptPairFirst)},
}; }
#pragma section TABLE_020c173c end

#pragma define_section TABLE_020c177c ".wwdata.020c177c" abs32 RW
#pragma section TABLE_020c177c begin
extern "C" { const LayoutRecord gPromptButton1Layout[] = {
  {0x10, 100, 108, 18, 8, {17, 19, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_11, 0, onShowHeldSpriteNormal, onShowHeldSpritePressed_8, static_cast<ControlHandler>(onChoosePromptPairSecond)},
}; }
#pragma section TABLE_020c177c end

#pragma define_section TABLE_020c17bc ".wwdata.020c17bc" abs32 RW
#pragma section TABLE_020c17bc begin
extern "C" { const LayoutRecord gPromptButton2Layout[] = {
  {0x10, 156, 108, 18, 8, {23, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_5, 0, onShowHeldSpriteNormal_3, onShowHeldSpritePressed_6, static_cast<ControlHandler>(onPressPromptChoiceFirst)},
}; }
#pragma section TABLE_020c17bc end

#pragma define_section TABLE_020c17fc ".wwdata.020c17fc" abs32 RW
#pragma section TABLE_020c17fc begin
extern "C" { const LayoutRecord gPromptButton3Layout[] = {
  {0x10, 100, 108, 18, 8, {25, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_9, 0, onShowHeldSpriteNormal_4, onShowHeldSpritePressed_3, static_cast<ControlHandler>(onPressPromptChoiceSecond)},
}; }
#pragma section TABLE_020c17fc end

#pragma define_section TABLE_020c167c ".wwdata.020c167c" abs32 RW
#pragma section TABLE_020c167c begin
extern "C" { const LayoutRecord gPromptButton4Layout[] = {
  {0x10, 128, 108, 18, 8, {27, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_2, 0, onShowHeldSpriteNormal_2, onShowHeldSpritePressed_10, static_cast<ControlHandler>(onPressPromptChoiceThird)},
}; }
#pragma section TABLE_020c167c end

#pragma define_section TABLE_020c16bc ".wwdata.020c16bc" abs32 RW
#pragma section TABLE_020c16bc begin
extern "C" { const LayoutRecord gPromptButton5Layout[] = {
  {0x10, 128, 108, 24, 8, {21, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_12, 0, onShowHeldSpriteNormal_6, onShowHeldSpritePressed, static_cast<ControlHandler>(onChoosePromptSingle_2)},
}; }
#pragma section TABLE_020c16bc end

#pragma define_section TABLE_020c16fc ".wwdata.020c16fc" abs32 RW
#pragma section TABLE_020c16fc begin
extern "C" { const LayoutRecord gPromptButton6Layout[] = {
  {0x10, 128, 108, 18, 8, {17, 0, 0, 0}, -1, 5, 0, onShowHeldSpritePressed_14, 0, onShowHeldSpriteNormal_7, onShowHeldSpritePressed_13, static_cast<ControlHandler>(onChoosePromptSingle)},
}; }
#pragma section TABLE_020c16fc end
