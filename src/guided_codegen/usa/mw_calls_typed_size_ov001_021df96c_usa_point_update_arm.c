/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMainMenuBack ov001_021df96c_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 target_020ca010;
extern s32 gMainMenuCallbacks[];
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* The back button (MAIN_MENU_CALLBACK_BACK): presses it, resets the menu
 * sound (0x10), fades the screen out and then ends the scene
 * (MAIN_MENU_CALLBACK_LEAVE). */
void PressMainMenuBack(MainMenu *menu, SceneSprite *button) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(menu, button, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(&menu->fade, SCENE_FADE_OUT, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gMainMenuCallbacks[MAIN_MENU_CALLBACK_LEAVE * 2]);
        point.y = VOLATILE(gMainMenuCallbacks[MAIN_MENU_CALLBACK_LEAVE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(menu->fade.done) = point;
    }
}
