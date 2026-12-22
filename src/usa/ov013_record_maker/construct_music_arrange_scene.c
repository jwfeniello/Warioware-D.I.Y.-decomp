#include "wwdiy/record_home.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov013_record_maker.h"

int ConstructRadioButtonContainer();
int ConstructDisplayFade();
int ConstructTempoTiming();
int ConstructSceneBase();
int ConstructSavingWindow();
int ConstructKeyboard();
int ConstructMask();
int ConstructEventProc();
int ConstructDisplayButton();
/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase constructor. */
extern int target_021e358c;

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
    __cxa_vec_ctor(home->pageBackgrounds, RECORD_HOME_PAGES, sizeof(home->pageBackgrounds[0]),
                           ConstructTilemap, DestructTilemap);
    __cxa_vec_ctor(home->trackSounds, MUSIC_MELODIC_TRACKS, sizeof(MusicSound),
                           ConstructSoundPlayer, DestructSoundPlayer);
    ConstructSoundPlayer(&home->rhythmSound);
    ConstructSoundPlayer(&home->effectSound);
    ConstructSoundPlayer(&home->sound2580);
    ConstructRadioButtonContainer(&home->pageTabGroup);
    __cxa_vec_ctor(home->pageTabs, RECORD_HOME_PAGES, sizeof(RecordHomeTab),
                           ConstructDisplayButton, DestructDisplayButton);
    ConstructDisplayContainerB(&home->menuList);
    __cxa_vec_ctor(home->menuButtons, RECORD_HOME_MENU_BUTTONS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->barList);
    __cxa_vec_ctor(home->bars, RECORD_HOME_BARS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->titleList);
    __cxa_vec_ctor(home->titleSprites, 2, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->makeList);
    __cxa_vec_ctor(&home->makeButton, 1, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->editList);
    __cxa_vec_ctor(home->editButtons, 2, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->nameList);
    __cxa_vec_ctor(&home->nameButton, 1, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->topList);
    __cxa_vec_ctor(home->topSprites, RECORD_HOME_TOP_SPRITES, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->timeList);
    __cxa_vec_ctor(home->timeDigits, RECORD_HOME_TIME_DIGITS, sizeof(RecordHomeSprite),
                           ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&home->patternList);
    __cxa_vec_ctor(home->patternSprites, RECORD_HOME_PATTERN_SPRITES, sizeof(RecordHomeSprite),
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
