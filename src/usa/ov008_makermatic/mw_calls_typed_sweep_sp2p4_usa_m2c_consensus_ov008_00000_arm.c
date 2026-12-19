/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMakerMaticScene ov008_021de7b8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMakerMaticSceneDeleting ov008_021dea04_usa_m2c_consensus_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define DestructSoundPlayer target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructKeyboard target_0203aa6c
#define DestructMotion target_0200cd04
#define DestructSavingWindow target_0203a420
#define DestructSceneBase target_0203553c
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define vtable_CStudio target_021e59d8
#define vtable_CStudio_021e5a48 target_021e5a48
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/makermatic.h"

void *DestructDisplayContainer(void *list);
void *DestructKeyboard(void *keyboard);
int DestructSoundPlayer(void *sound);
int DestructMotion(void *control);
int DestructSprite(void *sprite);
int DestructSavingWindow(void *sprite);
void *DestructImageBuffer(void *image);
void *DestructTilemap(void *tilemap);
void *DestructSceneBase(void *scene, void *vtables);
void OperatorDelete_02002878(void *block);
void __cxa_vec_cleanup(void *array, int count, int size, void *destructor);
void ReleaseSceneResources_021dfc30(MakerMatic *scene);

/* The vtables of the scene class: vtable_CStudio_021e5978 for the scene,
 * _021e59d8 for its control (SceneBase.control, the second base class),
 * _021e5a48 for the virtual base, and _021e5710 the table the base class
 * constructor and destructor take. */
extern unsigned char target_021e5710[];
extern unsigned char target_021e5978[];
extern unsigned char vtable_CStudio[];
extern unsigned char vtable_CStudio_021e5a48[];

/* The vtable of the virtual base, at the end of the object. */
#define MAKERMATIC_VIRTUAL_VTABLE(scene)     (*(void **)((unsigned char *)(scene) + MAKERMATIC_VIRTUAL_BASE))

/* Destroys the scene's members in the reverse order of the constructor
 * (ConstructRecordScene), after ReleaseSceneResources has freed what the
 * screen loaded, then the base class. */
void *DestructMakerMaticScene(MakerMatic *scene) {
    scene->base.vtable = target_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = vtable_CStudio_021e5a48;
    scene->base.control.vtable = vtable_CStudio;
    ReleaseSceneResources_021dfc30(scene);
    DestructKeyboard(&scene->keyboard);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructSavingWindow(&scene->promptSprite);
    DestructDisplayContainer(&scene->comicList);
    __cxa_vec_cleanup(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->patternList);
    __cxa_vec_cleanup(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->longList);
    __cxa_vec_cleanup(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->shortList);
    __cxa_vec_cleanup(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->lengthList);
    __cxa_vec_cleanup(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->slotList);
    __cxa_vec_cleanup(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->slotButtonList);
    __cxa_vec_cleanup(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->list23714);
    __cxa_vec_cleanup(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->categoryList);
    DestructSoundPlayer(scene->sounds[2]);
    DestructSoundPlayer(scene->sounds[1]);
    DestructSoundPlayer(scene->sounds[0]);
    DestructTilemap(&scene->backTilemap);
    DestructTilemap(&scene->windowFrames[2]);
    DestructTilemap(&scene->windowFrames[1]);
    DestructTilemap(&scene->windowFrames[0]);
    DestructTilemap(&scene->canvasFrame);
    __cxa_vec_cleanup(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&scene->messageImage);
    __cxa_vec_cleanup(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, target_021e5710);
    return scene;
}

/* DestructMakerMaticScene, then frees the object (the deleting destructor). */
void *DestructMakerMaticSceneDeleting(MakerMatic *scene) {
    scene->base.vtable = target_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = vtable_CStudio_021e5a48;
    scene->base.control.vtable = vtable_CStudio;
    ReleaseSceneResources_021dfc30(scene);
    DestructKeyboard(&scene->keyboard);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructSavingWindow(&scene->promptSprite);
    DestructDisplayContainer(&scene->comicList);
    __cxa_vec_cleanup(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->patternList);
    __cxa_vec_cleanup(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->longList);
    __cxa_vec_cleanup(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->shortList);
    __cxa_vec_cleanup(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->lengthList);
    __cxa_vec_cleanup(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->slotList);
    __cxa_vec_cleanup(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->slotButtonList);
    __cxa_vec_cleanup(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->list23714);
    __cxa_vec_cleanup(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), DestructSprite);
    DestructDisplayContainer(&scene->categoryList);
    DestructSoundPlayer(scene->sounds[2]);
    DestructSoundPlayer(scene->sounds[1]);
    DestructSoundPlayer(scene->sounds[0]);
    DestructTilemap(&scene->backTilemap);
    DestructTilemap(&scene->windowFrames[2]);
    DestructTilemap(&scene->windowFrames[1]);
    DestructTilemap(&scene->windowFrames[0]);
    DestructTilemap(&scene->canvasFrame);
    __cxa_vec_cleanup(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&scene->messageImage);
    __cxa_vec_cleanup(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, target_021e5710);
    OperatorDelete_02002878(scene);
    return scene;
}
