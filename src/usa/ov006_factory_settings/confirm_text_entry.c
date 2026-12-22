#include "wwdiy/factory_settings.h"
#include "wwdiy/decls/main_display.h"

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
    StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, speed);
    {
        SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_TEXT];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
