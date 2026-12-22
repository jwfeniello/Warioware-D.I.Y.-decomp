#include "wwdiy/diy_studio.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/ov003_diy_studio.h"

void DestructDisplayContainer(SceneList *list);
void DestructMask(MenuMask *window);
/* The vtables: vtable_CHouse_021dfbbc (the scene), 021dfc1c (its control at
 * 0x38), 021dfc8c (the resource handle at 0x4C68); 021dfa6c is the table
 * the scene base takes. */
extern int target_021dfa6c;
extern int target_021dfbbc;
void DestructSoundPlayer(void *sound);
void DestructMotion(void *motion);
void DestructSprite(void *sprite);
void OperatorDelete_02002878(void *block);
void ShutdownStudioScene(DiyStudio *studio);

/* The studio scene's destructor: frees what the scene loaded, then its
 * members in reverse order of construction, then the scene base. */
void *DestructStudioScene(DiyStudio *studio) {
    *(int **)&studio->base.vtable = &target_021dfbbc;
    *(int **)&studio->virtualBaseVtable = &vtable_CHouse_021dfc8c;
    *(int **)&studio->base.control.vtable = &vtable_CHouse;
    ShutdownStudioScene(studio);
    DestructMask(&studio->speech);
    DestructSoundPlayer(studio->fade.sound);
    DestructMotion(studio->fade.motion);
    __cxa_vec_cleanup(studio->infoSprites, STUDIO_INFO_SPRITES, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&studio->infoList);
    __cxa_vec_cleanup(studio->buttons, STUDIO_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&studio->buttonList);
    DestructSceneBase(studio, &target_021dfa6c);
    return studio;
}

/* The deleting destructor: the same, then frees the scene. */
void *DeleteStudioScene(DiyStudio *studio) {
    *(int **)&studio->base.vtable = &target_021dfbbc;
    *(int **)&studio->virtualBaseVtable = &vtable_CHouse_021dfc8c;
    *(int **)&studio->base.control.vtable = &vtable_CHouse;
    ShutdownStudioScene(studio);
    DestructMask(&studio->speech);
    DestructSoundPlayer(studio->fade.sound);
    DestructMotion(studio->fade.motion);
    __cxa_vec_cleanup(studio->infoSprites, STUDIO_INFO_SPRITES, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&studio->infoList);
    __cxa_vec_cleanup(studio->buttons, STUDIO_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&studio->buttonList);
    DestructSceneBase(studio, &target_021dfa6c);
    OperatorDelete_02002878(studio);
    return studio;
}
