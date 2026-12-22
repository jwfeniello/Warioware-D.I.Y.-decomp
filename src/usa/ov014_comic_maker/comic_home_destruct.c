#include "wwdiy/comic_home.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov014_comic_maker.h"
typedef int s32;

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
