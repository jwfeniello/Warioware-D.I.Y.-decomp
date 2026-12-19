/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructComicHome ov014_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowComicGuidePose ov014_021dfd2c_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructSpriteB target_02011758
#define ConstructDisplayContainerB target_0200feb4
#define DestructSprite target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructTask target_0200138c
#define DestructTilemap target_02008c44
#define SetSpriteAnimationIndex target_0200aa2c
#define ConstructRadioButtonContainer target_02011bc0
#define ConstructDisplayFade target_02011f90
#define InitTileLayer target_0201683c
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructDisplayButton target_02011b58
#define DestructDisplayButton target_020129c0
#define gComicHomeBaseVtables target_021e2dc4
#define gComicHomeVtable target_021e3170
#define gComicHomeControlVtable target_021e31d0
#define gComicHomeVirtualBaseVtable target_021e3240
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef short s16;

/* The constructors and destructors passed to ConstructArrayElements, and
 * ConstructArrayElements(array, count, size, constructor, destructor)
 * itself, are declared without prototypes and returning int: with
 * prototypes the argument loads are scheduled differently. */
int ConstructImageBuffer();
int DestructImageBuffer();
void ConstructTask(void *virtualBase);
int ConstructTilemap();
int DestructTilemap();
void SetSpriteAnimationIndex(void *image, s16 animation);
void ConstructDisplayContainerB(SceneList *list);
int ConstructSpriteB();
void ConstructRadioButtonContainer(ComicTabGroup *group);
void ConstructDisplayFade(SceneFade *fade);
int DestructSprite();
void InitTileLayer(ComicPreviewView *view);
void ConstructSceneBase(void *scene, void *vtables);
void ConstructSavingWindow(MenuPromptSprite *window);
void ConstructKeyboard(Keyboard *keyboard);
void ConstructMask(void *text);
void ConstructEventProc(ComicScript *script);
int ConstructArrayElements();
s32 ConstructDisplayButton();
s32 DestructDisplayButton();
/* The vtables: the table passed to the scene base, the scene's, its virtual
 * base's and its control's. */
extern s32 gComicHomeBaseVtables;
extern s32 gComicHomeVtable;
extern s32 gComicHomeControlVtable;
extern s32 gComicHomeVirtualBaseVtable;
extern s32 gComicGuidePose;

/* The constructor: the virtual base first, then the scene base and the
 * members in layout order. No panel is being copied (copySource -1). */
ComicHome *ConstructComicHome(ComicHome *home) {
    ConstructTask(&home->virtualBase);
    ConstructSceneBase(home, &gComicHomeBaseVtables);
    home->base.vtable = &gComicHomeVtable;
    home->virtualBase = &gComicHomeVirtualBaseVtable;
    home->base.control.vtable = &gComicHomeControlVtable;
    ConstructImageBuffer(&home->windowImage);
    ConstructImageBuffer(&home->preview);
    ConstructArrayElements(home->thumbnails, COMIC_HOME_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructTilemap(home->previewFrame);
    ConstructArrayElements(home->tabBackgrounds, COMIC_HOME_TABS, sizeof(home->tabBackgrounds[0]), ConstructTilemap, DestructTilemap);
    ConstructTilemap(home->windowFrame);
    ConstructTilemap(home->windowFrameAlt);
    ConstructRadioButtonContainer(&home->tabGroup);
    ConstructArrayElements(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), ConstructDisplayButton, DestructDisplayButton);
    ConstructDisplayContainerB(&home->menuList);
    ConstructArrayElements(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->emptyList);
    ConstructArrayElements(home->emptyButtons, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->panelButtonList);
    ConstructArrayElements(home->panelButtons, 3, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->copyList);
    ConstructArrayElements(home->copyButtons, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->panelList);
    ConstructArrayElements(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->titleList);
    ConstructArrayElements(home->titleSprites, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->importList);
    ConstructArrayElements(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->headerList);
    ConstructArrayElements(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->guideList);
    ConstructArrayElements(&home->guide, 1, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSavingWindow(&home->savingWindow);
    ConstructDisplayFade(&home->fade);
    ConstructSpriteB(&home->scriptSprite);
    ConstructMask(&home->scriptText);
    ConstructEventProc(&home->script);
    InitTileLayer(&home->previewView);
    ConstructKeyboard(&home->keyboard);
    home->sprites.files[0] = 0;
    home->sprites.files[1] = 0;
    home->sprites.cells = 0;
    home->sprites.animations = 0;
    home->copySource = -1;
    home->shownPanel = 0;
    return home;
}

/* The guide's `done` after it slid in (COMIC_CB_GUIDE_ARRIVED): shows the
 * tab's pose unless gComicGuidePose is 0, and starts the guide's animation
 * (bit 0 of MenuSprite.motionFlags). */
void ShowComicGuidePose(ComicHome *home) {
    if (gComicGuidePose != 0) {
        SetSpriteAnimationIndex(home->guide.image, (gComicGuidePose + COMIC_GUIDE_ANIMATION));
    }
    home->guide.motionFlags = (home->guide.motionFlags & ~1) | 1;
}
