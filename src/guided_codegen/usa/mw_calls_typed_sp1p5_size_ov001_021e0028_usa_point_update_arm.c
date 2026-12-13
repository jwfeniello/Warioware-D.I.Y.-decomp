/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutForPowerOff ov001_021e0028_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gMainMenuCallbacks[];
extern s32 ShowControlWithParams();

/* After "please set the date and time" is closed
 * (MAIN_MENU_CALLBACK_FADE_TO_OFF): fades the screen out, then turns the
 * system off (MAIN_MENU_CALLBACK_POWER_OFF). */
void FadeOutForPowerOff(MainMenu *menu) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) &menu->fade, SCENE_FADE_OUT, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gMainMenuCallbacks[MAIN_MENU_CALLBACK_POWER_OFF * 2]);
        point.y = VOLATILE(gMainMenuCallbacks[MAIN_MENU_CALLBACK_POWER_OFF * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(menu->fade.done) = point;
    }
}
