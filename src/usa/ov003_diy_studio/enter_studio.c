#include "wwdiy/diy_studio.h"

extern int gStudioSelection;
void StartSceneBase(DiyStudio *studio);
void SetUpStudioScene(DiyStudio *studio);

/* Vtable slot 2: opens the studio with its first option (the MakerMatic)
 * selected. */
void EnterStudio(DiyStudio *studio)
{
    gStudioSelection = STUDIO_OPTION_MAKERMATIC;
    StartSceneBase(studio);
    SetUpStudioScene(studio);
}
