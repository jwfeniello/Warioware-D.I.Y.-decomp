/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeFactoryScene ov006_021deb38_usa_m2c_consensus_sweep_sp2p4_aggregate
#define OpenNameEntry ov006_021df89c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define LoadScreenTilemap target_02009380
#define ShowControlWithParams target_02012198
#define InitFactoryDisplay target_021debac
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define PickRandomMessageFromBank54 target_0203a708
#define SetKeyboardText target_0203b350
#define SetMessageWindowText target_02043ae4
#define ShowFactoryMenu target_021df47c
#define SetProfileControlsVisibility target_021e0dd8
#define ShowFactoryKeyboard target_021e1070
#define LoadFactorySettings target_021e1278
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;

extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
/* data_ov006_021e2064 "Menu/Factory", 021e212c "FactIn.NSCR",
 * 021e2138 "FactNam.NSCR". */
extern u8 target_021e2064[];
extern u8 target_021e212c[];
extern u8 target_021e2138[];
char *GetMessageString(u8 *, int);
unsigned SeekControlAnimationToEnd(void *);
void LoadTwoResources(u8 *);
void LoadScreenTilemap(BgLayer *, u8 *, int, int);
void SetSpriteAnimationIndex(void *, short);
void CloseControlIfOpen(void *);
void SetControlVisibility(void *, int);
void ShowControlWithParams(void *, int, int, int, unsigned char);
void DrawPromptText(FactoryScene *, CanvasSurface *, char *);
void ClearTopScreenTilemap(FactoryScene *);
void PickRandomMessageFromBank54(unsigned char *);
void SetKeyboardText(Keyboard *, char *);
void SetMessageWindowText(void *, int);
void InitFactoryDisplay(FactoryScene *);
void ShowFactoryMenu(FactoryScene *, SceneList *);
void SetProfileControlsVisibility(FactoryScene *);
void ShowFactoryKeyboard(FactoryScene *);
void LoadFactorySettings(FactoryScene *);

/* Byte 0x2C of a widget: bit 0 probably enables its animation
 * (SetAnimationActive writes it). */
#define WIDGET_ACTIVE(widget) (*((u8 *)(widget) + 0x2C))

/* A scene virtual function that starts the screen with item 5 selected:
 * loads the settings from the save, builds the display, shows the menu and
 * fades in (InitFactoryDisplay moves the selection only off
 * a hidden name item). The other start, 021dea74 (not matched), keeps item
 * 0; this one is probably the return from scene mode 32. */
void ResumeFactoryScene(FactoryScene *scene) {
    scene->menuItem = FACTORY_ITEM_MODE_32;
    LoadFactorySettings(scene);
    InitFactoryDisplay(scene);
    ShowFactoryMenu(scene, &scene->menuList);
    ShowControlWithParams(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}

/* Opens the name screen (FACTORY_STEP_OPEN_NAME): its tilemaps and
 * heading, the prompt text, the help in the message bar, and the keyboard
 * on `name`, whose random button picks from message bank 54; then fades
 * in. */
void OpenNameEntry(FactoryScene *scene) {
    LoadTwoResources(target_021e2064);
    gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~FACTORY_LAYER_BG1) | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2);
    gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | SCREEN_LAYER_BG2;
    LoadScreenTilemap(&gSubBg0, target_021e212c, 0, 0);
    LoadScreenTilemap(&gBgLayers[0], target_021e2138, 0, 0);
    SetProfileControlsVisibility(scene);
    SetControlVisibility(&scene->titleList, 1);
    SetControlVisibility(&scene->titleSprites[2], 1);
    SetSpriteAnimationIndex(scene->titleSprites[2].image, FACTORY_TITLE_NAME);
    DrawPromptText(scene, &scene->windowImage, GetMessageString(gMessageBank, FACTORY_MSG_NAME_TITLE));
    SetControlVisibility(&scene->base.widgets[0], 1);
    CloseControlIfOpen(&scene->base.widgets[0]);
    WIDGET_ACTIVE(&scene->base.widgets[0]) = (WIDGET_ACTIVE(&scene->base.widgets[0]) & ~1) | 1;
    ClearTopScreenTilemap(scene);
    SeekControlAnimationToEnd(&scene->base.widgets[0]);
    SetMessageWindowText(scene->base.messageWindow, (int) GetMessageString(gMessageBank, FACTORY_MSG_NAME_HELP));
    ShowFactoryKeyboard(scene);
    SetKeyboardText(&scene->keyboard, scene->name);
    scene->keyboard.randomText = PickRandomMessageFromBank54;
    ShowControlWithParams(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}
