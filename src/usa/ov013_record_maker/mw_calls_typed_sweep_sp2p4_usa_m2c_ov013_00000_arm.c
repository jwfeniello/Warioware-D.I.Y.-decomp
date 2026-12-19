/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMusicArrangeScene ov013_021de4e0_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructSpriteB target_02011758
#define ConstructDisplayContainerB target_0200feb4
#define DestructSprite target_02012898
#define ConstructSoundPlayer target_02005b54
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
#define DestructSoundPlayer target_02005b70
#define DestructTilemap target_02008c44
#define ConstructRadioButtonContainer target_02011bc0
#define ConstructDisplayFade target_02011f90
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructDisplayButton target_02011b58
#define DestructDisplayButton target_020129c0
#define vtable_CRTHome_021e3878 target_021e3878
#define vtable_CRTHome target_021e38d8
#define vtable_CRTHome_021e3948 target_021e3948
/* NAMES END */
#include "wwdiy/record_home.h"

/* Old-style declarations returning int, as the matched source had them
 * (implicit int): declared void, the calls are scheduled differently. */
int ConstructImageBuffer();
int ConstructTask();
int ConstructSoundPlayer();
int DestructSoundPlayer();
int ConstructTilemap();
int DestructTilemap();
int ConstructDisplayContainerB();
int ConstructSpriteB();
int ConstructRadioButtonContainer();
int ConstructDisplayFade();
int DestructSprite();
int ConstructTempoTiming();
int ConstructSceneBase();
int ConstructSavingWindow();
int ConstructKeyboard();
int ConstructMask();
int ConstructEventProc();
int ConstructArrayElements();
int ConstructDisplayButton();
int DestructDisplayButton();
/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase constructor. */
extern int target_021e358c;
extern int vtable_CRTHome_021e3878;
extern int vtable_CRTHome;
extern int vtable_CRTHome_021e3948;

/* The scene's constructor (class CRTHome): the virtual base first, then
 * the scene base, the vtables, and the members in layout order; clears
 * the sprite files, the page and the playing flag. */
void *ConstructMusicArrangeScene(RecordHome *home) {
    ConstructTask(&home->virtualBase);
    ConstructSceneBase(home, &target_021e358c);
    home->base.vtable = &vtable_CRTHome_021e3878;
    home->virtualBase = &vtable_CRTHome_021e3948;
    home->base.control.vtable = &vtable_CRTHome;
    ConstructImageBuffer(&home->windowImage);
    ConstructTilemap(home->windowFrame);
    ConstructTilemap(home->windowFrameAlt);
    ConstructArrayElements(home->pageBackgrounds, RECORD_HOME_PAGES, sizeof(home->pageBackgrounds[0]),
                           ConstructTilemap, DestructTilemap);
    ConstructArrayElements(home->trackSounds, MUSIC_MELODIC_TRACKS, sizeof(MusicSound),
                           ConstructSoundPlayer, DestructSoundPlayer);
    ConstructSoundPlayer(&home->rhythmSound);
    ConstructSoundPlayer(&home->effectSound);
    ConstructSoundPlayer(&home->sound2580);
    ConstructRadioButtonContainer(&home->pageTabGroup);
    ConstructArrayElements(home->pageTabs, RECORD_HOME_PAGES, sizeof(RecordHomeTab),
                           ConstructDisplayButton, DestructDisplayButton);
    ConstructDisplayContainerB(&home->menuList);
    ConstructArrayElements(home->menuButtons, RECORD_HOME_MENU_BUTTONS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->barList);
    ConstructArrayElements(home->bars, RECORD_HOME_BARS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->titleList);
    ConstructArrayElements(home->titleSprites, 2, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->makeList);
    ConstructArrayElements(&home->makeButton, 1, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->editList);
    ConstructArrayElements(home->editButtons, 2, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->nameList);
    ConstructArrayElements(&home->nameButton, 1, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->topList);
    ConstructArrayElements(home->topSprites, RECORD_HOME_TOP_SPRITES, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->timeList);
    ConstructArrayElements(home->timeDigits, RECORD_HOME_TIME_DIGITS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->patternList);
    ConstructArrayElements(home->patternSprites, RECORD_HOME_PATTERN_SPRITES, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructSavingWindow(&home->savingWindow);
    ConstructDisplayFade(&home->fade);
    ConstructSpriteB(&home->scriptSprite);
    ConstructMask(&home->scriptText);
    ConstructEventProc(&home->script);
    ConstructKeyboard(&home->keyboard);
    ConstructTempoTiming(&home->timing);
    home->sprites.files[0] = 0;
    home->sprites.files[1] = 0;
    home->sprites.cells = 0;
    home->sprites.animations = 0;
    home->page = RECORD_HOME_PAGE_SONG;
    home->playing = 0;
    return home;
}
