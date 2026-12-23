/* The layout tables of overlay 27 whose handlers its static initializer
 * (__sinit_ov027_021e1bf4) fills in: each record places one sprite and names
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
  void ArrangeRecordDjPadBank();
  void ChangeRecordDjPadBank();
  void DragPlaybackPitchSlider();
  void DragRecordDjEffectKnob();
  void DragRecordDjVolumeKnob();
  void ExitRecordDj();
  void GrabRecordDjEffectKnob();
  void GrabRecordDjPitchKnob();
  void GrabRecordDjVolumeKnob();
  void PlayRecordDjPad();
  void PressRecordDjDisc();
  void PressRecordDjExitButton();
  void PressRecordDjPauseButton();
  void PressRecordDjPlayButton();
  void PressRecordDjStopButton();
  void ReleaseRecordDjDisc();
  void ReleaseRecordDjEffectKnob();
  void ReleaseRecordDjPitchKnob();
  void ReleaseRecordDjVolumeKnob();
  void ResetRecordDjDiscLabel();
  void ScratchRecordDjDisc();
  void SelectRecordDjEffect();
  void SelectRecordDjPattern();
  void ToggleRecordDjLoop();
  void ToggleRecordDjTrack();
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
static const SceneHandler onSelectRecordDjPattern_3 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_4 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_5 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_2 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_24 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_23 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_22 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_21 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_20 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_19 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_18 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_17 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_16 = &Scene::SelectRecordDjPattern;
static const SceneHandler onPressRecordDjPauseButton = &Scene::PressRecordDjPauseButton;
static const SceneHandler onToggleRecordDjTrack_5 = &Scene::ToggleRecordDjTrack;
static const SceneHandler onToggleRecordDjTrack_4 = &Scene::ToggleRecordDjTrack;
static const SceneHandler onToggleRecordDjTrack_3 = &Scene::ToggleRecordDjTrack;
static const SceneHandler onToggleRecordDjTrack_2 = &Scene::ToggleRecordDjTrack;
static const SceneHandler onSelectRecordDjPattern_15 = &Scene::SelectRecordDjPattern;
static const SceneHandler onScratchRecordDjDisc = &Scene::ScratchRecordDjDisc;
static const SceneHandler onSelectRecordDjPattern_14 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjEffect_4 = &Scene::SelectRecordDjEffect;
static const SceneHandler onSelectRecordDjEffect_3 = &Scene::SelectRecordDjEffect;
static const SceneHandler onSelectRecordDjEffect_2 = &Scene::SelectRecordDjEffect;
static const SceneHandler onSelectRecordDjEffect = &Scene::SelectRecordDjEffect;
static const SceneHandler onSelectRecordDjPattern_13 = &Scene::SelectRecordDjPattern;
static const SceneHandler onPressRecordDjExitButton = &Scene::PressRecordDjExitButton;
static const SceneHandler onPressRecordDjStopButton = &Scene::PressRecordDjStopButton;
static const SceneHandler onPlayRecordDjPad_4 = &Scene::PlayRecordDjPad;
static const SceneHandler onToggleRecordDjLoop = &Scene::ToggleRecordDjLoop;
static const SceneHandler onSelectRecordDjPattern_12 = &Scene::SelectRecordDjPattern;
static const SceneHandler onGrabRecordDjPitchKnob = &Scene::GrabRecordDjPitchKnob;
static const SceneHandler onSelectRecordDjPattern_11 = &Scene::SelectRecordDjPattern;
static const SceneHandler onReleaseRecordDjVolumeKnob = &Scene::ReleaseRecordDjVolumeKnob;
static const SceneHandler onDragRecordDjVolumeKnob = &Scene::DragRecordDjVolumeKnob;
static const SceneHandler onSelectRecordDjPattern_10 = &Scene::SelectRecordDjPattern;
static const SceneHandler onDragPlaybackPitchSlider = &Scene::DragPlaybackPitchSlider;
static const SceneHandler onArrangeRecordDjPadBank = &Scene::ArrangeRecordDjPadBank;
static const SceneHandler onDragRecordDjEffectKnob = &Scene::DragRecordDjEffectKnob;
static const SceneHandler onPlayRecordDjPad_3 = &Scene::PlayRecordDjPad;
static const SceneHandler onPressRecordDjPlayButton_3 = &Scene::PressRecordDjPlayButton;
static const SceneHandler onPressRecordDjPlayButton_2 = &Scene::PressRecordDjPlayButton;
static const SceneHandler onToggleRecordDjTrack = &Scene::ToggleRecordDjTrack;
static const SceneHandler onGrabRecordDjEffectKnob = &Scene::GrabRecordDjEffectKnob;
static const SceneHandler onExitRecordDj = &Scene::ExitRecordDj;
static const SceneHandler onResetRecordDjDiscLabel = &Scene::ResetRecordDjDiscLabel;
static const SceneHandler onPlayRecordDjPad_2 = &Scene::PlayRecordDjPad;
static const SceneHandler onChangeRecordDjPadBank_2 = &Scene::ChangeRecordDjPadBank;
static const SceneHandler onGrabRecordDjVolumeKnob = &Scene::GrabRecordDjVolumeKnob;
static const SceneHandler onSelectRecordDjPattern_9 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_8 = &Scene::SelectRecordDjPattern;
static const SceneHandler onSelectRecordDjPattern_7 = &Scene::SelectRecordDjPattern;
static const SceneHandler onReleaseRecordDjEffectKnob = &Scene::ReleaseRecordDjEffectKnob;
static const SceneHandler onSelectRecordDjPattern_6 = &Scene::SelectRecordDjPattern;
static const SceneHandler onReleaseRecordDjPitchKnob = &Scene::ReleaseRecordDjPitchKnob;
static const SceneHandler onPressRecordDjDisc = &Scene::PressRecordDjDisc;
static const SceneHandler onReleaseRecordDjDisc = &Scene::ReleaseRecordDjDisc;
static const SceneHandler onPressRecordDjPlayButton = &Scene::PressRecordDjPlayButton;
static const SceneHandler onPlayRecordDjPad = &Scene::PlayRecordDjPad;
static const SceneHandler onChangeRecordDjPadBank = &Scene::ChangeRecordDjPadBank;
#pragma force_active reset

#pragma define_section TABLE_021e23a8 ".wwdata.021e23a8" abs32 RW
#pragma section TABLE_021e23a8 begin
extern "C" { const LayoutRecord gRecordDjExitLayout[] = {
  {0x10, 32, 179, 24, 8, {8, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(onPressRecordDjExitButton)},
}; }
#pragma section TABLE_021e23a8 end

#pragma define_section TABLE_021e3368 ".wwdata.021e3368" abs32 RW
#pragma section TABLE_021e3368 begin
extern "C" { const LayoutRecord gRecordDjControlLayout[] = {
  {0x10, 40, 144, 10, 10, {10, 16, 10, 0}, -1, 26, 0, static_cast<ControlHandler>(onPressRecordDjPlayButton)},
  {0x10, 23, 144, 10, 10, {13, 0, 0, 0}, -1, 27, 0, static_cast<ControlHandler>(onPressRecordDjStopButton)},
  {0x10, 31, 91, 0, 0, {169, 0, 0, 0}, -1, -1, 0},
  {0x10, 32, 92, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
  {0x10, 96, 92, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
  {0x10, 32, 92, 26, 26, {168, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPressRecordDjDisc)},
  {0x10, 72, 100, 12, 16, {186, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjLoop)},
  {0x10, 238, 108, 10, 10, {271, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onGrabRecordDjVolumeKnob)},
  {0x10, 128, 108, 10, 10, {273, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onGrabRecordDjPitchKnob)},
  {0x10, 92, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 95, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 101, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 104, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 107, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 110, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 116, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 119, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 125, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 93, 10, 10, {280, 0, 0, 0}, -1, -1, 0},
  {0x10, 131, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 134, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 137, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 140, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 143, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 149, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 152, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 155, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 161, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 164, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e3368 end

#pragma define_section TABLE_021e2d68 ".wwdata.021e2d68" abs32 RW
#pragma section TABLE_021e2d68 begin
extern "C" { const LayoutRecord gRecordDjPatternLayout[] = {
  {0x10, 18, 20, 8, 8, {48, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_12)},
  {0x10, 38, 20, 8, 8, {51, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_9)},
  {0x10, 58, 20, 8, 8, {54, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_7)},
  {0x10, 78, 20, 8, 8, {57, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_4)},
  {0x10, 98, 20, 8, 8, {60, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_11)},
  {0x10, 118, 20, 8, 8, {63, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_8)},
  {0x10, 138, 20, 8, 8, {66, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_5)},
  {0x10, 158, 20, 8, 8, {69, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_6)},
  {0x10, 178, 20, 8, 8, {72, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern)},
  {0x10, 198, 20, 8, 8, {75, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_3)},
  {0x10, 218, 20, 8, 8, {78, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_13)},
  {0x10, 238, 20, 8, 8, {81, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_14)},
  {0x10, 18, 44, 8, 8, {84, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_2)},
  {0x10, 38, 44, 8, 8, {87, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_10)},
  {0x10, 58, 44, 8, 8, {90, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_15)},
  {0x10, 78, 44, 8, 8, {93, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_24)},
  {0x10, 98, 44, 8, 8, {96, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_23)},
  {0x10, 118, 44, 8, 8, {99, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_22)},
  {0x10, 138, 44, 8, 8, {102, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_21)},
  {0x10, 158, 44, 8, 8, {105, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_20)},
  {0x10, 178, 44, 8, 8, {108, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_19)},
  {0x10, 198, 44, 8, 8, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_18)},
  {0x10, 218, 44, 8, 8, {114, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_17)},
  {0x10, 238, 44, 8, 8, {117, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjPattern_16)},
}; }
#pragma section TABLE_021e2d68 end

#pragma define_section TABLE_021e26e8 ".wwdata.021e26e8" abs32 RW
#pragma section TABLE_021e26e8 begin
extern "C" { const LayoutRecord gRecordDjTrackLayout[] = {
  {0x10, 80, 74, 24, 10, {171, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjTrack_5)},
  {0x10, 118, 74, 24, 10, {174, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjTrack_4)},
  {0x10, 156, 74, 24, 10, {177, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjTrack_3)},
  {0x10, 194, 74, 24, 10, {180, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjTrack_2)},
  {0x10, 232, 74, 24, 10, {183, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onToggleRecordDjTrack)},
}; }
#pragma section TABLE_021e26e8 end

#pragma define_section TABLE_021e2828 ".wwdata.021e2828" abs32 RW
#pragma section TABLE_021e2828 begin
extern "C" { const LayoutRecord gRecordDjEffectLayout[] = {
  {0x10, 79, 142, 12, 6, {275, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onGrabRecordDjEffectKnob)},
  {0x10, 114, 147, 12, 14, {189, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjEffect_4)},
  {0x10, 138, 147, 12, 14, {192, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjEffect_3)},
  {0x10, 114, 171, 12, 14, {195, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjEffect_2)},
  {0x10, 138, 171, 12, 14, {198, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectRecordDjEffect)},
}; }
#pragma section TABLE_021e2828 end

#pragma define_section TABLE_021e2968 ".wwdata.021e2968" abs32 RW
#pragma section TABLE_021e2968 begin
extern "C" { const LayoutRecord gRecordDjPadLayout[] = {
  {0x10, 192, 144, 10, 10, {252, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPlayRecordDjPad_2)},
  {0x10, 177, 159, 10, 10, {254, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPlayRecordDjPad_3)},
  {0x10, 207, 159, 10, 10, {258, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPlayRecordDjPad)},
  {0x10, 192, 174, 10, 10, {256, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onPlayRecordDjPad_4)},
  {0x10, 192, 144, 0, 0, {212, 0, 0, 0}, -1, -1, 0},
  {0x10, 177, 159, 0, 0, {214, 0, 0, 0}, -1, -1, 0},
  {0x10, 207, 159, 0, 0, {218, 0, 0, 0}, -1, -1, 0},
  {0x10, 192, 174, 0, 0, {216, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 138, 8, 6, {264, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onChangeRecordDjPadBank)},
  {0x10, 230, 181, 8, 6, {266, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onChangeRecordDjPadBank_2)},
  {0x10, 230, 160, 0, 0, {207, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 136, 0, 0, {208, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 112, 0, 0, {209, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 208, 0, 0, {210, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 184, 0, 0, {211, 0, 0, 0}, -1, -1, 0},
  {0x10, 246, 142, 0, 0, {268, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e2968 end
