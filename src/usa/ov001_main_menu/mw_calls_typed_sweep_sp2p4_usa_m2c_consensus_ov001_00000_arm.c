/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMainMenuScene ov001_021de6d8_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMainMenuScene ov001_021de844_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define DestroySoundHandle target_02005b70
#define DestructTilemap target_02008c44
#define DestructEventProc target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define FreeMainMenuResources target_021df56c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/main_menu.h"

/* The declarations are those of the matched code: with typed prototypes
 * the last call's arguments are loaded in a different order. */
int ** DestructDisplayContainer(int **);
int ** DestructEventProc(int **);
/* The vtables: data_ov001_021e0aa8 (the scene), 021e0b08 (its control at
 * 0x38), 021e0b78 (the virtual base at 0x44A4); 021e0690 is the table the
 * scene base takes. */
extern int target_021e0690;
extern int target_021e0aa8;
extern int target_021e0b08;
extern int target_021e0b78;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructSprite(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void FreeMainMenuResources(void *);

/* The main menu scene's destructor: frees what the menu loaded, then its
 * members in reverse order of construction, then the scene base. */
void *DestructMainMenuScene(MainMenu *menu) {
    *(int **)&menu->base.vtable = &target_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &target_021e0b78;
    *(int **)&menu->base.control.vtable = &target_021e0b08;
    FreeMainMenuResources(menu);
    DestructEventProc((int **)&menu->scriptPanel);
    DestroySoundHandle(menu->fade.sound);
    DestroyMemberAt20(menu->fade.motion);
    DestroyArray(menu->sign, 1, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->signList);
    DestroyArray(menu->sprites3B74, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list3A9C);
    DestroyArray(menu->sprites37BC, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list36E4);
    DestroyArray(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->buttonList);
    DestroySoundHandle(menu->sounds[1]);
    DestroySoundHandle(menu->sounds[0]);
    DestructTilemap(&menu->windowTilemap);
    DestructTilemap(&menu->signTilemap);
    DestroyArray(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), DestructTilemap);
    DestroyArray(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(menu, &target_021e0690);
    return menu;
}

/* The deleting destructor: the same, then frees the scene. */
void *DeleteMainMenuScene(MainMenu *menu) {
    *(int **)&menu->base.vtable = &target_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &target_021e0b78;
    *(int **)&menu->base.control.vtable = &target_021e0b08;
    FreeMainMenuResources(menu);
    DestructEventProc((int **)&menu->scriptPanel);
    DestroySoundHandle(menu->fade.sound);
    DestroyMemberAt20(menu->fade.motion);
    DestroyArray(menu->sign, 1, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->signList);
    DestroyArray(menu->sprites3B74, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list3A9C);
    DestroyArray(menu->sprites37BC, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->list36E4);
    DestroyArray(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer((int **)&menu->buttonList);
    DestroySoundHandle(menu->sounds[1]);
    DestroySoundHandle(menu->sounds[0]);
    DestructTilemap(&menu->windowTilemap);
    DestructTilemap(&menu->signTilemap);
    DestroyArray(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), DestructTilemap);
    DestroyArray(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(menu, &target_021e0690);
    OperatorDelete_02002878(menu);
    return menu;
}
