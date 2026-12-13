/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressDiyDataBack ov010_021df664_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/diy_data.h"

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern int gDiyDataHandlers[];
extern int ShowControlWithParams();
extern int ActivateButtonAndPlaySound();

/* The back button (DIY_DATA_HANDLER_BACK): presses it, fades the screen
 * out and then leaves (DIY_DATA_HANDLER_LEAVE,
 * ExitSceneAndCommitSave_021df6cc). */
void PressDiyDataBack(DiyData *data, int button) {
    int outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((int) data, (void *) button, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((int) &data->fade, SCENE_FADE_OUT, 0x10, 1, (signed char) outgoing_0);
    {
        struct Point { int x, y; } point;
        point.x = VOLATILE(gDiyDataHandlers[DIY_DATA_HANDLER_LEAVE * 2]);
        point.y = VOLATILE(gDiyDataHandlers[DIY_DATA_HANDLER_LEAVE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(data->fade.done) = point;
    }
}
