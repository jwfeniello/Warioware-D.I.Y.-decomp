/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTitleScene ov000_021de508_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructTitleCaption target_021de4e0
#define ConstructTask target_0200138c
#define ClearStepSequence target_02001c34
#define ConstructDisplayObjectB target_0200dcd0
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define vtable_CTitle_021e3200 target_021e3200
#define vtable_CTitle target_021e3260
#define vtable_CTitle_021e32d0 target_021e32d0
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef int s32;

/* Declared without prototypes, as in the matched code. */
s32 ConstructTask();
s32 ClearStepSequence();
s32 ConstructDisplayObjectB();
s32 ConstructDisplayContainerB();
s32 ConstructDisplayFade();
s32 ConstructSceneBase();
s32 ConstructArrayElements();
s32 ConstructTitleCaption();
extern s32 ConstructImageBuffer;
extern s32 DestructImageBuffer;
extern s32 ConstructTilemap;
extern s32 DestructTilemap;
extern s32 ConstructSpriteB;
extern s32 DestructSprite;
/* The vtables: see DestructTitleScene. */
extern s32 target_021e2a34;
extern s32 vtable_CTitle_021e3200;
extern s32 vtable_CTitle;
extern s32 vtable_CTitle_021e32d0;

/* The title scene's constructor (scene mode 1): builds the scene base and
 * the members, clears the sequence and the file pointers. */
void * ConstructTitleScene(TitleScreen *title) {
    ConstructTask(&title->virtualBaseVtable);
    ConstructSceneBase(title, &target_021e2a34);
    *(s32 **)&title->base.vtable = &vtable_CTitle_021e3200;
    *(s32 **)&title->virtualBaseVtable = &vtable_CTitle_021e32d0;
    *(s32 **)&title->base.control.vtable = &vtable_CTitle;
    ConstructArrayElements(title->images, TITLE_IMAGES, sizeof(CanvasSurface), &ConstructImageBuffer, &DestructImageBuffer);
    ConstructArrayElements(title->tilemaps, TITLE_TILEMAPS, sizeof(TitleTilemap), &ConstructTilemap, &DestructTilemap);
    ConstructDisplayContainerB(&title->actorList);
    ConstructArrayElements(title->actors, TITLE_ACTORS, sizeof(SceneSprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&title->particleList);
    ConstructArrayElements(title->particles, TITLE_PARTICLES, sizeof(SceneSprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&title->logoList);
    ConstructArrayElements(title->logo, 1, sizeof(SceneSprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayObjectB(&title->widget);
    ConstructDisplayFade(&title->fade);
    ConstructTitleCaption(&title->captions[0]);
    ConstructTitleCaption(&title->captions[1]);
    ClearStepSequence(&title->sequence);
    title->sprites[0].files[0] = 0;
    title->sprites[0].files[1] = 0;
    title->sprites[0].cells = 0;
    title->sprites[0].animations = 0;
    title->sprites[1].files[0] = 0;
    title->sprites[1].files[1] = 0;
    title->sprites[1].cells = 0;
    title->sprites[1].animations = 0;
    title->fontFile = 0;
    return title;
}
