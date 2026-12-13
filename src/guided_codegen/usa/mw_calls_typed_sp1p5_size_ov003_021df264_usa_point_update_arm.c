/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStudioOpen ov003_021df264_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gStudioCallbacks[];
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

/* The open button (STUDIO_CALLBACK_OPEN): presses it, fades the screen out
 * and then opens the selected option (STUDIO_CALLBACK_ENTER_OPTION). */
void PressStudioOpen(DiyStudio *studio, s32 button) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) studio, (void *) button, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) &studio->fade, SCENE_FADE_OUT, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_ENTER_OPTION * 2]);
        point.y = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_ENTER_OPTION * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(studio->fade.done) = point;
    }
}
