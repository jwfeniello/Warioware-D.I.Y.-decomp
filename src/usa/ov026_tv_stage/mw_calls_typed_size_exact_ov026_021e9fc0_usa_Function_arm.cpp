/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnLost ov026_021e9fc0_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetTvSpriteTempo target_021ec7dc
#define gScreens target_020c94f4
#define LoadPaletteFile target_02007a58
#define GetPaletteIndexForTarget target_02007eb0
#define ShowTvSet target_021ebcac
#define SetRomDirectory target_0200136c
#define IsSceneVariantSoundEnabled target_021e428c
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int);
int GetPaletteIndexForTarget(int target);
void SetRomDirectory(char *folder);
int IsSceneVariantSoundEnabled(TvStage *stage);
void SetTvSpriteTempo(TvStage *stage, SpriteImage *image);
void ShowTvSet(TvStage *stage);
}

/* onLost (slot 59): as TvStage_OnWon, for a microgame lost. play.lives has
 * gone down already, so one dial more than that is shown;
 * TvStage_UpdateLostOutro makes it vanish. */
extern "C" void TvStage_OnLost(TvStage *stage) {
  int i;

  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gTvPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gTvPaletteFile, 0);
  if (IsSceneVariantSoundEnabled(stage) == 0) {
    for (i = 0; i < TV_DIALS; i++) {
      StageSprite *dial = &stage->dials[i];
      SetTvSpriteTempo(stage, dial->image);
      SetControlVisibility(dial, 0);
    }
    for (i = 0; i < stage->play.lives; i++) {
      if (stage->showsDials != 0)
        SetControlVisibility(&stage->dials[i], 1);
      SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image,
                              (short)(gTvDialFirst[stage->style] + TV_DIAL_TURN));
    }
    SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemBounce[stage->style]);
    SetControlVisibility(&stage->emblem, 1);
    SetTvSpriteTempo(stage, stage->emblem.image);
    SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftBounce[stage->style]);
    SetControlVisibility(&stage->mustache[0], 1);
    SetTvSpriteTempo(stage, stage->mustache[0].image);
    SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightBounce[stage->style]);
    SetControlVisibility(&stage->mustache[1], 1);
    SetTvSpriteTempo(stage, stage->mustache[1].image);
    for (int side = 0; side < 2; side++) {
      StageSprite *speaker = &stage->speakers[side];
      SetSpriteAnimationIndex(speaker->image,
                              (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_BOUNCE));
      SetControlVisibility(speaker, 1);
      SetTvSpriteTempo(stage, speaker->image);
    }
    ShowTvSet(stage);
    gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  } else {
    for (i = 0; i < TV_DIALS; i++) {
      if (stage->showsDials != 0)
        SetControlVisibility(&stage->dials[i], i < stage->play.lives + 1 ? 1 : 0);
      SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image, gTvDialFirst[stage->style]);
    }
    SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemStill[stage->style]);
    SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftStill[stage->style]);
    SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightStill[stage->style]);
    for (i = 0; i < 2; i++)
      SetSpriteAnimationIndex(STAGE_SPRITES(stage->speakers)[i].image, gTvSpeakerFirst[stage->style]);
    ShowTvSet(stage);
  }
}
