/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructComicPlayer ov028_021de67c_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteComicPlayer ov028_021de7a8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructControlWithVirtualCleanup target_02012838
#define DestroyMemberAt20 target_0200cd04
#define DestroyArray target_020b6020
#define DestructPaletteResource target_0200794c
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructSceneBase target_0203553c
#define ReleaseComicPlayerResources target_021df180
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/comic_player.h"

void *DestructPaletteResource(void *);
void *DestructControlWithVirtualCleanup(ComicText *);
void *DestructWidgetList_02012908(SceneList *);
/* The vtables, as in SceneConstructor_021de508. */
extern int target_021dfaac;
extern int target_021dfcb4;
extern int target_021dfd14;
extern int target_021dfd84;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void ReleaseComicPlayerResources(ComicPlayer *);

/* The scene destructor: releases the buffers, then destroys the members
 * in the reverse order of SceneConstructor_021de508 and the scene base. */
ComicPlayer *DestructComicPlayer(ComicPlayer *scene) {
    scene->base.vtable = &target_021dfcb4;
    scene->resourceVtable = &target_021dfd84;
    *(int **)&scene->base.control = &target_021dfd14;
    ReleaseComicPlayerResources(scene);
    DestroySoundHandle(scene->sound);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructControlWithVirtualCleanup(&scene->subtitleText);
    DestructControlWithVirtualCleanup(&scene->titleText);
    DestructWidgetList_02012908(&scene->list2EC8);
    DestructWidget_02012898(&scene->transferCount);
    DestructWidget_02012898(&scene->pageNumber);
    DestroySoundHandle(scene->widget2B20.sound);
    DestroyMemberAt20(scene->widget2B20.motion);
    DestroyArray(scene->buttons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->buttonList);
    DestroyArray(&scene->titleSprite, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->titleList);
    DestructPaletteResource(&scene->palette);
    DestructTilemap(scene->frameTilemap);
    DestructImageBuffer(&scene->canvas);
    DestructSceneBase(scene, &target_021dfaac);
    return scene;
}

/* The deleting destructor: as DestructComicPlayer, then frees the scene. */
ComicPlayer *DeleteComicPlayer(ComicPlayer *scene) {
    scene->base.vtable = &target_021dfcb4;
    scene->resourceVtable = &target_021dfd84;
    *(int **)&scene->base.control = &target_021dfd14;
    ReleaseComicPlayerResources(scene);
    DestroySoundHandle(scene->sound);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructControlWithVirtualCleanup(&scene->subtitleText);
    DestructControlWithVirtualCleanup(&scene->titleText);
    DestructWidgetList_02012908(&scene->list2EC8);
    DestructWidget_02012898(&scene->transferCount);
    DestructWidget_02012898(&scene->pageNumber);
    DestroySoundHandle(scene->widget2B20.sound);
    DestroyMemberAt20(scene->widget2B20.motion);
    DestroyArray(scene->buttons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->buttonList);
    DestroyArray(&scene->titleSprite, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->titleList);
    DestructPaletteResource(&scene->palette);
    DestructTilemap(scene->frameTilemap);
    DestructImageBuffer(&scene->canvas);
    DestructSceneBase(scene, &target_021dfaac);
    OperatorDelete_02002878(scene);
    return scene;
}
