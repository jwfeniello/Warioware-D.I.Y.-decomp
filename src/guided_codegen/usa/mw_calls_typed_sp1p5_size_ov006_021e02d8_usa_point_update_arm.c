/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelTextEntry ov006_021e02d8_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/factory_settings.h"

extern int ShowControlWithParams();

/* The keyboard's onCancel (FACTORY_STEP_CANCEL_TEXT): fades back to the
 * menu without keeping the text. */
void CancelTextEntry(FactoryScene *scene) {
    signed char speed;

    speed = 1;
    ShowControlWithParams(&scene->fade, FACTORY_FADE_OUT, FACTORY_FADE_COLOR, 8, speed);
    {
        SceneCallback next = gFactorySteps[FACTORY_STEP_MENU_AFTER_CANCEL];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
