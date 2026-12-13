/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenBrandEntry ov006_021dfa3c_usa_copies
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define LoadScreenTilemap target_02009380
#define gNoCallback target_020bfc00
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define ShowControlWithParams target_02012198
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define PickRandomMessageFromBank55 target_0203a7c8
#define SetKeyboardText target_0203b350
#define SetMessageWindowText target_02043ae4
#define SetProfileControlsVisibility target_021e0dd8
#define ShowFactoryKeyboard target_021e1070
#define DrawBrandLabels target_021e1110
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;

extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
/* data_ov006_021e2064 "Menu/Factory", 021e212c "FactIn.NSCR",
 * 021e2148 "FactBrd.NSCR". */
extern u8 target_021e2064[];
extern u8 target_021e212c[];
extern u8 target_021e2148[];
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
void PickRandomMessageFromBank55(unsigned char *);
void SetKeyboardText(Keyboard *, char *);
void SetMessageWindowText(void *, int);
void SetProfileControlsVisibility(FactoryScene *);
void ShowFactoryKeyboard(FactoryScene *);
void DrawBrandLabels(FactoryScene *, char *);

/* Byte 0x2C of the scene base's widgets[0]: bit 0 probably enables its
 * animation (SetAnimationActive writes it). The retail code writes it
 * through a view of the whole scene; a byte access through the widget
 * compiles into a different instruction order later in the function. */
#define WIDGET0_ACTIVE 0xCB0
#define OFFSET_OF_WIDGETS ((unsigned long)&((SceneBase *)0)->widgets)
typedef struct Widget0ActiveView {
    u8 pad0[WIDGET0_ACTIVE];
    u8 active;
} Widget0ActiveView;
FACTORY_CHECK(WIDGET0_ACTIVE == OFFSET_OF_WIDGETS + 0x2C);

/* Opens the brand screen (FACTORY_STEP_OPEN_BRAND): as the name screen,
 * with the brand list and its labels drawn from `brand`, and the keyboard
 * on `brand`, whose random button picks from message bank 55. */
void OpenBrandEntry(FactoryScene *scene) {
    LoadTwoResources(target_021e2064);
    gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~FACTORY_LAYER_BG1) | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2);
    gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | SCREEN_LAYER_BG2;
    LoadScreenTilemap(&gSubBg0, target_021e212c, 0, 0);
    LoadScreenTilemap(&gBgLayers[0], target_021e2148, 0, 0);
    SetProfileControlsVisibility(scene);
    SetControlVisibility(&scene->brandList, 1);
    SetControlVisibility(&scene->titleList, 1);
    SetControlVisibility(&scene->titleSprites[2], 1);
    SetSpriteAnimationIndex(scene->titleSprites[2].image, FACTORY_TITLE_BRAND);
    DrawPromptText(scene, &scene->windowImage, GetMessageString(gMessageBank, FACTORY_MSG_BRAND_TITLE));
    SetControlVisibility(&scene->base.widgets[0], 1);
    CloseControlIfOpen(&scene->base.widgets[0]);
    {
        Widget0ActiveView *view = (Widget0ActiveView *)scene;
        view->active = (u8) ((view->active & ~1) | 1);
    }
    ClearTopScreenTilemap(scene);
    SeekControlAnimationToEnd(&scene->base.widgets[0]);
    SetMessageWindowText(scene->base.messageWindow, (int) GetMessageString(gMessageBank, FACTORY_MSG_BRAND_HELP));
    ShowFactoryKeyboard(scene);
    SetKeyboardText(&scene->keyboard, scene->brand);
    scene->keyboard.randomText = PickRandomMessageFromBank55;
    DrawBrandLabels(scene, scene->brand);
    ShowControlWithParams(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}
