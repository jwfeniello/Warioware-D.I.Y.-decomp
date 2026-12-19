/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructOrbulonStage ov024_021e8998_usa_deleting
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define vtable_CGPOb_021f149c target_021f149c
#define vtable_CGPOb target_021f14fc
#define vtable_CGPOb_021f15fc target_021f15fc
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructActiveMessage target_02012838
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* The vtables: the stage's, its control's and its virtual base's. */
extern unsigned char vtable_CGPOb_021f149c[], vtable_CGPOb[], vtable_CGPOb_021f15fc[];
extern unsigned char target_021f05ac[];  /* the table for the base class part (VTT) */

int DestructSprite();
int DestructSoundPlayer();
int DestructMicrogameRuntimeSceneBase();
void *DestructActiveMessage();
void *DestructImageBuffer();
void *DestructTilemap();
void FreeHeapLocked();
void __cxa_vec_cleanup();
void OperatorDelete_02002878(void *);

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* Orbulon's stage: the deleting destructor, DestructOrbulonStage followed
 * by operator delete. */
OrbulonStage *DeletingDestructOrbulonStage(OrbulonStage *stage)
{
    stage->play.vtable = (void **)vtable_CGPOb_021f149c;
    stage->virtualBase = vtable_CGPOb_021f15fc;
    *(void **)stage->play.control = vtable_CGPOb;
    FREE_FILE(stage->demoSprites.files[0]);
    FREE_FILE(stage->demoSprites.files[1]);
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    FREE_FILE(stage->newsSprites.files[0]);
    FREE_FILE(stage->newsSprites.files[1]);
    DestructSoundPlayer(stage->sound);
    DestructSprite(&stage->newsPicture);
    DestructSprite(&stage->professor);
    DestructSprite(&stage->newsBand);
    DestructSprite(&stage->newsLine);
    DestructSprite(&stage->newsTitle);
    DestructActiveMessage(&stage->subtitle);
    DestructSprite(&stage->demoPuff);
    DestructSprite(&stage->liftoff);
    __cxa_vec_cleanup(stage->demoOrbulon, 2, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->demoSmoke);
    DestructSprite(&stage->oinker);
    __cxa_vec_cleanup(stage->demoRocket, 2, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->subtitleBand);
    DestructSprite(&stage->reporter);
    DestructSprite(&stage->demoCloud);
    DestructSprite(&stage->demoLive);
    __cxa_vec_cleanup(stage->demoScreens, ORBULON_DEMO_SCREENS, sizeof(BgLayer), DestructTilemap);
    DestructTilemap(&stage->logoScreen);
    __cxa_vec_cleanup(stage->demoImages, ORBULON_DEMO_IMAGES, sizeof(CanvasSurface),
                 DestructImageBuffer);
    DestructSprite(&stage->ticker);
    DestructSprite(&stage->caption);
    __cxa_vec_cleanup(stage->flames, 2, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->burst);
    DestructSprite(&stage->smokePuff);
    __cxa_vec_cleanup(stage->boosters, 4, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->metres);
    DestructSprite(&stage->live);
    __cxa_vec_cleanup(stage->loosePart, 2, sizeof(SceneSprite), DestructSprite);
    DestructSprite(&stage->rocket);
    __cxa_vec_cleanup(stage->heightDigits, STAGE_SCORE_DIGITS, sizeof(SceneSprite),
                 DestructSprite);
    DestructTilemap(&stage->newsSubScreen);
    DestructTilemap(&stage->newsMainScreen);
    __cxa_vec_cleanup(stage->subOpenViolet, ORBULON_SUB_OPEN_SKY_STEPS, sizeof(BgLayer),
                 DestructTilemap);
    __cxa_vec_cleanup(stage->mainOpenViolet, ORBULON_MAIN_OPEN_SKY_STEPS, sizeof(BgLayer),
                 DestructTilemap);
    __cxa_vec_cleanup(stage->subOpenRed, ORBULON_SUB_OPEN_SKY_STEPS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->mainOpenRed, ORBULON_MAIN_OPEN_SKY_STEPS, sizeof(BgLayer),
                 DestructTilemap);
    __cxa_vec_cleanup(stage->subOpen, ORBULON_SUB_OPEN_STEPS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->mainOpen, ORBULON_MAIN_OPEN_STEPS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->subScreens, ORBULON_SUB_SCREENS, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->mainScreens, ORBULON_MAIN_SCREENS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    DestructMicrogameRuntimeSceneBase(stage, target_021f05ac);
    OperatorDelete_02002878(stage);
    return stage;
}
