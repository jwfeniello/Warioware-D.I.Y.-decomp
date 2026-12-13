/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorTextField ov002_021ecc78_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define DrawEditorTextFieldTiles target_020399c8
#define OpenMessageWindow target_02043aa0
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
void SetAnimationActive(void *, s32);
void DrawEditorTextFieldTiles(void *, s32);
void OpenMessageWindow(void *, s32);

/* Step: redraws the text field sprite (sprites17900[0]) with the tiles
 * of its id, stops its animation and callback, and sets the message
 * window's value to 0x18. */
void ResetEditorTextField(ShopScene *scene, ShopControl *control) {
    control->callbackAC = gNoCallback;
    DrawEditorTextFieldTiles(&scene->sprites17900[0], (s32) scene->sprites17900[0].id);
    SetAnimationActive(&scene->sprites17900[0], 0);
    scene->sprites17900[0].done = gNoCallback;
    OpenMessageWindow(scene->base.messageWindow, 0x18);
}
