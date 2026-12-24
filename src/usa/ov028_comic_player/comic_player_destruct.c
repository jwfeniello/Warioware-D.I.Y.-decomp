#include "wwdiy/comic_player.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov028_comic_player.h"

void *DestructActiveMessage(ComicText *);
void *DestructDisplayContainer(SceneList *);
/* The vtables, as in SceneConstructor_021de508. */
extern int target_021dfaac;
int DestructSprite(void *);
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
    DestructDisplayContainer((SceneList *)&scene->list2EC8);
    DestructSprite(&scene->transferCount);
    DestructSprite(&scene->pageNumber);
    DestructSoundPlayer(scene->widget2B20.sound);
    DestructMotion(scene->widget2B20.motion);
    __cxa_vec_cleanup(scene->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer((SceneList *)&scene->buttonList);
    __cxa_vec_cleanup(&scene->titleSprite, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer((SceneList *)&scene->titleList);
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
    DestructDisplayContainer((SceneList *)&scene->list2EC8);
    DestructSprite(&scene->transferCount);
    DestructSprite(&scene->pageNumber);
    DestructSoundPlayer(scene->widget2B20.sound);
    DestructMotion(scene->widget2B20.motion);
    __cxa_vec_cleanup(scene->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer((SceneList *)&scene->buttonList);
    __cxa_vec_cleanup(&scene->titleSprite, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer((SceneList *)&scene->titleList);
    DestructPalette(&scene->palette);
    DestructTilemap(scene->frameTilemap);
    DestructImageBuffer(&scene->canvas);
    DestructSceneBase(scene, &target_021dfaac);
    OperatorDelete_02002878(scene);
    return scene;
}
