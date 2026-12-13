/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructComicHome ov014_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowComicGuidePose ov014_021dfd2c_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define DestructTilemap target_02008c44
#define SetSpriteAnimationIndex target_0200aa2c
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
#define gComicHomeBaseVtables target_021e2dc4
#define gComicHomeVtable target_021e3170
#define gComicHomeControlVtable target_021e31d0
#define gComicHomeVirtualBaseVtable target_021e3240
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef short s16;
typedef s32 M2C_UNK;

/* The constructors and destructors passed to ConstructArrayElements, and
 * ConstructArrayElements(array, count, size, constructor, destructor)
 * itself, are declared without prototypes and returning int: with
 * prototypes the argument loads are scheduled differently. */
int ConstructImageBuffer();
int DestructImageBuffer();
void ConstructResourceHandle(void *virtualBase);
int ConstructTilemap();
int DestructTilemap();
void SetSpriteAnimationIndex(void *image, s16 animation);
void ConstructMenuControlBaseB(SceneList *list);
int ConstructWidgetList_02011758();
void InitCallbackWidget(ComicTabGroup *group);
void ConstructListControl(SceneFade *fade);
int DestructWidget_02012898();
void InitWidgetArray(ComicPreviewView *view);
void ConstructSceneBase(void *scene, void *vtables);
void ConstructPromptSprite(MenuPromptSprite *window);
void ConstructKeyboard(Keyboard *keyboard);
void ConstructMask(void *text);
void ConstructEventProc(ComicScript *script);
int ConstructArrayElements();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_020129c0();
/* The vtables: the table passed to the scene base, the scene's, its virtual
 * base's and its control's. */
extern M2C_UNK gComicHomeBaseVtables;
extern M2C_UNK gComicHomeVtable;
extern M2C_UNK gComicHomeControlVtable;
extern M2C_UNK gComicHomeVirtualBaseVtable;
extern s32 gComicGuidePose;

/* The constructor: the virtual base first, then the scene base and the
 * members in layout order. No panel is being copied (copySource -1). */
ComicHome *ConstructComicHome(ComicHome *home) {
    ConstructResourceHandle(&home->virtualBase);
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
    InitCallbackWidget(&home->tabGroup);
    ConstructArrayElements(home->tabs, COMIC_HOME_TABS, sizeof(ComicTab), ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(&home->menuList);
    ConstructArrayElements(home->menuButtons, COMIC_MENU_BUTTONS, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->emptyList);
    ConstructArrayElements(home->emptyButtons, 2, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->panelButtonList);
    ConstructArrayElements(home->panelButtons, 3, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->copyList);
    ConstructArrayElements(home->copyButtons, 2, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->panelList);
    ConstructArrayElements(home->panelSprites, COMIC_PANEL_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->titleList);
    ConstructArrayElements(home->titleSprites, 2, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->importList);
    ConstructArrayElements(home->importSprites, COMIC_IMPORT_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->headerList);
    ConstructArrayElements(home->headerSprites, COMIC_HEADER_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->guideList);
    ConstructArrayElements(&home->guide, 1, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(&home->savingWindow);
    ConstructListControl(&home->fade);
    ConstructWidgetList_02011758(&home->scriptSprite);
    ConstructMask(&home->scriptText);
    ConstructEventProc(&home->script);
    InitWidgetArray(&home->previewView);
    ConstructKeyboard(&home->keyboard);
    home->sprites.files[0] = 0;
    home->sprites.files[1] = 0;
    home->sprites.palette = 0;
    home->sprites.characters = 0;
    home->copySource = -1;
    home->shownPanel = 0;
    return home;
}

/* The guide's `done` after it slid in (COMIC_CB_GUIDE_ARRIVED, proposed
 * ShowGuidePose): shows the tab's pose unless gComicGuidePose is 0, and
 * sets bit 0 of the guide's motion byte 8 (+0x2C; meaning unknown). */
void ShowComicGuidePose(ComicHome *home) {
    if (gComicGuidePose != 0) {
        SetSpriteAnimationIndex(home->guide.image, (s16) (gComicGuidePose + COMIC_GUIDE_ANIMATION));
    }
    home->guide.motion[8] = (home->guide.motion[8] & ~1) | 1;
}
