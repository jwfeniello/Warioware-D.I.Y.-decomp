#include "wwdiy/factory_settings.h"
typedef unsigned char u8;

extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
/* str_Menu_Factory_ov006 "Menu/Factory", 021e212c "FactIn.NSCR",
 * 021e2148 "FactBrd.NSCR". */
extern u8 target_021e2064[];
extern u8 str_FactIn_NSCR[];
extern u8 str_FactBrd_NSCR_ov006[];
char *GetMessageString(u8 *, int);
unsigned JumpObjectMotionToEnd(void *);
void SetRomDirectory(u8 *);
void LoadScreenTilemap(BgLayer *, u8 *, int, int);
void SetSpriteAnimationIndex(void *, short);
void JumpObjectMotionToForwardEnd(void *);
void SetControlVisibility(void *, int);
void StartDisplayFade(void *, int, int, int, unsigned char);
void DrawPromptText(FactoryScene *, CanvasSurface *, char *);
void MapTitleTextToMainBg2(FactoryScene *);
void PickRandomMessageFromBank55(unsigned char *);
void SetKeyboardText(Keyboard *, char *);
void SetMessageWindowText(void *, int);
void HideFactoryLists(FactoryScene *);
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
    SetRomDirectory(target_021e2064);
    gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~FACTORY_LAYER_BG1) | (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2);
    gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | SCREEN_LAYER_BG2;
    LoadScreenTilemap(&gSubBg0, str_FactIn_NSCR, 0, 0);
    LoadScreenTilemap(&gBgLayers[0], str_FactBrd_NSCR_ov006, 0, 0);
    HideFactoryLists(scene);
    SetControlVisibility(&scene->brandList, 1);
    SetControlVisibility(&scene->titleList, 1);
    SetControlVisibility(&scene->titleSprites[2], 1);
    SetSpriteAnimationIndex(scene->titleSprites[2].image, FACTORY_TITLE_BRAND);
    DrawPromptText(scene, &scene->windowImage, GetMessageString(gMessageBank, FACTORY_MSG_BRAND_TITLE));
    SetControlVisibility(&scene->base.widgets[0], 1);
    JumpObjectMotionToForwardEnd(&scene->base.widgets[0]);
    {
        Widget0ActiveView *view = (Widget0ActiveView *)scene;
        view->active = (u8) ((view->active & ~1) | 1);
    }
    MapTitleTextToMainBg2(scene);
    JumpObjectMotionToEnd(&scene->base.widgets[0]);
    SetMessageWindowText(scene->base.messageWindow, (int) GetMessageString(gMessageBank, FACTORY_MSG_BRAND_HELP));
    ShowFactoryKeyboard(scene);
    SetKeyboardText(&scene->keyboard, scene->brand);
    scene->keyboard.randomText = PickRandomMessageFromBank55;
    DrawBrandLabels(scene, scene->brand);
    StartDisplayFade(&scene->fade, FACTORY_FADE_IN, FACTORY_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}
