/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStudioBack ov003_021df338_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 target_020ca010;
extern s32 gStudioCallbacks[];
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* The back button (STUDIO_CALLBACK_BACK): presses it, resets the menu
 * sound (0x10), fades the screen out and then ends the scene
 * (STUDIO_CALLBACK_LEAVE). */
void PressStudioBack(DiyStudio *studio, s32 button) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(studio, (void *) button, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(&studio->fade, SCENE_FADE_OUT, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_LEAVE * 2]);
        point.y = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_LEAVE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(studio->fade.done) = point;
    }
}
