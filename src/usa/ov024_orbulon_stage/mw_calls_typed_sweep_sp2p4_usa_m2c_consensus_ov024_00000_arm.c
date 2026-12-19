/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOrbulonStage ov024_021e80a8_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define DestructSprite target_02012898
#define ConstructImageBuffer target_01ff81c4
#define vtable_CGPOb_021f149c target_021f149c
#define vtable_CGPOb target_021f14fc
#define vtable_CGPOb_021f15fc target_021f15fc
#define DestructImageBuffer target_01ff81fc
#define ConstructSoundPlayer target_02005b54
#define ConstructOrbulonLabel target_021e8080
#define ConstructTask target_0200138c
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* The vtables: the stage's, its control's and its virtual base's. */
extern void *vtable_CGPOb_021f149c, *vtable_CGPOb, *vtable_CGPOb_021f15fc;
extern void *target_021f05ac;  /* the table for the base class part (VTT) */
#define ConstructPlayScene target_021de4e0

int DestructSprite(void *);
void *DestructImageBuffer(void *);
void *ConstructSoundPlayer(void *);
void *DestructTilemap(void *);
void *ConstructSpriteB(void *);
void *ConstructPlayScene(void *, void *);
void *ConstructOrbulonLabel(void *);  /* in fact a CActiveMessage, a text label */
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int count, int size, void *construct, void *destruct);

/* Orbulon's stage: the constructor. Constructs the play scene and the
 * members; nothing is loaded yet (OrbulonStage_SetUp does). */
void *ConstructOrbulonStage(OrbulonStage *stage) {
    ConstructTask(&stage->virtualBase);
    ConstructPlayScene(stage, &target_021f05ac);
    stage->play.vtable = &vtable_CGPOb_021f149c;
    stage->virtualBase = &vtable_CGPOb_021f15fc;
    *(void **)stage->play.control = &vtable_CGPOb;
    ConstructImageBuffer(&stage->blankTile);
    ConstructArrayElements(stage->mainScreens, ORBULON_MAIN_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subScreens, ORBULON_SUB_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->mainOpen, ORBULON_MAIN_OPEN_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subOpen, ORBULON_SUB_OPEN_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->mainOpenRed, ORBULON_MAIN_OPEN_SKY_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subOpenRed, ORBULON_SUB_OPEN_SKY_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->mainOpenViolet, ORBULON_MAIN_OPEN_SKY_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->subOpenViolet, ORBULON_SUB_OPEN_SKY_STEPS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructTilemap(&stage->newsMainScreen);
    ConstructTilemap(&stage->newsSubScreen);
    ConstructArrayElements(stage->heightDigits, STAGE_SCORE_DIGITS, sizeof(SceneSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&stage->rocket);
    ConstructArrayElements(stage->loosePart, 2, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->live);
    ConstructSpriteB(&stage->metres);
    ConstructArrayElements(stage->boosters, 4, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->smokePuff);
    ConstructSpriteB(&stage->burst);
    ConstructArrayElements(stage->flames, 2, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->caption);
    ConstructSpriteB(&stage->ticker);
    ConstructArrayElements(stage->demoImages, ORBULON_DEMO_IMAGES, sizeof(CanvasSurface),
                           ConstructImageBuffer, DestructImageBuffer);
    ConstructTilemap(&stage->logoScreen);
    ConstructArrayElements(stage->demoScreens, ORBULON_DEMO_SCREENS, sizeof(BgLayer),
                           ConstructTilemap, DestructTilemap);
    ConstructSpriteB(&stage->demoLive);
    ConstructSpriteB(&stage->demoCloud);
    ConstructSpriteB(&stage->reporter);
    ConstructSpriteB(&stage->subtitleBand);
    ConstructArrayElements(stage->demoRocket, 2, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->oinker);
    ConstructSpriteB(&stage->demoSmoke);
    ConstructArrayElements(stage->demoOrbulon, 2, sizeof(SceneSprite), ConstructSpriteB,
                           DestructSprite);
    ConstructSpriteB(&stage->liftoff);
    ConstructSpriteB(&stage->demoPuff);
    ConstructOrbulonLabel(&stage->subtitle);
    ConstructSpriteB(&stage->newsTitle);
    ConstructSpriteB(&stage->newsLine);
    ConstructSpriteB(&stage->newsBand);
    ConstructSpriteB(&stage->professor);
    ConstructSpriteB(&stage->newsPicture);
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
    stage->newsSprites.files[0] = 0;
    stage->newsSprites.files[1] = 0;
    stage->newsSprites.cells = 0;
    stage->newsSprites.animations = 0;
    stage->sky = ORBULON_SKY_BLUE;
    stage->shownMainBg2 = ORBULON_NO_PICTURE;
    stage->shownSubBg2 = ORBULON_NO_PICTURE;
    stage->tilesLoaded = 0;
    stage->paletteLoaded = 0;
    return stage;
}
