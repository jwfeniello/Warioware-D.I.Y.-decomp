/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteMenuBase main_020353fc_usa_deleting
#define DestructSprite target_02012898
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestroySceneWidgetResources target_02035ad4
#define DestructCompositeInPlace target_02002090
#define DestructTilemap target_02008c44
#define DestructDisplayContainerBase target_02011b80
#define DestructDisplayContainer target_02012908
#define DestructMessageWindow target_0204364c
#define DestructTutorialBalloon target_02043f0c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/scene.h"

/* vtable_IMenuBase_020c1998, vtable_IMenuBase_020c19f8, vtable_IMenuBase_020c1a68: the vtables of a complete
 * scene base object: the scene, its control, and the virtual base at its
 * end (0x24C8). data_020c1628: the VTT of the stream base. */
extern unsigned char target_020c1998[], target_020c19f8[], target_020c1a68[];
extern void *target_020c1628;
void DestructImageBuffer(CanvasSurface *);
void DestructCompositeInPlace(void *, void *);
void DestructSoundPlayer(void *);
void DestructTilemap(void *);
void DestructMotion(void *);
void DestructDisplayContainerBase(SceneList *);
void DestructSprite(SceneSprite *);
void DestructDisplayContainer(SceneList *);
void DestroySceneWidgetResources(SceneBase *);
void DestructMessageWindow(void *);
void DestructTutorialBalloon(void *);
void OperatorDelete_02002878(void *);

/* The deleting destructor of a complete SceneBase: restores the three
 * vtables, frees the loaded resources (DestroySceneWidgetResources), runs
 * the member destructors in reverse order (each SceneWidget's sound handle,
 * then its motion), the stream base's, and frees the object. */
void *DeleteMenuBase(SceneBase *scene) {
    *(void **)scene = target_020c1998;
    *(void **)((unsigned char *)scene + sizeof(SceneBase)) = target_020c1a68;
    scene->control.vtable = target_020c19f8;
    DestroySceneWidgetResources(scene);
    DestructMessageWindow(scene->messageWindow);
    DestructTilemap(scene->barTilemap);
    DestructImageBuffer(&scene->barImages[1]);
    DestructImageBuffer(&scene->barImages[0]);
    DestructTutorialBalloon(scene->panel);
    DestructSoundPlayer(scene->widgets[2].sound);
    DestructMotion(scene->widgets[2].motion);
    DestructSoundPlayer(scene->widgets[1].sound);
    DestructMotion(scene->widgets[1].motion);
    DestructSoundPlayer(scene->widgets[0].sound);
    DestructMotion(scene->widgets[0].motion);
    DestructSprite(&scene->promptButtons[6]);
    DestructSprite(&scene->promptButtons[5]);
    DestructSprite(&scene->promptButtons[4]);
    DestructSprite(&scene->promptButtons[3]);
    DestructSprite(&scene->promptButtons[2]);
    DestructSprite(&scene->promptButtons[1]);
    DestructSprite(&scene->promptButtons[0]);
    DestructDisplayContainer(&scene->promptList);
    DestructSoundPlayer(scene->sounds[1]);
    DestructSoundPlayer(scene->sounds[0]);
    DestructDisplayContainerBase(&scene->control);
    DestructCompositeInPlace(scene, &target_020c1628);
    OperatorDelete_02002878(scene);
    return scene;
}
