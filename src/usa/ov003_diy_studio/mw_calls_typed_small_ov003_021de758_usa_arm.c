/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterStudio ov003_021de758_usa_call
#define gStudioSelection target_021a2cbc
#define StartSceneBase target_0203566c
#define SetUpStudioScene target_021de7e4
/* NAMES END */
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
