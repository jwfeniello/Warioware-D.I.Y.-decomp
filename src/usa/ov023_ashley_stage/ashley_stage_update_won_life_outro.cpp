#include "wwdiy/ashley_stage.h"

// Every frame while a life comes back: a puff of smoke where the new book
// stands (from tick 33), then the book (from 68). Red dances from tick 11.
extern "C" void AshleyStage_UpdateWonLifeOutro(AshleyStage *stage, int time) {
  int ticks = STAGE_TICKS(time);
  ShowAshleySceneryStep(stage, ticks, gAshleyWonLifeScenery, ASHLEY_WON_LIFE_STEPS);
  ShowAshleyFigureStep(stage, ticks, gAshleyWonLifeFigure, ASHLEY_WON_LIFE_STEPS);
  if (ticks > 67) {
    SceneSprite *newBook = &stage->books[stage->play.lives];
    SetSpriteAnimationIfChanged(newBook->image, ASHLEY_SUB_BOOK_OPENS);
  } else if (ticks > 32) {
    SceneSprite *newBook = &stage->books[stage->play.lives];
    SetSpriteAnimationIfChanged(newBook->image, ASHLEY_SUB_BOOK_POOF);
    SetControlVisibility(&stage->books[stage->play.lives], 1);
  }
  if (ticks > 10) {
    stage->red.x = ASHLEY_RED_X;
    stage->red.y = ASHLEY_RED_Y;
    SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_DANCE_GREY);
  }
}
