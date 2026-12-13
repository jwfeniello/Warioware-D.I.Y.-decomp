/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructComicHome ov014_021de804_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructComicHomeDeleting ov014_021dea80_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define gComicHomeVtable target_021e3170
#define gComicHomeVirtualBaseVtable target_021e3240
#define gComicHomeControlVtable target_021e31d0
#define gComicHomeBaseVtables target_021e2dc4
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define ReleaseComicHomeResources target_021dfc24
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef s32 M2C_UNK;

/* The vtables: of the scene, of its virtual base, of its control, and the
 * table passed to the scene base. */
extern M2C_UNK gComicHomeVtable;
extern M2C_UNK gComicHomeVirtualBaseVtable;
extern M2C_UNK gComicHomeControlVtable;
extern M2C_UNK gComicHomeBaseVtables;
void *DestructWidgetList_02012908(void *list);
void *DestructMenuWidget(Keyboard *keyboard);
void *DestroySceneObject(void *text);
void *DestructTextPanel(ComicScript *script);
s32 DestroySoundHandle(void *sound);
s32 DestroyMemberAt20(void *motion);
s32 DestructWidget_02012898(void *sprite);
s32 DestructWidget_020129c0(void *tab);
s32 DestructWidgetBase_02012a18(void *group);
s32 DestructWidget_0203a420(void *window);
void *DestructImageBuffer(void *image);
void *DestructTilemap(void *tilemap);
void *DestructSceneBase(void *scene, void *vtables);
void OperatorDelete_02002878(void *block);
void DestroyArray(void *array, s32 count, s32 size, void *destructor);
void ReleaseComicHomeResources(ComicHome *home);

/* The destructor: releases the screen's resources and destroys the members
 * in the reverse order of the constructor, then the scene base. */
void *DestructComicHome(ComicHome *home) {
    home->base.vtable = &gComicHomeVtable;
    home->virtualBase = &gComicHomeVirtualBaseVtable;
    home->base.control.vtable = &gComicHomeControlVtable;
    ReleaseComicHomeResources(home);
    DestructMenuWidget(&home->keyboard);
    DestructTextPanel(&home->script);
    DestroySceneObject(&home->scriptText);
    DestructWidget_02012898(&home->scriptSprite);
    DestroySoundHandle(home->fade.sound);
    DestroyMemberAt20(home->fade.motion);
    DestructWidget_0203a420(&home->savingWindow);
    DestroyArray(&home->guide, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->guideList);
    DestroyArray(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->headerList);
    DestroyArray(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->importList);
    DestroyArray(home->titleSprites, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->titleList);
    DestroyArray(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->panelList);
    DestroyArray(home->copyButtons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->copyList);
    DestroyArray(home->panelButtons, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->panelButtonList);
    DestroyArray(home->emptyButtons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->emptyList);
    DestroyArray(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->menuList);
    DestroyArray(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&home->tabGroup);
    DestructTilemap(home->windowFrameAlt);
    DestructTilemap(home->windowFrame);
    DestroyArray(home->tabBackgrounds, COMIC_HOME_TABS, sizeof(home->tabBackgrounds[0]), DestructTilemap);
    DestructTilemap(home->previewFrame);
    DestroyArray(home->thumbnails, COMIC_HOME_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&home->preview);
    DestructImageBuffer(&home->windowImage);
    DestructSceneBase(home, &gComicHomeBaseVtables);
    return home;
}

/* The deleting destructor: the same, then frees the scene. */
void *DestructComicHomeDeleting(ComicHome *home) {
    home->base.vtable = &gComicHomeVtable;
    home->virtualBase = &gComicHomeVirtualBaseVtable;
    home->base.control.vtable = &gComicHomeControlVtable;
    ReleaseComicHomeResources(home);
    DestructMenuWidget(&home->keyboard);
    DestructTextPanel(&home->script);
    DestroySceneObject(&home->scriptText);
    DestructWidget_02012898(&home->scriptSprite);
    DestroySoundHandle(home->fade.sound);
    DestroyMemberAt20(home->fade.motion);
    DestructWidget_0203a420(&home->savingWindow);
    DestroyArray(&home->guide, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->guideList);
    DestroyArray(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->headerList);
    DestroyArray(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->importList);
    DestroyArray(home->titleSprites, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->titleList);
    DestroyArray(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->panelList);
    DestroyArray(home->copyButtons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->copyList);
    DestroyArray(home->panelButtons, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->panelButtonList);
    DestroyArray(home->emptyButtons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->emptyList);
    DestroyArray(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&home->menuList);
    DestroyArray(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&home->tabGroup);
    DestructTilemap(home->windowFrameAlt);
    DestructTilemap(home->windowFrame);
    DestroyArray(home->tabBackgrounds, COMIC_HOME_TABS, sizeof(home->tabBackgrounds[0]), DestructTilemap);
    DestructTilemap(home->previewFrame);
    DestroyArray(home->thumbnails, COMIC_HOME_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&home->preview);
    DestructImageBuffer(&home->windowImage);
    DestructSceneBase(home, &gComicHomeBaseVtables);
    OperatorDelete_02002878(home);
    return home;
}
