/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMusicArrangeScene ov013_021de4e0_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define InitSoundHandle target_02005b54
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define DestroySoundHandle target_02005b70
#define DestructTilemap target_02008c44
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
/* NAMES END */
#include "wwdiy/record_home.h"

/* Old-style declarations returning int, as the matched source had them
 * (implicit int): declared void, the calls are scheduled differently. */
int ConstructImageBuffer();
int ConstructResourceHandle();
int InitSoundHandle();
int DestroySoundHandle();
int ConstructTilemap();
int DestructTilemap();
int ConstructMenuControlBaseB();
int ConstructWidgetList_02011758();
int InitCallbackWidget();
int ConstructListControl();
int DestructWidget_02012898();
int ConstructTempoTiming();
int ConstructSceneBase();
int ConstructPromptSprite();
int ConstructKeyboard();
int ConstructMask();
int ConstructEventProc();
int ConstructArrayElements();
int ConstructDerivedObject();
int DestructWidget_020129c0();
/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase constructor. */
extern int target_021e358c;
extern int target_021e3878;
extern int target_021e38d8;
extern int target_021e3948;

/* The scene's constructor (class CRTHome): the virtual base first, then
 * the scene base, the vtables, and the members in layout order; clears
 * the sprite files, the page and the playing flag. */
void *ConstructMusicArrangeScene(RecordHome *home) {
    ConstructResourceHandle(&home->virtualBase);
    ConstructSceneBase(home, &target_021e358c);
    home->base.vtable = &target_021e3878;
    home->virtualBase = &target_021e3948;
    home->base.control.vtable = &target_021e38d8;
    ConstructImageBuffer(&home->windowImage);
    ConstructTilemap(home->windowFrame);
    ConstructTilemap(home->windowFrameAlt);
    ConstructArrayElements(home->pageBackgrounds, RECORD_HOME_PAGES, sizeof(home->pageBackgrounds[0]),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(home->trackSounds, MUSIC_MELODIC_TRACKS, sizeof(MusicSound),
                           InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(&home->rhythmSound);
    InitSoundHandle(&home->effectSound);
    InitSoundHandle(&home->sound2580);
    InitCallbackWidget(&home->pageTabGroup);
    ConstructArrayElements(home->pageTabs, RECORD_HOME_PAGES, sizeof(RecordHomeTab),
                           ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(&home->menuList);
    ConstructArrayElements(home->menuButtons, RECORD_HOME_MENU_BUTTONS, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->barList);
    ConstructArrayElements(home->bars, RECORD_HOME_BARS, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->titleList);
    ConstructArrayElements(home->titleSprites, 2, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->makeList);
    ConstructArrayElements(&home->makeButton, 1, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->editList);
    ConstructArrayElements(home->editButtons, 2, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->nameList);
    ConstructArrayElements(&home->nameButton, 1, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->topList);
    ConstructArrayElements(home->topSprites, RECORD_HOME_TOP_SPRITES, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->timeList);
    ConstructArrayElements(home->timeDigits, RECORD_HOME_TIME_DIGITS, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&home->patternList);
    ConstructArrayElements(home->patternSprites, RECORD_HOME_PATTERN_SPRITES, sizeof(RecordHomeSprite),
                           ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(&home->savingWindow);
    ConstructListControl(&home->fade);
    ConstructWidgetList_02011758(&home->scriptSprite);
    ConstructMask(&home->scriptText);
    ConstructEventProc(&home->script);
    ConstructKeyboard(&home->keyboard);
    ConstructTempoTiming(&home->timing);
    home->sprites.files[0] = 0;
    home->sprites.files[1] = 0;
    home->sprites.palette = 0;
    home->sprites.characters = 0;
    home->page = RECORD_HOME_PAGE_SONG;
    home->playing = 0;
    return home;
}
