#include "wwdiy/main_menu.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov001_main_menu.h"

/* The declarations are those of the matched code: with typed prototypes
 * the last call's arguments are loaded in a different order. */
int ** DestructDisplayContainer(int **);
int ** DestructEventProc(int **);
/* The vtables: vtable_CMainMenu_021e0aa8 (the scene), 021e0b08 (its control at
 * 0x38), 021e0b78 (the virtual base at 0x44A4); 021e0690 is the table the
 * scene base takes. */
extern int target_021e0690;
extern int target_021e0aa8;
int DestructSprite(void *);
void FreeMainMenuResources(void *);

/* The main menu scene's destructor: frees what the menu loaded, then its
 * members in reverse order of construction, then the scene base. */
void *DestructMainMenuScene(MainMenu *menu) {
    *(int **)&menu->base.vtable = &target_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &vtable_CMainMenu_021e0b78;
    *(int **)&menu->base.control.vtable = &vtable_CMainMenu;
    FreeMainMenuResources(menu);
    DestructEventProc((int **)&menu->scriptPanel);
    DestructSoundPlayer(menu->fade.sound);
    DestructMotion(menu->fade.motion);
    __cxa_vec_cleanup(menu->sign, 1, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->signList);
    __cxa_vec_cleanup(menu->sprites3B74, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list3A9C);
    __cxa_vec_cleanup(menu->sprites37BC, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list36E4);
    __cxa_vec_cleanup(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->buttonList);
    DestructSoundPlayer(menu->sounds[1]);
    DestructSoundPlayer(menu->sounds[0]);
    DestructTilemap(&menu->windowTilemap);
    DestructTilemap(&menu->signTilemap);
    __cxa_vec_cleanup(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), DestructTilemap);
    __cxa_vec_cleanup(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(menu, &target_021e0690);
    return menu;
}

/* The deleting destructor: the same, then frees the scene. */
void *DeleteMainMenuScene(MainMenu *menu) {
    *(int **)&menu->base.vtable = &target_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &vtable_CMainMenu_021e0b78;
    *(int **)&menu->base.control.vtable = &vtable_CMainMenu;
    FreeMainMenuResources(menu);
    DestructEventProc((int **)&menu->scriptPanel);
    DestructSoundPlayer(menu->fade.sound);
    DestructMotion(menu->fade.motion);
    __cxa_vec_cleanup(menu->sign, 1, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->signList);
    __cxa_vec_cleanup(menu->sprites3B74, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list3A9C);
    __cxa_vec_cleanup(menu->sprites37BC, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list36E4);
    __cxa_vec_cleanup(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->buttonList);
    DestructSoundPlayer(menu->sounds[1]);
    DestructSoundPlayer(menu->sounds[0]);
    DestructTilemap(&menu->windowTilemap);
    DestructTilemap(&menu->signTilemap);
    __cxa_vec_cleanup(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), DestructTilemap);
    __cxa_vec_cleanup(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(menu, &target_021e0690);
    OperatorDelete_02002878(menu);
    return menu;
}
