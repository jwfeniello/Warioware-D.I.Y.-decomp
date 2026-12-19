/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnWonLife ov026_021ea388_usa_InitializeStagePlayerMarkers
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFile target_02007a58
#define SetControlVisibility target_0200ea20
#define GetPaletteIndexForTarget target_02007eb0
#define gScreens target_020c94f4
#define SetRomDirectory target_0200136c
#define ShowTvSet target_021ebcac
#define SetSpriteAnimationIfChanged target_0200aa6c
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetRomDirectory(char *folder), LoadPaletteFile(PaletteBuffer *, char *file, int),
    ShowTvSet(TvStage *stage), SetControlVisibility(StageSprite *, int visible),
    SetSpriteAnimationIndex(SpriteImage *, short), SetSpriteAnimationIfChanged(SpriteImage *, short);
int GetPaletteIndexForTarget(int target);
}

/* onWonLife (slot 60): a boss game won that gives a life back. The set is
 * shown again; the dial of the new life appears, the moustache and the
 * speakers cheer. The "1UP" message follows in TvStage_UpdateWonLifeOutro. */
extern "C" void TvStage_OnWonLife(TvStage *stage) {
  gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_GAME;
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(STAGE_MAIN_BG), gTvPaletteFile, 0);
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(STAGE_SUB_BG), gTvPaletteFile, 0);
  ShowTvSet(stage);
  for (int i = 0; i < TV_DIALS; ++i) {
    if (stage->showsDials)
      SetControlVisibility(&stage->dials[i], i < stage->play.lives);
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image, gTvDialFirst[stage->style]);
  }
  SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->dials)[stage->play.lives].image,
                        (int)(gTvDialFirst[stage->style] + TV_DIAL_APPEAR));
  if (stage->showsDials)
    SetControlVisibility(&stage->dials[stage->play.lives], 1);
  SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftCheer[stage->style]);
  SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightCheer[stage->style]);
  for (int j = 0; j < 2; ++j)
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->speakers)[j].image,
                            gTvSpeakerFirst[stage->style] + TV_SPEAKER_CHEER);
  stage->messageState = TV_MESSAGE_WAITING;
}
