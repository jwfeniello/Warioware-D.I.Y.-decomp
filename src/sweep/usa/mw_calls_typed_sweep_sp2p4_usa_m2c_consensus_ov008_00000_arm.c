/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMakerMaticScene ov008_021de7b8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMakerMaticSceneDeleting ov008_021dea04_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructTilemap target_02008c44
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructMenuWidget target_0203aa6c
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/makermatic.h"

void *DestructWidgetList_02012908(void *list);
void *DestructMenuWidget(void *keyboard);
int DestroySoundHandle(void *sound);
int DestroyMemberAt20(void *control);
int DestructWidget_02012898(void *sprite);
int DestructWidget_0203a420(void *sprite);
void *DestructImageBuffer(void *image);
void *DestructTilemap(void *tilemap);
void *DestructSceneBase(void *scene, void *vtables);
void OperatorDelete_02002878(void *block);
void DestroyArray(void *array, int count, int size, void *destructor);
void ReleaseSceneResources_021dfc30(MakerMatic *scene);

/* The vtables of the scene class: data_ov008_021e5978 for the scene,
 * _021e59d8 for its control (SceneBase.control, the second base class),
 * _021e5a48 for the virtual base, and _021e5710 the table the base class
 * constructor and destructor take. */
extern unsigned char target_021e5710[];
extern unsigned char target_021e5978[];
extern unsigned char target_021e59d8[];
extern unsigned char target_021e5a48[];

/* The vtable of the virtual base, at the end of the object. */
#define MAKERMATIC_VIRTUAL_VTABLE(scene)     (*(void **)((unsigned char *)(scene) + MAKERMATIC_VIRTUAL_BASE))

/* Destroys the scene's members in the reverse order of the constructor
 * (ConstructRecordScene), after ReleaseSceneResources has freed what the
 * screen loaded, then the base class. */
void *DestructMakerMaticScene(MakerMatic *scene) {
    scene->base.vtable = target_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = target_021e5a48;
    scene->base.control.vtable = target_021e59d8;
    ReleaseSceneResources_021dfc30(scene);
    DestructMenuWidget(&scene->keyboard);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructWidget_0203a420(&scene->promptSprite);
    DestructWidgetList_02012908(&scene->comicList);
    DestroyArray(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->patternList);
    DestroyArray(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->longList);
    DestroyArray(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->shortList);
    DestroyArray(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->lengthList);
    DestroyArray(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slotList);
    DestroyArray(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slotButtonList);
    DestroyArray(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list23714);
    DestroyArray(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->categoryList);
    DestroySoundHandle(scene->sounds[2]);
    DestroySoundHandle(scene->sounds[1]);
    DestroySoundHandle(scene->sounds[0]);
    DestructTilemap(&scene->backTilemap);
    DestructTilemap(&scene->windowFrames[2]);
    DestructTilemap(&scene->windowFrames[1]);
    DestructTilemap(&scene->windowFrames[0]);
    DestructTilemap(&scene->canvasFrame);
    DestroyArray(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&scene->messageImage);
    DestroyArray(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, target_021e5710);
    return scene;
}

/* DestructMakerMaticScene, then frees the object (the deleting destructor). */
void *DestructMakerMaticSceneDeleting(MakerMatic *scene) {
    scene->base.vtable = target_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = target_021e5a48;
    scene->base.control.vtable = target_021e59d8;
    ReleaseSceneResources_021dfc30(scene);
    DestructMenuWidget(&scene->keyboard);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructWidget_0203a420(&scene->promptSprite);
    DestructWidgetList_02012908(&scene->comicList);
    DestroyArray(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->patternList);
    DestroyArray(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->longList);
    DestroyArray(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->shortList);
    DestroyArray(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->lengthList);
    DestroyArray(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slotList);
    DestroyArray(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slotButtonList);
    DestroyArray(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list23714);
    DestroyArray(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->categoryList);
    DestroySoundHandle(scene->sounds[2]);
    DestroySoundHandle(scene->sounds[1]);
    DestroySoundHandle(scene->sounds[0]);
    DestructTilemap(&scene->backTilemap);
    DestructTilemap(&scene->windowFrames[2]);
    DestructTilemap(&scene->windowFrames[1]);
    DestructTilemap(&scene->windowFrames[0]);
    DestructTilemap(&scene->canvasFrame);
    DestroyArray(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&scene->messageImage);
    DestroyArray(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, target_021e5710);
    OperatorDelete_02002878(scene);
    return scene;
}
