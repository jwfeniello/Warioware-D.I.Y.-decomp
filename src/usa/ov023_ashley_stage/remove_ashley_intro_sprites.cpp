#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"
#include "wwdiy/display.h"

// Takes the sprites of the intro off the display list again
// (AshleyStage_PrepareSession).
extern "C" void RemoveAshleyIntroSprites(AshleyStage *stage)
{
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)&stage->countdownDigit);
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)&stage->demoAshley);
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)&stage->demoAshleyHead);
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)&stage->demoAshleyEyes);
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)&stage->demoRed);
}
