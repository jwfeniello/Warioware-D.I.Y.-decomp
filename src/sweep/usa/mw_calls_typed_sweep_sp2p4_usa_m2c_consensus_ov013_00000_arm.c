/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMusicArrangeScene ov013_021de808_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMusicArrangeSceneDeleting ov013_021dea8c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructTilemap target_02008c44
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define ReleaseSceneResources_021dffd4 target_021dffd4
/* NAMES END */
#include "wwdiy/record_home.h"

/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase destructor. */
extern int target_021e3878;
extern int target_021e3948;
extern int target_021e38d8;
extern int target_021e358c;
void *DestructWidgetList_02012908(void *);
void *DestructMenuWidget(void *);
void *DestroySceneObject(void *);
void *DestructTextPanel(void *);
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
int DestructWidget_020129c0(void *);
int DestructWidgetBase_02012a18(void *);
int DestructWidget_0203a420(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void ReleaseSceneResources_021dffd4(void *);

/* The members in reverse order of construction, then the scene base. */
#define DESTROY_RECORD_HOME(home)                                                       \
    (home)->base.vtable = &target_021e3878;                                             \
    (home)->virtualBase = &target_021e3948;                                             \
    (home)->base.control.vtable = &target_021e38d8;                                     \
    ReleaseSceneResources_021dffd4(home);                                               \
    DestructMenuWidget(&(home)->keyboard);                                              \
    DestructTextPanel(&(home)->script);                                                 \
    DestroySceneObject(&(home)->scriptText);                                            \
    DestructWidget_02012898(&(home)->scriptSprite);                                     \
    DestroySoundHandle((home)->fade.sound);                                             \
    DestroyMemberAt20((home)->fade.motion);                                             \
    DestructWidget_0203a420(&(home)->savingWindow);                                     \
    DestroyArray((home)->patternSprites, RECORD_HOME_PATTERN_SPRITES, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->patternList);                                  \
    DestroyArray((home)->timeDigits, RECORD_HOME_TIME_DIGITS, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->timeList);                                     \
    DestroyArray((home)->topSprites, RECORD_HOME_TOP_SPRITES, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->topList);                                      \
    DestroyArray(&(home)->nameButton, 1, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->nameList);                                     \
    DestroyArray((home)->editButtons, 2, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->editList);                                     \
    DestroyArray(&(home)->makeButton, 1, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->makeList);                                     \
    DestroyArray((home)->titleSprites, 2, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->titleList);                                    \
    DestroyArray((home)->bars, RECORD_HOME_BARS, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->barList);                                      \
    DestroyArray((home)->menuButtons, RECORD_HOME_MENU_BUTTONS, sizeof(RecordHomeSprite), DestructWidget_02012898); \
    DestructWidgetList_02012908(&(home)->menuList);                                     \
    DestroyArray((home)->pageTabs, RECORD_HOME_PAGES, sizeof(RecordHomeTab), DestructWidget_020129c0); \
    DestructWidgetBase_02012a18(&(home)->pageTabGroup);                                 \
    DestroySoundHandle(&(home)->sound2580);                                             \
    DestroySoundHandle(&(home)->effectSound);                                           \
    DestroySoundHandle(&(home)->rhythmSound);                                           \
    DestroyArray((home)->trackSounds, MUSIC_MELODIC_TRACKS, sizeof(MusicSound), DestroySoundHandle); \
    DestroyArray((home)->pageBackgrounds, RECORD_HOME_PAGES, sizeof((home)->pageBackgrounds[0]), DestructTilemap); \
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
