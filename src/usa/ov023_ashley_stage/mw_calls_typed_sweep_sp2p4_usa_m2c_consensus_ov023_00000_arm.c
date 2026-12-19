/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructAshleyStage ov023_021e8080_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define vtable_CGPAs_021f00e8 target_021f00e8
#define vtable_CGPAs target_021f0148
#define vtable_CGPAs_021f0248 target_021f0248
#define DestructImageBuffer target_01ff81fc
#define ConstructSoundPlayer target_02005b54
#define ConstructTask target_0200138c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

/* The vtables: the stage's, its control's and its virtual base's. */
extern void *vtable_CGPAs_021f00e8, *vtable_CGPAs, *vtable_CGPAs_021f0248;
extern void *target_021eee60;  /* the table for the base class part (VTT) */
#define ConstructPlayScene target_021de4e0

int DestructSprite(void *);
void *DestructImageBuffer(void *);
void *ConstructSoundPlayer(void *);
void *DestructTilemap(void *);
void *ConstructSpriteB(void *);
void *ConstructPlayScene(void *, void *);
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int count, int size, void *construct, void *destruct);

/* Ashley's stage: the constructor. Constructs the play scene and the
 * members; nothing is loaded yet (AshleyStage_SetUp does). */
void *ConstructAshleyStage(AshleyStage *stage) {
    ConstructTask(&stage->virtualBase);
    ConstructPlayScene(stage, &target_021eee60);
    stage->play.vtable = &vtable_CGPAs_021f00e8;
    stage->virtualBase = &vtable_CGPAs_021f0248;
    *(void **)stage->play.control = &vtable_CGPAs;
    ConstructArrayElements(stage->demoImages, ASHLEY_DEMO_IMAGES, sizeof(CanvasSurface),
                           ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&stage->blankTile);
    ConstructArrayElements(stage->mainScreens, ASHLEY_MAIN_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subScreens, ASHLEY_SUB_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->mainDemoScreens, ASHLEY_MAIN_DEMO_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subDemoScreens, ASHLEY_SUB_DEMO_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->boutiqueScreens, ASHLEY_BOUTIQUE_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->scoreDigits, STAGE_SCORE_DIGITS, sizeof(SceneSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructArrayElements(stage->books, STAGE_MAX_LIVES, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->caption);
    ConstructArrayElements(stage->captionTrail, 3, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructArrayElements(stage->extras, 4, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructArrayElements(stage->stars, ASHLEY_STARS, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->ashleyHead);
    ConstructSpriteB(&stage->red);
    ConstructSpriteB(&stage->countdownDigit);
    ConstructSpriteB(&stage->demoAshley);
    ConstructSpriteB(&stage->demoAshleyHead);
    ConstructSpriteB(&stage->demoAshleyEyes);
    ConstructSpriteB(&stage->demoRed);
    ConstructSpriteB(&stage->name);
    ConstructSpriteB(&stage->boutiqueArms);
    ConstructSpriteB(&stage->boutiqueHands);
    ConstructSpriteB(&stage->mask);
    ConstructSpriteB(&stage->oldMask);
    ConstructSpriteB(&stage->boutiqueRed);
    ConstructSoundPlayer(stage->sound);
    stage->demoSprites.files[0] = 0;
    stage->demoSprites.files[1] = 0;
    stage->demoSprites.cells = 0;
    stage->demoSprites.animations = 0;
    stage->mainSprites.files[0] = 0;
    stage->mainSprites.files[1] = 0;
    stage->mainSprites.cells = 0;
    stage->mainSprites.animations = 0;
    stage->subSprites.files[0] = 0;
    stage->subSprites.files[1] = 0;
    stage->subSprites.cells = 0;
    stage->subSprites.animations = 0;
    stage->boutiqueSprites.files[0] = 0;
    stage->boutiqueSprites.files[1] = 0;
    stage->boutiqueSprites.cells = 0;
    stage->boutiqueSprites.animations = 0;
    stage->shownMainBg2 = ASHLEY_NO_PICTURE;
    stage->shownSubBg2 = ASHLEY_NO_PICTURE;
    stage->shownMainBg1 = ASHLEY_NO_PICTURE;
    stage->shownSubBg1 = ASHLEY_NO_PICTURE;
    return stage;
}
