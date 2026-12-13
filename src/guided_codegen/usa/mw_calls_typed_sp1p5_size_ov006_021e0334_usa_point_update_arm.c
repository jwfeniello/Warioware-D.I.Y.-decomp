/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmTextEntry ov006_021e0334_usa_point_update
#define GetKeyboardResult target_0203b55c
#define ShowControlWithParams target_02012198
#define DrawBrandLabels target_021e1110
/* NAMES END */
#include "wwdiy/factory_settings.h"

extern int ShowControlWithParams();
extern int GetKeyboardResult();
extern int DrawBrandLabels();

/* The keyboard's onConfirm (FACTORY_STEP_CONFIRM_TEXT): copies the typed
 * text into `name` or `brand` (and redraws the brand labels), then fades
 * back to the menu. */
void ConfirmTextEntry(FactoryScene *scene) {
    signed char speed;

    switch (scene->menuItem) {
    case FACTORY_ITEM_NAME:
        GetKeyboardResult(&scene->keyboard, scene->name, 0);
        break;
    case FACTORY_ITEM_BRAND:
        GetKeyboardResult(&scene->keyboard, scene->brand, 0);
        DrawBrandLabels(scene, scene->brand);
        break;
    }
    speed = 1;
    ShowControlWithParams(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, speed);
    {
        SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_TEXT];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
