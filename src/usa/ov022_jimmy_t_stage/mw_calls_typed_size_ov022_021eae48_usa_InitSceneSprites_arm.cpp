/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_StartSessionIntro ov022_021eae48_usa_InitSceneSprites
#define LoadPaletteFromBuffer target_02007b0c
#define PlaySoundIfEnabled target_02005b84
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define StopSoundEffect target_02005bb0
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern u8 gJimmyTPalette[], gJimmyTSpritePalette[];
int GetPaletteIndexForTarget(int);
void LoadPaletteFromBuffer(PaletteBuffer *, u8 *, int), PlaySoundIfEnabled(u8 *, int),
    SetSpriteAnimParams(StageSprite *, int, int, int), SetSpriteAnimationIndex(SpriteImage *, int),
    SetControlVisibility(StageSprite *, int), AddDisplayChild(PlayList *, StageSprite *),
    StopSoundEffect(u8 *, int);
}

/* Hook onSessionStart: loads the palettes and puts the four life notes,
 * hidden, on the top screen; sessionIntroDone then shows them one by one.
 * Fades the music out over 16 frames and starts the session intro's. */
extern "C" void JimmyTStage_StartSessionIntro(JimmyTStage *stage) {
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gJimmyTSpritePalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_OBJ), gJimmyTSpritePalette, 0);
  for (int i = 0; i < JIMMY_NOTES; i++) {
    SetSpriteAnimParams(&JIMMY_LIFE_NOTES(stage)[i], stage->topSprites.cells, stage->topSprites.animations, 0);
    stage->lifeNotes[i].target = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&JIMMY_LIFE_NOTES(stage)[i].image, JIMMY_SEQUENCE_NONE);
    SetControlVisibility(&JIMMY_LIFE_NOTES(stage)[i], 0);
  }
  for (int i = 0; i < JIMMY_NOTES; i++)
    AddDisplayChild(&stage->play.list262C, &stage->lifeNotes[i]);
  StopSoundEffect(stage->play.music, 16);
  PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_SESSION_INTRO);
}
