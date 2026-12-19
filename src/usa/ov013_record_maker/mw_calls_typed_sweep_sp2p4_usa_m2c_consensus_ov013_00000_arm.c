/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMusicArrangeScene ov013_021de808_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMusicArrangeSceneDeleting ov013_021dea8c_usa_m2c_consensus_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define DestructTilemap target_02008c44
#define vtable_CRTHome_021e3878 target_021e3878
#define vtable_CRTHome_021e3948 target_021e3948
#define vtable_CRTHome target_021e38d8
#define DestructKeyboard target_0203aa6c
#define DestructMask target_02045da8
#define DestructEventProc target_02046c20
#define DestructMotion target_0200cd04
#define DestructDisplayButton target_020129c0
#define DestructRadioButtonContainer target_02012a18
#define DestructSavingWindow target_0203a420
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define ReleaseSceneResources_021dffd4 target_021dffd4
/* NAMES END */
#include "wwdiy/record_home.h"

/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase destructor. */
extern int vtable_CRTHome_021e3878;
extern int vtable_CRTHome_021e3948;
extern int vtable_CRTHome;
extern int target_021e358c;
void *DestructDisplayContainer(void *);
void *DestructKeyboard(void *);
void *DestructMask(void *);
void *DestructEventProc(void *);
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
int DestructDisplayButton(void *);
int DestructRadioButtonContainer(void *);
int DestructSavingWindow(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void ReleaseSceneResources_021dffd4(void *);

/* The members in reverse order of construction, then the scene base. */
#define DESTROY_RECORD_HOME(home)                                                       \
    (home)->base.vtable = &vtable_CRTHome_021e3878;                                             \
    (home)->virtualBase = &vtable_CRTHome_021e3948;                                             \
    (home)->base.control.vtable = &vtable_CRTHome;                                     \
    ReleaseSceneResources_021dffd4(home);                                               \
    DestructKeyboard(&(home)->keyboard);                                              \
    DestructEventProc(&(home)->script);                                                 \
    DestructMask(&(home)->scriptText);                                            \
    DestructSprite(&(home)->scriptSprite);                                     \
    DestructSoundPlayer((home)->fade.sound);                                             \
    DestructMotion((home)->fade.motion);                                             \
    DestructSavingWindow(&(home)->savingWindow);                                     \
    __cxa_vec_cleanup((home)->patternSprites, RECORD_HOME_PATTERN_SPRITES, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->patternList);                                  \
    __cxa_vec_cleanup((home)->timeDigits, RECORD_HOME_TIME_DIGITS, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->timeList);                                     \
    __cxa_vec_cleanup((home)->topSprites, RECORD_HOME_TOP_SPRITES, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->topList);                                      \
    __cxa_vec_cleanup(&(home)->nameButton, 1, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->nameList);                                     \
    __cxa_vec_cleanup((home)->editButtons, 2, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->editList);                                     \
    __cxa_vec_cleanup(&(home)->makeButton, 1, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->makeList);                                     \
    __cxa_vec_cleanup((home)->titleSprites, 2, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->titleList);                                    \
    __cxa_vec_cleanup((home)->bars, RECORD_HOME_BARS, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->barList);                                      \
    __cxa_vec_cleanup((home)->menuButtons, RECORD_HOME_MENU_BUTTONS, sizeof(RecordHomeSprite), DestructSprite); \
    DestructDisplayContainer(&(home)->menuList);                                     \
    __cxa_vec_cleanup((home)->pageTabs, RECORD_HOME_PAGES, sizeof(RecordHomeTab), DestructDisplayButton); \
    DestructRadioButtonContainer(&(home)->pageTabGroup);                                 \
    DestructSoundPlayer(&(home)->sound2580);                                             \
    DestructSoundPlayer(&(home)->effectSound);                                           \
    DestructSoundPlayer(&(home)->rhythmSound);                                           \
    __cxa_vec_cleanup((home)->trackSounds, MUSIC_MELODIC_TRACKS, sizeof(MusicSound), DestructSoundPlayer); \
    __cxa_vec_cleanup((home)->pageBackgrounds, RECORD_HOME_PAGES, sizeof((home)->pageBackgrounds[0]), DestructTilemap); \
    DestructTilemap((home)->windowFrameAlt);                                       \
    DestructTilemap((home)->windowFrame);                                          \
    DestructImageBuffer(&(home)->windowImage);                                          \
    DestructSceneBase(home, &target_021e358c)

/* The scene's destructor. */
void *DestructMusicArrangeScene(RecordHome *home) {
    DESTROY_RECORD_HOME(home);
    return home;
}

/* The scene's deleting destructor: the destructor, then frees the object. */
void *DestructMusicArrangeSceneDeleting(RecordHome *home) {
    DESTROY_RECORD_HOME(home);
    OperatorDelete_02002878(home);
    return home;
}
