/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewBrandLabels ov006_021e03f4_usa_m2c_sweep_sp2p4_frame_14_s
#define GetKeyboardText target_0203b3d0
#define DrawBrandLabels target_021e1110
/* NAMES END */
#include "wwdiy/factory_settings.h"

int GetKeyboardText();
int DrawBrandLabels();

/* The keyboard's onChange (FACTORY_STEP_PREVIEW_BRAND): on the brand
 * screen, copies the text being typed (with allowBlank set for the copy)
 * and redraws the three brand labels with it. */
void PreviewBrandLabels(FactoryScene *scene) {
    struct {
        char text[20];
    } frame;

    if (scene->menuItem == FACTORY_ITEM_BRAND) {
        scene->keyboard.allowBlank = 1;
        GetKeyboardText(&scene->keyboard, frame.text);
        scene->keyboard.allowBlank = 0;
        DrawBrandLabels(scene, frame.text);
    }
}
