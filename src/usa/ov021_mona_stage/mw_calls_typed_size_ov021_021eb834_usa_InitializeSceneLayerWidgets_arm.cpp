/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_StartSessionIntro ov021_021eb834_usa_InitializeSceneLayerWidgets
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadPaletteFromBuffer target_02007b0c
#define LoadPaletteFile target_02007a58
#define SetRomDirectory target_0200136c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define AddDisplayChild target_02010eb0
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern char gMonaDirectory[], gMonaFilmPaletteFile[];
extern u8 gMonaSpritePalette[];
int GetPaletteIndexForTarget(int);
void SetRomDirectory(char *), StopSoundEffect(u8 *, int),
    PlaySoundIfEnabled(u8 *, int), SetSpriteAnimParams(StageSprite *, int, int, int),
    SetSpriteAnimationIndex(SpriteImage *, int), AddDisplayChild(PlayList *, StageSprite *),
    LoadPaletteFromBuffer(PaletteBuffer *, u8 *, int), LoadPaletteFile(PaletteBuffer *, char *, int);
}

/* Hook onSessionStart: a retry starts outside the temple again (where the
 * game over left the view), with the film's MONA_FILM_WALK. Fades the
 * music out over 16 frames, and puts the explorers at the bottom edge and
 * the angry face on the temple. */
extern "C" void MonaStage_StartSessionIntro(MonaStage *stage) {
  int i;

  SetRomDirectory(gMonaDirectory);
  StopSoundEffect(stage->play.music, 16);
  PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SESSION_INTRO);
  SetSpriteAnimParams(&stage->explorers, stage->bottomBank.cells, stage->bottomBank.animations, 0);
  stage->explorers.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->explorers.image, MONA_SEQUENCE_WALK_IN);
  stage->explorers.x = 128;
  stage->explorers.y = 217;
  stage->explorers.image.attributes =
      (u16)((stage->explorers.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
  SetSpriteAnimParams(&stage->templeFace, stage->topBank.cells, stage->topBank.animations, 0);
  stage->templeFace.target = STAGE_TOP_OBJ;
  SetSpriteAnimationIndex(&stage->templeFace.image, MONA_SEQUENCE_TEMPLE_FACE);
  stage->templeFace.x = 128;
  stage->templeFace.y = 85;
  i = 0;
  do {
    AddDisplayChild(&stage->play.list262C, &stage->explorers + i); /* and templeFace */
    i += 1;
  } while (i < 2);
  stage->sessionIntroStep = MONA_FILM_WALK;
  stage->gateTick = 0;
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gMonaSpritePalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_OBJ), gMonaSpritePalette, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaFilmPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(STAGE_TOP_BG), gMonaFilmPaletteFile, 0);
}
