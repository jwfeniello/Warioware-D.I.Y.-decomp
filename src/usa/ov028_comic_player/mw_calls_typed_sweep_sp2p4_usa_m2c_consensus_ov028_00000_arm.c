/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructComicPlayer ov028_021de67c_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteComicPlayer ov028_021de7a8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define DestructActiveMessage target_02012838
#define DestructMotion target_0200cd04
#define __cxa_vec_cleanup target_020b6020
#define DestructPalette target_0200794c
#define vtable_CMPlay_021dfcb4 target_021dfcb4
#define vtable_CMPlay target_021dfd14
#define vtable_CMPlay_021dfd84 target_021dfd84
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructSceneBase target_0203553c
#define ReleaseComicPlayerResources target_021df180
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/comic_player.h"

void *DestructPalette(void *);
void *DestructActiveMessage(ComicText *);
void *DestructDisplayContainer(SceneList *);
/* The vtables, as in SceneConstructor_021de508. */
extern int target_021dfaac;
extern int vtable_CMPlay_021dfcb4;
extern int vtable_CMPlay;
extern int vtable_CMPlay_021dfd84;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void ReleaseComicPlayerResources(ComicPlayer *);

/* The scene destructor: releases the buffers, then destroys the members
 * in the reverse order of SceneConstructor_021de508 and the scene base. */
ComicPlayer *DestructComicPlayer(ComicPlayer *scene) {
    scene->base.vtable = &vtable_CMPlay_021dfcb4;
    scene->resourceVtable = &vtable_CMPlay_021dfd84;
    *(int **)&scene->base.control = &vtable_CMPlay;
    ReleaseComicPlayerResources(scene);
    DestructSoundPlayer(scene->sound);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructActiveMessage(&scene->subtitleText);
    DestructActiveMessage(&scene->titleText);
    DestructDisplayContainer(&scene->list2EC8);
    DestructSprite(&scene->transferCount);
    DestructSprite(&scene->pageNumber);
    DestructSoundPlayer(scene->widget2B20.sound);
    DestructMotion(scene->widget2B20.motion);
    __cxa_vec_cleanup(scene->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->buttonList);
    __cxa_vec_cleanup(&scene->titleSprite, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->titleList);
    DestructPalette(&scene->palette);
    DestructTilemap(scene->frameTilemap);
    DestructImageBuffer(&scene->canvas);
    DestructSceneBase(scene, &target_021dfaac);
    return scene;
}

/* The deleting destructor: as DestructComicPlayer, then frees the scene. */
ComicPlayer *DeleteComicPlayer(ComicPlayer *scene) {
    scene->base.vtable = &vtable_CMPlay_021dfcb4;
    scene->resourceVtable = &vtable_CMPlay_021dfd84;
    *(int **)&scene->base.control = &vtable_CMPlay;
    ReleaseComicPlayerResources(scene);
    DestructSoundPlayer(scene->sound);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructActiveMessage(&scene->subtitleText);
    DestructActiveMessage(&scene->titleText);
    DestructDisplayContainer(&scene->list2EC8);
    DestructSprite(&scene->transferCount);
    DestructSprite(&scene->pageNumber);
    DestructSoundPlayer(scene->widget2B20.sound);
    DestructMotion(scene->widget2B20.motion);
    __cxa_vec_cleanup(scene->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->buttonList);
    __cxa_vec_cleanup(&scene->titleSprite, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->titleList);
    DestructPalette(&scene->palette);
    DestructTilemap(scene->frameTilemap);
    DestructImageBuffer(&scene->canvas);
    DestructSceneBase(scene, &target_021dfaac);
    OperatorDelete_02002878(scene);
    return scene;
}
