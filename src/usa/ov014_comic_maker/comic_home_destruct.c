#include "wwdiy/comic_home.h"
typedef int s32;

/* The vtables: of the scene, of its virtual base, of its control, and the
 * table passed to the scene base. */
extern s32 gComicHomeVtable;
extern s32 gComicHomeVirtualBaseVtable;
extern s32 gComicHomeControlVtable;
extern s32 gComicHomeBaseVtables;
void *DestructDisplayContainer(void *list);
void *DestructKeyboard(Keyboard *keyboard);
void *DestructMask(void *text);
void *DestructEventProc(ComicScript *script);
s32 DestructSoundPlayer(void *sound);
s32 DestructMotion(void *motion);
s32 DestructSprite(void *sprite);
s32 DestructDisplayButton(void *tab);
s32 DestructRadioButtonContainer(void *group);
s32 DestructSavingWindow(void *window);
void *DestructImageBuffer(void *image);
void *DestructTilemap(void *tilemap);
void *DestructSceneBase(void *scene, void *vtables);
void OperatorDelete_02002878(void *block);
void __cxa_vec_cleanup(void *array, s32 count, s32 size, void *destructor);
void ReleaseComicHomeResources(ComicHome *home);

/* The destructor: releases the screen's resources and destroys the members
 * in the reverse order of the constructor, then the scene base. */
void *DestructComicHome(ComicHome *home) {
    home->base.vtable = &gComicHomeVtable;
    home->virtualBase = &gComicHomeVirtualBaseVtable;
    home->base.control.vtable = &gComicHomeControlVtable;
    ReleaseComicHomeResources(home);
    DestructKeyboard(&home->keyboard);
    DestructEventProc(&home->script);
    DestructMask(&home->scriptText);
    DestructSprite(&home->scriptSprite);
    DestructSoundPlayer(home->fade.sound);
    DestructMotion(home->fade.motion);
    DestructSavingWindow(&home->savingWindow);
    __cxa_vec_cleanup(&home->guide, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->guideList);
    __cxa_vec_cleanup(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->headerList);
    __cxa_vec_cleanup(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->importList);
    __cxa_vec_cleanup(home->titleSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->titleList);
    __cxa_vec_cleanup(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->panelList);
    __cxa_vec_cleanup(home->copyButtons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->copyList);
    __cxa_vec_cleanup(home->panelButtons, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->panelButtonList);
    __cxa_vec_cleanup(home->emptyButtons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->emptyList);
    __cxa_vec_cleanup(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->menuList);
    __cxa_vec_cleanup(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), DestructDisplayButton);
    DestructRadioButtonContainer(&home->tabGroup);
    DestructTilemap(home->windowFrameAlt);
    DestructTilemap(home->windowFrame);
    __cxa_vec_cleanup(home->tabBackgrounds, COMIC_HOME_TABS, sizeof(home->tabBackgrounds[0]), DestructTilemap);
    DestructTilemap(home->previewFrame);
    __cxa_vec_cleanup(home->thumbnails, COMIC_HOME_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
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
    DestructKeyboard(&home->keyboard);
    DestructEventProc(&home->script);
    DestructMask(&home->scriptText);
    DestructSprite(&home->scriptSprite);
    DestructSoundPlayer(home->fade.sound);
    DestructMotion(home->fade.motion);
    DestructSavingWindow(&home->savingWindow);
    __cxa_vec_cleanup(&home->guide, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->guideList);
    __cxa_vec_cleanup(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->headerList);
    __cxa_vec_cleanup(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->importList);
    __cxa_vec_cleanup(home->titleSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->titleList);
    __cxa_vec_cleanup(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->panelList);
    __cxa_vec_cleanup(home->copyButtons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->copyList);
    __cxa_vec_cleanup(home->panelButtons, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->panelButtonList);
    __cxa_vec_cleanup(home->emptyButtons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->emptyList);
    __cxa_vec_cleanup(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&home->menuList);
    __cxa_vec_cleanup(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), DestructDisplayButton);
    DestructRadioButtonContainer(&home->tabGroup);
    DestructTilemap(home->windowFrameAlt);
    DestructTilemap(home->windowFrame);
    __cxa_vec_cleanup(home->tabBackgrounds, COMIC_HOME_TABS, sizeof(home->tabBackgrounds[0]), DestructTilemap);
    DestructTilemap(home->previewFrame);
    __cxa_vec_cleanup(home->thumbnails, COMIC_HOME_PANELS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&home->preview);
    DestructImageBuffer(&home->windowImage);
    DestructSceneBase(home, &gComicHomeBaseVtables);
    OperatorDelete_02002878(home);
    return home;
}
