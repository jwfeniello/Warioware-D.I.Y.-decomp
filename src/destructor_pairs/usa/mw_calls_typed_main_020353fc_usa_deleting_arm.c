/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteSceneBase main_020353fc_usa_deleting
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestroySceneWidgetResources target_02035ad4
#define ConstructVirtualBaseWithVtt target_02002090
#define DestructImageBufferC target_02008c44
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define DestructTextLabel target_0204364c
#define DestroyWidgetPanelMembers target_02043f0c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/scene.h"

/* data_020c1998, data_020c19f8, data_020c1a68: the vtables of a complete
 * scene base object: the scene, its control, and the virtual base at its
 * end (0x24C8). data_020c1628: the VTT of the stream base. */
extern unsigned char target_020c1998[], target_020c19f8[], target_020c1a68[];
extern void *target_020c1628;
void DestructImageBuffer(CanvasSurface *);
void ConstructVirtualBaseWithVtt(void *, void *);
void DestroySoundHandle(void *);
void DestructImageBufferC(void *);
void DestroyMemberAt20(void *);
void DestructWidgetList_02011b80(SceneList *);
void DestructWidget_02012898(SceneSprite *);
void DestructWidgetList_02012908(SceneList *);
void DestroySceneWidgetResources(SceneBase *);
void DestructTextLabel(void *);
void DestroyWidgetPanelMembers(void *);
void OperatorDelete_02002878(void *);

/* The deleting destructor of a complete SceneBase: restores the three
 * vtables, frees the loaded resources (DestroySceneWidgetResources), runs
 * the member destructors in reverse order (each SceneWidget's sound handle,
 * then its motion), the stream base's, and frees the object. */
void *DeleteSceneBase(SceneBase *scene) {
    *(void **)scene = target_020c1998;
    *(void **)((unsigned char *)scene + sizeof(SceneBase)) = target_020c1a68;
    scene->control.vtable = target_020c19f8;
    DestroySceneWidgetResources(scene);
    DestructTextLabel(scene->messageWindow);
    DestructImageBufferC(scene->barTilemap);
    DestructImageBuffer(&scene->barImages[1]);
    DestructImageBuffer(&scene->barImages[0]);
    DestroyWidgetPanelMembers(scene->panel);
    DestroySoundHandle(scene->widgets[2].sound);
    DestroyMemberAt20(scene->widgets[2].motion);
    DestroySoundHandle(scene->widgets[1].sound);
    DestroyMemberAt20(scene->widgets[1].motion);
    DestroySoundHandle(scene->widgets[0].sound);
    DestroyMemberAt20(scene->widgets[0].motion);
    DestructWidget_02012898(&scene->promptButtons[6]);
    DestructWidget_02012898(&scene->promptButtons[5]);
    DestructWidget_02012898(&scene->promptButtons[4]);
    DestructWidget_02012898(&scene->promptButtons[3]);
    DestructWidget_02012898(&scene->promptButtons[2]);
    DestructWidget_02012898(&scene->promptButtons[1]);
    DestructWidget_02012898(&scene->promptButtons[0]);
    DestructWidgetList_02012908(&scene->promptList);
    DestroySoundHandle(scene->sounds[1]);
    DestroySoundHandle(scene->sounds[0]);
    DestructWidgetList_02011b80(&scene->control);
    ConstructVirtualBaseWithVtt(scene, &target_020c1628);
    OperatorDelete_02002878(scene);
    return scene;
}
