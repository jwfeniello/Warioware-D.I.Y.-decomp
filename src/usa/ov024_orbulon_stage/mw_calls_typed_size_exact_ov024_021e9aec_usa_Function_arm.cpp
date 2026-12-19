/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_IsIntroDone ov024_021e9aec_usa_Function
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIfChanged target_0200aa6c
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define PushShownMotionKeyframe target_0200d75c
#define PushMotionKeyframe target_0200d78c
#define PushAnimationKeyframe target_0200d7bc
#define PlaySoundIfEnabled target_02005b84
#define QueueObjCharData target_0200b1c0
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define FillTileRect_02008ec0 target_02008ec0
#define GetMessageString target_0200c3cc
#define BuildTextGlyphs target_020123a0
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
#define SetOrbulonDemoMainBg1 target_021ef3c0
#define SetOrbulonDemoMainBg2 target_021ef4d0
#define SetOrbulonDemoSubBg1 target_021ef448
#define SetOrbulonDemoSubBg2 target_021ef564
#define gMessageBank target_021a2760
#define gSubBg1 target_021a0b34
#define gOamSystem target_021a0b70
#define gPalettes target_021a0a6c
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
void SetControlVisibility(void *, int);
void ClearMotion(void *);
void PushShownMotionKeyframe(void *, int frame, int animation, int x, int y, int curve);
void PushMotionKeyframe(void *, int frame, int animation, int x, int y, int curve, int flags);
void PushAnimationKeyframe(void *, int frame, int animation, int x, int y, int curve, int flags,
                           int sound);
void PlaySoundEffect(void *, int);
void PlaySoundIfEnabled(void *, int);
void QueueObjCharData(void *, int engine, void *, int, int);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(void *, const void *, int);
void CopyTilemapRectangle(void *, int x, int y, int width, int height, void *source, int sourceX,
                          int sourceY);
void FillTileRect_02008ec0(void *, int x, int y, int width, int height, int cell);
void SetSpriteAnimationIfChanged(void *, int);
const char *GetMessageString(void *, int id);
void BuildTextGlyphs(void *, unsigned int, int, int, int, int, int, int, int, const char *text, int,
                     void *font, int, int, int);
void SetOrbulonMainBg1(OrbulonStage *, int picture);
void SetOrbulonMainBg2(OrbulonStage *, int picture);
void SetOrbulonSubBg1(OrbulonStage *, int picture);
void SetOrbulonSubBg2(OrbulonStage *, int picture);
void ScrollOrbulonSky(OrbulonStage *, int scroll);
void SetOrbulonDemoMainBg1(OrbulonStage *, int picture);
void SetOrbulonDemoMainBg2(OrbulonStage *, int picture);
void SetOrbulonDemoSubBg1(OrbulonStage *, int picture);
void SetOrbulonDemoSubBg2(OrbulonStage *, int picture);
extern MessageBank gMessageBank;
}

#define SHOW(sprite, v) SetControlVisibility(&stage->sprite, (v))
// The sprite follows its keyframes from here on: positions on the screen,
// times in frames from now.
#define START_MOTION(sprite) \
  (stage->sprite.x = 0, stage->sprite.y = 0, ClearMotion(stage->sprite.motion))
#define KEY(sprite, frame, animation, x, y, curve) \
  PushShownMotionKeyframe(stage->sprite.motion, frame, animation, x, y, curve)
#define KEY_FLAGS(sprite, frame, animation, x, y, curve, flags) \
  PushMotionKeyframe(stage->sprite.motion, frame, animation, x, y, curve, flags)
#define KEY_SOUND(sprite, frame, animation, x, y, curve, flags, sound) \
  PushAnimationKeyframe(stage->sprite.motion, frame, animation, x, y, curve, flags, sound)

// Every frame of the broadcast, at one tick a frame. The logo of "Diamond
// News" slides in (until tick 10) and out to the right (111-120).
// Then the dog reporter speaks beside the launch pad, with the countdown in
// the subtitles. Above, on the top screen, Orbulon's ship flies in; a
// lightning from the cloud strikes it (tick 441), and Orbulon pops out and
// falls onto the rocket on the bottom screen (until 541). From 601 on his
// face on the rocket's nose, from 721 "Blastoff!" and the lift-off, from
// 841 the flight with its smoke, as at the start of every session. True
// when the session can start (1080).
extern "C" int OrbulonStage_IsIntroDone(OrbulonStage *stage, int time) {
  int ticks = STAGE_TICKS(time);

  switch (stage->introPhase) {
  case ORBULON_INTRO_LOGO:
    if (ticks > 120) {
      stage->introPhase = ORBULON_INTRO_PAD;
      STAGE_TOP.scroll[1][SCROLL_Y] = 0;
      STAGE_TOP.scroll[1][SCROLL_X] = 0;
      SHOW(demoLive, 1);
      START_MOTION(reporter);
      KEY(reporter, 0, -1, -128, -128, MOTION_CURVE_HOLD);
      KEY(reporter, 29, -1, -128, -128, MOTION_CURVE_HOLD);
      KEY(reporter, 30, ORBULON_DEMO_REPORTER, 396, 90, MOTION_CURVE_EASE_OUT);
      KEY(reporter, 45, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_EASE_OUT);
      KEY(reporter, 90, ORBULON_DEMO_REPORTER_TALKS, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 270, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 300, ORBULON_DEMO_REPORTER_MOUTH, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 310, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 360, ORBULON_DEMO_REPORTER_MOUTH, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 370, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 420, ORBULON_DEMO_REPORTER_MOUTH, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 430, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->reporter);
      SHOW(reporter, 1);
      START_MOTION(subtitleBand);
      KEY(subtitleBand, 0, ORBULON_DEMO_BAND, 128, 160, MOTION_CURVE_LINEAR);
      KEY(subtitleBand, 10, ORBULON_DEMO_BAND, 128, 96, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->subtitleBand);
      SHOW(subtitleBand, 1);
      START_MOTION(demoRocket[0]);
      KEY(demoRocket[0], 0, ORBULON_DEMO_ROCKET, 75, 80, MOTION_CURVE_HOLD);
      KEY(demoRocket[0], 420, ORBULON_DEMO_ROCKET_HIT, 75, 80, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->demoRocket[0]);
      SHOW(demoRocket[0], 1);
      START_MOTION(oinker);
      KEY(oinker, 210, ORBULON_DEMO_OINKER, -16, 148, MOTION_CURVE_LINEAR);
      KEY(oinker, 320, ORBULON_DEMO_OINKER_STRUCK, 75, 148, MOTION_CURVE_LINEAR);
      KEY(oinker, 360, ORBULON_DEMO_OINKER_STILL, 75, 148, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->oinker);
      SHOW(oinker, 1);
      START_MOTION(demoOrbulon[1]);
      KEY(demoOrbulon[1], 0, ORBULON_DEMO_ORBULON, -32, -32, MOTION_CURVE_HOLD);
      KEY(demoOrbulon[1], 354, ORBULON_DEMO_ORBULON, -32, -32, MOTION_CURVE_HOLD);
      KEY_SOUND(demoOrbulon[1], 355, ORBULON_DEMO_ORBULON, 75, 118, MOTION_CURVE_EASE_OUT,
                MOTION_KEY_SHOWN, ORBULON_SOUND_ORBULON_POPS_OUT);
      KEY(demoOrbulon[1], 360, ORBULON_DEMO_ORBULON, 75, 118, MOTION_CURVE_EASE_OUT);
      KEY(demoOrbulon[1], 365, ORBULON_DEMO_ORBULON, 75, 95, MOTION_CURVE_EASE_OUT);
      KEY_SOUND(demoOrbulon[1], 400, ORBULON_DEMO_ORBULON, 75, 95, MOTION_CURVE_EASE_IN,
                MOTION_KEY_SHOWN, ORBULON_SOUND_ORBULON_FALLS);
      KEY(demoOrbulon[1], 420, ORBULON_DEMO_ORBULON, 75, 286, MOTION_CURVE_EASE_IN);
      KEY_SOUND(demoOrbulon[1], 421, -1, -32, -32, MOTION_CURVE_EASE_IN,
                MOTION_KEY_SHOWN, ORBULON_SOUND_ORBULON_LANDS);
      SPRITE_MOTION_ONCE(&stage->demoOrbulon[1]);
      SHOW(demoOrbulon[1], 1);
      START_MOTION(demoOrbulon[0]);
      KEY(demoOrbulon[0], 0, ORBULON_DEMO_ORBULON, -32, -288, MOTION_CURVE_HOLD);
      KEY(demoOrbulon[0], 354, ORBULON_DEMO_ORBULON, -32, -288, MOTION_CURVE_HOLD);
      KEY(demoOrbulon[0], 355, ORBULON_DEMO_ORBULON, 75, -138, MOTION_CURVE_EASE_OUT);
      KEY(demoOrbulon[0], 360, ORBULON_DEMO_ORBULON, 75, -138, MOTION_CURVE_EASE_OUT);
      KEY(demoOrbulon[0], 365, ORBULON_DEMO_ORBULON, 75, -161, MOTION_CURVE_EASE_OUT);
      KEY(demoOrbulon[0], 400, ORBULON_DEMO_ORBULON, 75, -161, MOTION_CURVE_EASE_IN);
      KEY(demoOrbulon[0], 420, ORBULON_DEMO_ORBULON, 75, 30, MOTION_CURVE_EASE_IN);
      KEY(demoOrbulon[0], 421, -1, -32, -32, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->demoOrbulon[0]);
      SHOW(demoOrbulon[0], 1);
    }
    break;
  case ORBULON_INTRO_PAD:
    if (ticks > 600) {
      stage->introPhase = ORBULON_INTRO_FACE;
      SHOW(demoLive, 0);
      SHOW(demoCloud, 0);
      SHOW(reporter, 0);
      SHOW(subtitleBand, 0);
      SHOW(demoRocket[0], 0);
      SHOW(demoRocket[1], 0);
      SHOW(oinker, 0);
      SHOW(demoSmoke, 0);
      for (int i = 0; i < 2; i++)
        SHOW(demoOrbulon[i], 0);
      SHOW(subtitle, 0);
    }
    break;
  case ORBULON_INTRO_FACE:
    if (ticks > 720) {
      stage->introPhase = ORBULON_INTRO_LIFTOFF;
      SHOW(demoLive, 1);
      START_MOTION(reporter);
      KEY(reporter, 0, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 5, ORBULON_DEMO_REPORTER_MOUTH, 185, 90, MOTION_CURVE_HOLD);
      KEY(reporter, 20, ORBULON_DEMO_REPORTER, 185, 90, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->reporter);
      SHOW(reporter, 1);
      START_MOTION(demoRocket[0]);
      KEY(demoRocket[0], 0, ORBULON_DEMO_ROCKET_MANNED, 75, 80, MOTION_CURVE_HOLD);
      KEY_SOUND(demoRocket[0], 60, ORBULON_DEMO_ROCKET_MANNED, 75, 80, MOTION_CURVE_LINEAR,
                MOTION_KEY_SHOWN, ORBULON_SOUND_LIFTOFF);
      KEY(demoRocket[0], 120, ORBULON_DEMO_ROCKET_MANNED, 75, -40, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->demoRocket[0]);
      SHOW(demoRocket[0], 1);
      START_MOTION(demoRocket[1]);
      KEY(demoRocket[1], 0, ORBULON_DEMO_ROCKET_MANNED, 75, 336, MOTION_CURVE_HOLD);
      KEY(demoRocket[1], 60, ORBULON_DEMO_ROCKET_MANNED, 75, 336, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 120, ORBULON_DEMO_ROCKET_MANNED, 75, 216, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->demoRocket[1]);
      SHOW(demoRocket[1], 1);
      START_MOTION(liftoff);
      KEY(liftoff, 0, ORBULON_DEMO_LIFTOFF, 75, 178, MOTION_CURVE_HOLD);
      KEY(liftoff, 60, ORBULON_DEMO_LIFTOFF, 75, 178, MOTION_CURVE_LINEAR);
      KEY(liftoff, 120, ORBULON_DEMO_LIFTOFF, 75, 58, MOTION_CURVE_HOLD);
      SPRITE_MOTION_ONCE(&stage->liftoff);
      SHOW(liftoff, 1);
      SHOW(subtitleBand, 1);
    }
    break;
  case ORBULON_INTRO_LIFTOFF:
    if (ticks > 840) {
      START_MOTION(demoRocket[0]);
      KEY(demoRocket[0], 0, -1, -32, -32, MOTION_CURVE_HOLD);
      KEY_FLAGS(demoRocket[0], 68, ORBULON_DEMO_ROCKET_STRETCHED, 128, 284, MOTION_CURVE_LINEAR,
                MOTION_KEY_SHOWN);
      KEY(demoRocket[0], 121, ORBULON_DEMO_ROCKET_STRETCHED, 128, 118, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 129, ORBULON_DEMO_ROCKET_STRETCHED, 128, 94, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 136, ORBULON_DEMO_ROCKET_STRETCHED, 128, 70, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 144, ORBULON_DEMO_ROCKET_STRETCHED, 128, 46, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 151, ORBULON_DEMO_ROCKET_STRETCHED, 128, 22, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 159, ORBULON_DEMO_ROCKET_STRETCHED, 128, -2, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 166, ORBULON_DEMO_ROCKET_STRETCHED, 128, -26, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 174, ORBULON_DEMO_ROCKET_STRETCHED, 128, -50, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 181, ORBULON_DEMO_ROCKET_STRETCHED, 128, -74, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 189, ORBULON_DEMO_ROCKET_STRETCHED, 128, -98, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 196, ORBULON_DEMO_ROCKET_STRETCHED, 128, -122, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 206, ORBULON_DEMO_ROCKET_STRETCHED, 128, -142, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 216, ORBULON_DEMO_ROCKET_SETTLES, 128, -142, MOTION_CURVE_LINEAR);
      KEY(demoRocket[0], 226, ORBULON_DEMO_ROCKET_STANDS, 128, -142, MOTION_CURVE_LINEAR);
      SPRITE_MOTION_ONCE(&stage->demoRocket[0]);
      SHOW(demoRocket[0], 1);
      START_MOTION(demoRocket[1]);
      KEY(demoRocket[1], 0, -1, -32, -32, MOTION_CURVE_HOLD);
      KEY(demoRocket[1], 68, ORBULON_DEMO_ROCKET_STRETCHED, 128, 540, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 121, ORBULON_DEMO_ROCKET_STRETCHED, 128, 374, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 129, ORBULON_DEMO_ROCKET_STRETCHED, 128, 350, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 136, ORBULON_DEMO_ROCKET_STRETCHED, 128, 326, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 144, ORBULON_DEMO_ROCKET_STRETCHED, 128, 302, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 151, ORBULON_DEMO_ROCKET_STRETCHED, 128, 278, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 159, ORBULON_DEMO_ROCKET_STRETCHED, 128, 254, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 166, ORBULON_DEMO_ROCKET_STRETCHED, 128, 230, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 174, ORBULON_DEMO_ROCKET_STRETCHED, 128, 206, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 181, ORBULON_DEMO_ROCKET_STRETCHED, 128, 182, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 189, ORBULON_DEMO_ROCKET_STRETCHED, 128, 158, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 196, ORBULON_DEMO_ROCKET_STRETCHED, 128, 134, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 206, ORBULON_DEMO_ROCKET_STRETCHED, 128, 114, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 216, ORBULON_DEMO_ROCKET_SETTLES, 128, 114, MOTION_CURVE_LINEAR);
      KEY(demoRocket[1], 226, ORBULON_DEMO_ROCKET_STANDS, 128, 114, MOTION_CURVE_LINEAR);
      SPRITE_MOTION_ONCE(&stage->demoRocket[1]);
      SHOW(demoRocket[1], 1);
      stage->introPhase = ORBULON_INTRO_FLIGHT;
      SHOW(demoCloud, 0);
      SHOW(reporter, 0);
      SHOW(subtitleBand, 0);
      SHOW(liftoff, 0);
      PlaySoundEffect(stage->sound, ORBULON_SOUND_SESSION);
      PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_SESSION);
    }
    break;
  case ORBULON_INTRO_FLIGHT: {
    short rocketY = (short)(stage->demoRocket[0].y + WIDGET_MOTION(&stage->demoRocket[0])->y);
    if (rocketY < -64) {
      if (stage->tilesLoaded == 0) {
        QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gOrbulonMainSpriteTiles, 0, 0);
        stage->tilesLoaded = 1;
      } else if (stage->paletteLoaded == 0) {
        int index = GetPaletteIndexForTarget(TARGET_MAIN_OBJ);
        LoadPaletteFromBuffer(&gPalettes[index],
                        gOrbulonSpritePalettes[stage->sky], 0);
        stage->paletteLoaded = 1;
      }
    }
    break;
  }
  }

  switch (stage->introPhase) {
  case ORBULON_INTRO_LOGO:
    if (ticks <= 10) {
      int x = (10 - ticks) * (ORBULON_PIXELS(192) / 10);
      stage->logoX = x;
      int pixels = x >> 12;
      int tiles = pixels / 8;
      CopyTilemapRectangle(&gSubBg1, 0, 0, 32, 24 - tiles, &stage->logoScreen, 0,
                           tiles);
      STAGE_TOP.scroll[1][SCROLL_Y] = pixels % 8;
      STAGE_TOP.scroll[1][SCROLL_X] = 0;
    } else if (ticks <= 110) {
      STAGE_TOP.scroll[1][SCROLL_Y] = 0;
      STAGE_TOP.scroll[1][SCROLL_X] = 0;
    } else if (ticks <= 120) {
      int x = (ticks - 110) * (ORBULON_PIXELS(256) / 10);
      stage->logoX = x;
      int pixels = stage->logoX >> 12;
      const int tiles = pixels / 8;
      BgLayer *const layer = &gSubBg1;
      FillTileRect_02008ec0(layer, 0, 0, tiles, 24, 0);
      CopyTilemapRectangle(layer, tiles, 0, 32 - tiles, 24, &stage->logoScreen, 0,
                      0);
      STAGE_TOP.scroll[1][SCROLL_Y] = 0;
      STAGE_TOP.scroll[1][SCROLL_X] = (-pixels) % 8;
    }
    break;
  case ORBULON_INTRO_PAD:
    if (ticks >= 441 && stage->lightningPlayed == 0) {
      PlaySoundEffect(stage->sound, ORBULON_SOUND_LIGHTNING);
      stage->lightningPlayed = 1;
    }
    if (ticks >= 451)
      SetSpriteAnimationIfChanged(stage->demoCloud.image, ORBULON_DEMO_CLOUD_DONE);
    else if (ticks >= 391)
      SetSpriteAnimationIfChanged(stage->demoCloud.image, ORBULON_DEMO_CLOUD_LIGHTNING);
    if (ticks >= 461) {
      SHOW(demoSmoke, 1);
      SetSpriteAnimationIfChanged(stage->demoSmoke.image, ORBULON_DEMO_SMOKE);
    }
    if (ticks >= 551) {
      SHOW(demoPuff, 1);
      SetSpriteAnimationIfChanged(stage->demoPuff.image, ORBULON_DEMO_PUFF);
    }
    break;
  case ORBULON_INTRO_FACE:
    if (stage->faceSoundPlayed == 0 && ticks >= 610) {
      PlaySoundEffect(stage->sound, ORBULON_SOUND_FACE);
      stage->faceSoundPlayed = 1;
    }
    if (stage->faceSound2Played == 0 && ticks >= 675) {
      PlaySoundEffect(stage->sound, ORBULON_SOUND_FACE);
      stage->faceSound2Played = 1;
    }
    break;
  case ORBULON_INTRO_LIFTOFF:
    break;
  case ORBULON_INTRO_FLIGHT:
    break;
  }

  // The subtitles; each is hidden for the tick before the next one.
  int newSubtitle = 0;
  int message = ORBULON_SUBTITLE(0);
  switch (stage->subtitleStep) {
  case 0:
    SHOW(subtitle, 0);
    if (ticks > 210) {
      newSubtitle = 1;
      stage->subtitleStep = 1;
    }
    break;
  case 1:
    if (ticks == 240)
      SHOW(subtitle, 0);
    else
      SHOW(subtitle, 1);
    if (ticks > 240) {
      newSubtitle = 1;
      stage->subtitleStep = 2;
      message = ORBULON_SUBTITLE(1);
    }
    break;
  case 2:
    if (ticks == 300)
      SHOW(subtitle, 0);
    else
      SHOW(subtitle, 1);
    if (ticks > 300) {
      stage->subtitleStep = 3;
      newSubtitle = 1;
      message = ORBULON_SUBTITLE(2);
    }
    break;
  case 3:
    if (ticks == 390)
      SHOW(subtitle, 0);
    else
      SHOW(subtitle, 1);
    if (ticks > 390)
      stage->subtitleStep = 4;
    break;
  case 4:
    SHOW(subtitle, 0);
    if (ticks > 420) {
      stage->subtitleStep = 5;
      newSubtitle = 1;
      message = ORBULON_SUBTITLE(3);
    }
    break;
  case 5:
    if (ticks == 420)
      SHOW(subtitle, 0);
    else
      SHOW(subtitle, 1);
    if (ticks > 480) {
      stage->subtitleStep = 6;
      newSubtitle = 1;
      message = ORBULON_SUBTITLE(4);
    }
    break;
  case 6:
    if (ticks == 540)
      SHOW(subtitle, 0);
    else
      SHOW(subtitle, 1);
    if (ticks > 540) {
      stage->subtitleStep = 7;
      newSubtitle = 1;
      message = ORBULON_SUBTITLE(5);
    }
    break;
  case 7:
    SHOW(subtitle, 1);
    if (ticks > 600)
      stage->subtitleStep = 8;
    break;
  case 8:
    SHOW(subtitle, 0);
    if (ticks > 720) {
      stage->subtitleStep = 9;
      newSubtitle = 1;
      message = ORBULON_SUBTITLE(6);
    }
    break;
  case 9:
    SHOW(subtitle, 1);
    if (ticks > 780)
      stage->subtitleStep = 10;
    break;
  case 10:
    SHOW(subtitle, 0);
    break;
  }

  if (newSubtitle) {
    const char *text = GetMessageString(&gMessageBank, message);
    BuildTextGlyphs(&stage->subtitle, stage->demoSprites.cells, 0, 32, 5, 0, 16,
                    32, 32, text, 0, stage->play.fontLarge, 12, 2, 1);
    SHOW(subtitle, 1);
  }

  if (stage->introPhase == ORBULON_INTRO_FLIGHT) {
    int flightTicks = ticks - 840;
    for (int i = 0; i < ORBULON_SESSION_STEPS; i++) {
      if (flightTicks <= gOrbulonSessionScenery[i].end) {
        SetOrbulonMainBg1(stage, gOrbulonSessionScenery[i].mainBg1);
        SetOrbulonMainBg2(stage, gOrbulonSessionScenery[i].mainBg2);
        SetOrbulonSubBg1(stage, gOrbulonSessionScenery[i].subBg1);
        SetOrbulonSubBg2(stage, gOrbulonSessionScenery[i].subBg2);
        ScrollOrbulonSky(stage, 1);
        break;
      }
    }
  } else {
    for (int i = 0; i < ORBULON_INTRO_STEPS; i++) {
      if (ticks <= gOrbulonIntroScenery[i].end) {
        SetOrbulonDemoMainBg1(stage, gOrbulonIntroScenery[i].mainBg1);
        SetOrbulonDemoMainBg2(stage, gOrbulonIntroScenery[i].mainBg2);
        if (ticks > 120)
          SetOrbulonDemoSubBg1(stage, gOrbulonIntroScenery[i].subBg1);
        SetOrbulonDemoSubBg2(stage, gOrbulonIntroScenery[i].subBg2);
        break;
      }
    }
  }
  return ticks >= 1080;
}
