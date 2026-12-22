#include "wwdiy/ashley_stage.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/ov023_ashley_stage.h"

/* The vtables: the stage's, its control's and its virtual base's. */
extern unsigned char target_021eee60[];  /* the table for the base class part (VTT) */

int DestructSoundPlayer();
int DestructMicrogameRuntimeSceneBase();
void OperatorDelete_02002878();
/* Called with the pointer already in r0, from the test before. */
void FreeHeapLocked();

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(); \
        (file) = 0; \
    }

/* Ashley's stage: the deleting destructor, DestructAshleyStage followed by
 * operator delete. */
AshleyStage *DeletingDestructAshleyStage(AshleyStage *stage)
{
    stage->play.vtable = (void **)vtable_CGPAs_021f00e8;
    stage->virtualBase = vtable_CGPAs_021f0248;
    *(void **)stage->play.control = vtable_CGPAs;
    FREE_FILE(stage->demoSprites.files[0]);
    FREE_FILE(stage->demoSprites.files[1]);
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    FREE_FILE(stage->boutiqueSprites.files[0]);
    FREE_FILE(stage->boutiqueSprites.files[1]);
    DestructSoundPlayer(stage->sound);
    DestructSprite(&stage->boutiqueRed);
    DestructSprite(&stage->oldMask);
    DestructSprite(&stage->mask);
    DestructSprite(&stage->boutiqueHands);
    DestructSprite(&stage->boutiqueArms);
    DestructSprite(&stage->name);
    DestructSprite(&stage->demoRed);
    DestructSprite(&stage->demoAshleyEyes);
    DestructSprite(&stage->demoAshleyHead);
    DestructSprite(&stage->demoAshley);
    DestructSprite(&stage->countdownDigit);
    DestructSprite(&stage->red);
    DestructSprite(&stage->ashleyHead);
    __cxa_vec_cleanup(stage->stars, ASHLEY_STARS, sizeof(SceneSprite), DestructSprite);
    __cxa_vec_cleanup(stage->extras, 4, sizeof(SceneSprite), DestructSprite);
    __cxa_vec_cleanup(stage->captionTrail, 3, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->caption);
    __cxa_vec_cleanup(stage->books, STAGE_MAX_LIVES, sizeof(SceneSprite), DestructSprite);
    __cxa_vec_cleanup(stage->scoreDigits, STAGE_SCORE_DIGITS, sizeof(SceneSprite),
                 DestructSprite);
    __cxa_vec_cleanup(stage->boutiqueScreens, ASHLEY_BOUTIQUE_SCREENS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->subDemoScreens, ASHLEY_SUB_DEMO_SCREENS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->mainDemoScreens, ASHLEY_MAIN_DEMO_SCREENS, sizeof(BgLayer),
                 DestructTilemap);
    __cxa_vec_cleanup(stage->subScreens, ASHLEY_SUB_SCREENS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->mainScreens, ASHLEY_MAIN_SCREENS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    __cxa_vec_cleanup(stage->demoImages, ASHLEY_DEMO_IMAGES, sizeof(CanvasSurface),
                 DestructImageBuffer);
    DestructMicrogameRuntimeSceneBase(stage, target_021eee60);
    OperatorDelete_02002878(stage);
    return stage;
}
