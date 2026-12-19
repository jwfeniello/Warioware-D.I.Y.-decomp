/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_StartSessionIntro ov024_021ee584_usa_SetSceneMotionTracks
#define PushShownMotionKeyframe target_0200d75c
#define LoadPaletteFromBuffer target_02007b0c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define AddDisplayChild target_02010eb0
#define PushMotionKeyframe target_0200d78c
#define SetSpriteAnimationIndex target_0200aa2c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Before a session (StartPlaySessionIntro): the rocket climbs in from below,
// drawn in two halves, loosePart[1] on the bottom and loosePart[0] on the
// top screen 256 pixels on; it stretches as it comes, then settles. "LIVE"
// is on. The sky starts blue again at height 0.
extern "C" void OrbulonStage_StartSessionIntro(OrbulonStage *stage) {
  stage->loosePart[1].x = 0;
  stage->loosePart[1].y = 0;
  ClearMotion(stage->loosePart[1].motion);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 0, -1, -32, -32, 0);
  PushMotionKeyframe(stage->loosePart[1].motion, 68, 5, 128, 284, 1, MOTION_KEY_SHOWN);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 121, 5, 128, 118, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 129, 5, 128, 94, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 136, 5, 128, 70, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 144, 5, 128, 46, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 151, 5, 128, 22, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 159, 5, 128, -2, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 166, 5, 128, -26, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 174, 5, 128, -50, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 181, 5, 128, -74, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 189, 5, 128, -98, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 196, 5, 128, -122, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 206, 5, 128, -136, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 216, 6, 128, -136, 1);
  PushShownMotionKeyframe(stage->loosePart[1].motion, 226, 7, 128, -136, 1);
  SPRITE_MOTION_ONCE(&stage->loosePart[1]);
  SetControlVisibility(&stage->loosePart[1], 1);
  stage->loosePart[0].x = 0;
  stage->loosePart[0].y = 0;
  ClearMotion(stage->loosePart[0].motion);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 0, -1, -32, -32, 0);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 68, 5, 128, 512, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 121, 5, 128, 374, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 129, 5, 128, 350, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 136, 5, 128, 326, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 144, 5, 128, 302, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 151, 5, 128, 278, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 159, 5, 128, 254, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 166, 5, 128, 230, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 174, 5, 128, 206, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 181, 5, 128, 182, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 189, 5, 128, 158, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 196, 5, 128, 134, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 206, 5, 128, 120, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 216, 6, 128, 120, 1);
  PushShownMotionKeyframe(stage->loosePart[0].motion, 226, 7, 128, 120, 1);
  SPRITE_MOTION_ONCE(&stage->loosePart[0]);
  SetControlVisibility(&stage->loosePart[0], 1);
  SetSpriteAnimationIndex(stage->live.image, ORBULON_SUB_LIVE);
  stage->live.target = SPRITE_TOP_SCREEN;
  stage->live.x = 42;
  stage->live.y = 22;
  SetControlVisibility(&stage->live, 1);
  for (int i = 0; i < 2; ++i) {
    AddDisplayChild(&stage->play.list262C, &stage->loosePart[i]);
  }
  AddDisplayChild(&stage->play.list262C, &stage->live);
  StopSoundEffect(stage->play.music, 16);
  PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_SESSION);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gOrbulonBgPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gOrbulonBgPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
  stage->sky = ORBULON_SKY_BLUE;
  stage->skyScroll = 0;
  stage->skyScrollFrom = 0;
  stage->skyScrollTo = 0;
  PlaySoundEffect(stage->sound, ORBULON_SOUND_SESSION);
  SetTrackTempoAndPitch(stage, stage->sound);
}
