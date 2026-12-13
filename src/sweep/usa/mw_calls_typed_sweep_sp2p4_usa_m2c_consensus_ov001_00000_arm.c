/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMainMenuScene ov001_021de6d8_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMainMenuScene ov001_021de844_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestructTilemap target_02008c44
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define FreeMainMenuResources target_021df56c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/main_menu.h"

/* The declarations are those of the matched code: with typed prototypes
 * the last call's arguments are loaded in a different order. */
typedef int M2C_UNK;
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
/* The vtables: data_ov001_021e0aa8 (the scene), 021e0b08 (its control at
 * 0x38), 021e0b78 (the virtual base at 0x44A4); 021e0690 is the table the
 * scene base takes. */
extern M2C_UNK target_021e0690;
extern M2C_UNK target_021e0aa8;
extern M2C_UNK target_021e0b08;
extern M2C_UNK target_021e0b78;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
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
    DestructTextPanel((M2C_UNK **)&menu->scriptPanel);
    DestroySoundHandle(menu->fade.sound);
    DestroyMemberAt20(menu->fade.motion);
    DestroyArray(menu->sign, 1, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->signList);
    DestroyArray(menu->sprites3B74, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->list3A9C);
    DestroyArray(menu->sprites37BC, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->list36E4);
    DestroyArray(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->buttonList);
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
    DestructTextPanel((M2C_UNK **)&menu->scriptPanel);
    DestroySoundHandle(menu->fade.sound);
    DestroyMemberAt20(menu->fade.motion);
    DestroyArray(menu->sign, 1, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->signList);
    DestroyArray(menu->sprites3B74, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->list3A9C);
    DestroyArray(menu->sprites37BC, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->list36E4);
    DestroyArray(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&menu->buttonList);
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
