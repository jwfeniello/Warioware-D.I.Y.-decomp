/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTitleScene ov000_021de6a4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteTitleScene ov000_021de7dc_usa_m2c_consensus_sweep_sp2p4_byte
#define ShowTitle ov000_021e1a88_usa_m2c_consensus_sweep_sp2p4_byte
#define gScreens target_020c94f4
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructControlWithVirtualCleanup target_02012838
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define SetControlVisibility target_0200ea20
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructSceneBase target_0203553c
#define StartScreenFadeOnce target_02005f30
#define FreeTitleSceneResources target_021e0f54
#define OperatorDelete_02002878 target_02002878
#define ResetMenuSoundState target_02005f8c
#define LoadTitlePanelMainBg0 target_021e1058
#define LoadTitlePanelSubBg0 target_021e10c4
#define LoadTitlePanelMainBg1 target_021e1130
#define SetTitleBrightnessDark target_021e1208
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

/* The declarations are those of the matched code (typed prototypes can
 * change the order arguments are loaded in). */
M2C_UNK ** DestructControlWithVirtualCleanup(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern M2C_UNK target_020ca010;
/* The vtables: data_ov000_021e3200 (the scene), 021e3260 (its control at
 * 0x38), 021e32d0 (the virtual base at 0x983C); 021e2a34 is the table the
 * scene base takes. */
extern M2C_UNK target_021e2a34;
extern M2C_UNK target_021e3200;
extern M2C_UNK target_021e3260;
extern M2C_UNK target_021e32d0;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetControlVisibility(void *, s32);
void DestroyArray(void *, s32, s32, void *);
void FreeTitleSceneResources(void *);
void LoadTitlePanelMainBg0(void *, s32);
void LoadTitlePanelSubBg0(void *, s32);
void LoadTitlePanelMainBg1(void *, s32);
void SetTitleBrightnessDark(void *, s32, s32);

/* gScreens[SCREEN_MAIN] + 0x68, a word wwdiy/scene.h pads (2 in the
 * opening, 0 at the title). */
#define MAIN_SCREEN_WORD_68 (*(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x68))

/* The title scene's destructor: frees what the scene loaded, then its
 * members in reverse order of construction, then the scene base. */
void * DestructTitleScene(TitleScreen *title) {
    *(M2C_UNK **)&title->base.vtable = &target_021e3200;
    *(M2C_UNK **)&title->virtualBaseVtable = &target_021e32d0;
    *(M2C_UNK **)&title->base.control.vtable = &target_021e3260;
    FreeTitleSceneResources(title);
    DestructControlWithVirtualCleanup((M2C_UNK **)&title->captions[1]);
    DestructControlWithVirtualCleanup((M2C_UNK **)&title->captions[0]);
    DestroySoundHandle(title->fade.sound);
    DestroyMemberAt20(title->fade.motion);
    DestroySoundHandle(title->widget.sound);
    DestroyMemberAt20(title->widget.motion);
    DestroyArray(title->logo, 1, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->logoList);
    DestroyArray(title->particles, TITLE_PARTICLES, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->particleList);
    DestroyArray(title->actors, TITLE_ACTORS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->actorList);
    DestroyArray(title->tilemaps, TITLE_TILEMAPS, sizeof(TitleTilemap), DestructTilemap);
    DestroyArray(title->images, TITLE_IMAGES, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(title, &target_021e2a34);
    return title;
}

/* The deleting destructor: the same, then frees the scene. */
void * DeleteTitleScene(TitleScreen *title) {
    *(M2C_UNK **)&title->base.vtable = &target_021e3200;
    *(M2C_UNK **)&title->virtualBaseVtable = &target_021e32d0;
    *(M2C_UNK **)&title->base.control.vtable = &target_021e3260;
    FreeTitleSceneResources(title);
    DestructControlWithVirtualCleanup((M2C_UNK **)&title->captions[1]);
    DestructControlWithVirtualCleanup((M2C_UNK **)&title->captions[0]);
    DestroySoundHandle(title->fade.sound);
    DestroyMemberAt20(title->fade.motion);
    DestroySoundHandle(title->widget.sound);
    DestroyMemberAt20(title->widget.motion);
    DestroyArray(title->logo, 1, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->logoList);
    DestroyArray(title->particles, TITLE_PARTICLES, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->particleList);
    DestroyArray(title->actors, TITLE_ACTORS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&title->actorList);
    DestroyArray(title->tilemaps, TITLE_TILEMAPS, sizeof(TitleTilemap), DestructTilemap);
    DestroyArray(title->images, TITLE_IMAGES, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(title, &target_021e2a34);
    OperatorDelete_02002878(title);
    return title;
}

/* Shows the title (sequence step TITLE_STEP_TITLE_PANELS): resets the BG0
 * and BG1 scroll of both screens, shows BG0, BG1 and OBJ on the main
 * screen and BG0 and OBJ on the sub screen, loads the three title panels,
 * hides the actors, the particles and the logo sprite but shows the logo
 * list, sets the fade level to 0, starts the step and calls
 * StartScreenFadeOnce(data_020ca010, 0x14E) (probably the title music). */
void ShowTitle(TitleScreen *title) {
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
    gScreens[SCREEN_MAIN].layers = 0x13;   /* BG0, BG1, OBJ */
    gScreens[SCREEN_SUB].layers = 0x11;    /* BG0, OBJ */
    MAIN_SCREEN_WORD_68 = 0;
    LoadTitlePanelMainBg0(title, TITLE_PANEL_TITLE_TOP);
    LoadTitlePanelMainBg1(title, TITLE_PANEL_TITLE_TOP_1);
    LoadTitlePanelSubBg0(title, TITLE_PANEL_TITLE_BOTTOM);
    SetControlVisibility(&title->actorList, 0);
    SetControlVisibility(&title->particleList, 0);
    SetControlVisibility(&title->logoList, 1);
    SetControlVisibility(title->logo, 0);
    title->unknown982C = 0;
    title->unknown982D = 0;
    SetTitleBrightnessDark(title, 0x13, 0);
    title->sequence.next = TITLE_STEP_TITLE_PANELS;
    ResetMenuSoundState(&target_020ca010, 0);
    StartScreenFadeOnce(&target_020ca010, 0x14E);
}
