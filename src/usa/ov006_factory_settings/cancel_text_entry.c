#include "wwdiy/factory_settings.h"
#include "wwdiy/decls/main_display.h"


/* The keyboard's onCancel (FACTORY_STEP_CANCEL_TEXT): fades back to the
 * menu without keeping the text. */
void CancelTextEntry(FactoryScene *scene) {
    signed char speed;

    speed = 1;
    StartDisplayFade(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, speed);
    {
        SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_CANCEL];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
