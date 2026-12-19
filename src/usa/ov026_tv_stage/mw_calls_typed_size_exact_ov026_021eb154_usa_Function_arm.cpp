/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_StartSessionIntro ov026_021eb154_usa_Function
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define LoadPaletteFile target_02007a58
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define SetControlVisibility target_0200ea20
#define StopSoundEffect target_02005bb0
#define PlaySoundEffect target_02005ba4
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define SetRomDirectory target_0200136c
#define SetUpTvSprites target_021ec074
#define ShowTvSet target_021ebcac
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
void StopSoundEffect(unsigned char *player, int fadeFrames);
void PlaySoundIfEnabled(unsigned char *player, int sound);
void PlaySoundEffect(unsigned char *handle, int sound);
int IsSaveFlag2ClearOrEditLocked(void);
void SetRomDirectory(char *folder);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int);
int GetPaletteIndexForTarget(int target);
void SetUpTvSprites(TvStage *stage);
void AddDisplayChild(PlayList *list, StageSprite *sprite);
void ShowTvSet(TvStage *stage);
}

/* onSessionStart (slot 74): the intro before a session starts over. The set
 * stands there switched off, everything drooping, without dials and score;
 * TvStage_IsSessionIntroDone switches it on. */
extern "C" void TvStage_StartSessionIntro(TvStage *stage) {
  int j, i;

  StopSoundEffect(stage->play.music, 0x10);
  if (IsSaveFlag2ClearOrEditLocked() != 0) {
    switch (stage->series) {
    case TV_SERIES_DIY: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BRIDGE); break;
    case TV_SERIES_DIAMOND: PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_BRIDGE); break;
    case TV_SERIES_MIX: PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_BRIDGE); break;
    default: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BRIDGE); break;
    }
    PlaySoundEffect(stage->sound, TV_SOUND_POWER_ON);
  }
  SetRomDirectory(gTvFolder);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gTvPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gTvPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gTvMainObjPaletteFile, 0);
  LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gTvSubObjPaletteFile, 0);
  SetUpTvSprites(stage);
  AddDisplayChild(&stage->play.list262C, &stage->scoreBox);
  for (i = 0; i < TV_SCORE_DIGITS; i++)
    AddDisplayChild(&stage->play.list262C, &stage->scoreDigits[i]);
  for (i = 0; i < TV_DIALS; i++)
    AddDisplayChild(&stage->play.list262C, &stage->dials[i]);
  AddDisplayChild(&stage->play.list262C, &stage->emblem);
  for (i = 0; i < 2; i++)
    AddDisplayChild(&stage->play.list262C, &stage->speakers[i]);
  for (i = 0; i < 2; i++)
    AddDisplayChild(&stage->play.list262C, &stage->mustache[i]);
  AddDisplayChild(&stage->play.list262C, &stage->message);
  ShowTvSet(stage);
  for (i = 0; i < TV_SCORE_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 0);
  for (j = 0; j < TV_DIALS; j++) {
    StageSprite *dial = &stage->dials[j];
    SetSpriteAnimationIndex(dial->image, gTvDialFirst[stage->style]);
    SetControlVisibility(dial, 0);
  }
  SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemDroop[stage->style]);
  SetSpriteAnimationIndex(stage->speakers[0].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_DROOP));
  SetSpriteAnimationIndex(stage->speakers[1].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_DROOP));
  SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftDroop[stage->style]);
  SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightDroop[stage->style]);
}
