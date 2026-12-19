/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_ShowTopFrame ov022_021eb1f8_usa_SetSecondarySceneFrame
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define SetStageSpritePosition_ov022 target_021e8ae4
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

#define SetSpritePosition SetStageSpritePosition_ov022
extern "C" {
extern int gJimmyTFrameChars[];
extern JimmyTNotePosition gJimmyTNotePositions[][JIMMY_NOTES];
void LoadSceneBackgroundCharData(int, int, int, int), LoadTileResourceAt(BgLayer *, int, Tilemap *),
    SetSpriteAnimationIndex(SpriteImage *, int), SetSpritePosition(StageSprite *, short, short);
}

/* Shows stage frame `frame` (enum JimmyTFrame) on the top screen, or hides
 * the picture if it is negative, and puts the life notes where they belong
 * on Jimmy's back in this frame: those of the lives left, or all four with
 * `allNotes`. `resetNotes` also gives them their plain animation, or the
 * squashed one in the frame where he bends down. */
extern "C" void JimmyTStage_ShowTopFrame(JimmyTStage *stage, int frame, int resetNotes, int allNotes) {
  if (frame < 0) {
    gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG2;
    return;
  }
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG2;
  LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gJimmyTFrameChars[frame], 0, 1);
  LoadTileResourceAt(&gSubBg2, 0, &stage->frameTilemaps[frame]);
  int count = stage->play.lives;
  if (allNotes)
    count = JIMMY_NOTES;
  for (int i = 0; i < count; i++) {
    if (resetNotes) {
      if (frame == JIMMY_LOST_TOP_BENT)
        SetSpriteAnimationIndex(&JIMMY_LIFE_NOTES(stage)[i].image, JIMMY_SEQUENCE_NOTE_FLAT);
      else
        SetSpriteAnimationIndex(&JIMMY_LIFE_NOTES(stage)[i].image, JIMMY_SEQUENCE_NOTE);
    }
    SetSpritePosition(&JIMMY_LIFE_NOTES(stage)[i], (short)gJimmyTNotePositions[frame][i].x,
                      (short)gJimmyTNotePositions[frame][i].y);
  }
}
