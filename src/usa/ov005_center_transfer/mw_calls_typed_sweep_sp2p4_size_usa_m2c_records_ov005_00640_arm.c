/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnShelfLoadStart ov005_021fd0f4_usa_m2c_records_sweep_sp2p4_natural_s
#define ShowCase target_02201e48
#define ShowCaseTurnButton target_02201cac
/* NAMES END */
#include "wwdiy/center_exchange.h"
void ShowCaseTurnButton(CenterScene *, int shown, int atOnce);
void ShowCase(CenterScene *, int show, int atOnce, unsigned int source);

/* The shelf starts to load the product just selected (or the selection was
 * cleared): the case on the top screen slides out and in again with the new
 * product, and the title tab's buttons are locked until it is loaded. */
void OnShelfLoadStart(CenterScene *scene) {
    int selected;

    if (scene->shelf.selected >= 0) {
        selected = 1;
    } else {
        selected = 0;
    }
    scene->caseTurned = 0;
    scene->thumbnailDelay = 0x14;
    scene->saveIdle = 0;
    if (selected == 0) {
        scene->saveIdle = 1;
    }
    ShowCaseTurnButton(scene, 0, 0);
    ShowCase(scene, 0, selected, 0U);
    if (selected != 0) {
        ShowCase(scene, 1, 0, CENTER_CASE_SHELF);
    }
    scene->caseCancelled = 0;
    if (scene->saveIdle == 0) {
        scene->footerList.flags = (unsigned char) (scene->footerList.flags | SCENE_CONTROL_LOCKED);
    }
}
