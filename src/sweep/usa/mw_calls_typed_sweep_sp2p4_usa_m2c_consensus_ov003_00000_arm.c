/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructStudioScene ov003_021de5d8_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteStudioScene ov003_021de694_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestroySceneObject target_02045da8
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructSceneBase target_0203553c
#define ShutdownStudioScene target_021def6c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/diy_studio.h"

void DestructWidgetList_02012908(SceneList *list);
void DestroySceneObject(MenuMask *window);
/* The vtables: data_ov003_021dfbbc (the scene), 021dfc1c (its control at
 * 0x38), 021dfc8c (the resource handle at 0x4C68); 021dfa6c is the table
 * the scene base takes. */
extern int target_021dfa6c;
extern int target_021dfbbc;
extern int target_021dfc1c;
extern int target_021dfc8c;
void DestroySoundHandle(void *sound);
void DestroyMemberAt20(void *motion);
void DestructWidget_02012898(void *sprite);
void *DestructSceneBase(void *scene, void *vtables);
void OperatorDelete_02002878(void *block);
void DestroyArray(void *array, int count, int size, void *destructor);
void ShutdownStudioScene(DiyStudio *studio);

/* The studio scene's destructor: frees what the scene loaded, then its
 * members in reverse order of construction, then the scene base. */
void *DestructStudioScene(DiyStudio *studio) {
    *(int **)&studio->base.vtable = &target_021dfbbc;
    *(int **)&studio->virtualBaseVtable = &target_021dfc8c;
    *(int **)&studio->base.control.vtable = &target_021dfc1c;
    ShutdownStudioScene(studio);
    DestroySceneObject(&studio->speech);
    DestroySoundHandle(studio->fade.sound);
    DestroyMemberAt20(studio->fade.motion);
    DestroyArray(studio->infoSprites, STUDIO_INFO_SPRITES, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&studio->infoList);
    DestroyArray(studio->buttons, STUDIO_BUTTONS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&studio->buttonList);
    DestructSceneBase(studio, &target_021dfa6c);
    return studio;
}

/* The deleting destructor: the same, then frees the scene. */
void *DeleteStudioScene(DiyStudio *studio) {
    *(int **)&studio->base.vtable = &target_021dfbbc;
    *(int **)&studio->virtualBaseVtable = &target_021dfc8c;
    *(int **)&studio->base.control.vtable = &target_021dfc1c;
    ShutdownStudioScene(studio);
    DestroySceneObject(&studio->speech);
    DestroySoundHandle(studio->fade.sound);
    DestroyMemberAt20(studio->fade.motion);
    DestroyArray(studio->infoSprites, STUDIO_INFO_SPRITES, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&studio->infoList);
    DestroyArray(studio->buttons, STUDIO_BUTTONS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&studio->buttonList);
    DestructSceneBase(studio, &target_021dfa6c);
    OperatorDelete_02002878(studio);
    return studio;
}
