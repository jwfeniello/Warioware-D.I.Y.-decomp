/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseSavingWindowAndSwitchRoom ov004_021e67dc_usa_point_update
#define ShowControlWithParams target_02012198
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

/* Byte 0xD3 of data_0219f010 (layout unknown): set while the saving
 * window is open (OpenSceneActionPrompt_021e6848), as in ov013. */
#define SYSTEM_BUSY 0xD3

extern s8 target_0219f010[];
extern s32 gCompanyCallbacks[];
void ShowControlWithParams(SceneFade *fade, s32 mode, s32 frames, s32 v, s8 w);
void CancelPromptWindow(CompanyScene *scene);

/* Closes the prompt, clears the busy byte and fades out to fade.nextRoom
 * (COMPANY_CALLBACK_SAVED_SWITCH_ROOM: SwitchMenuDisplayMode). Probably the
 * end of a saving window, as StartFadeAndSetCursor_330; it is entry 120 of
 * gCompanyCallbacks, which no matched source stores. */
void CloseSavingWindowAndSwitchRoom(CompanyScene *scene) {
    CancelPromptWindow(scene);
    VOLATILE(target_0219f010[SYSTEM_BUSY]) = 0;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_SAVED_SWITCH_ROOM * 2]);
        point.y = VOLATILE(gCompanyCallbacks[COMPANY_CALLBACK_SAVED_SWITCH_ROOM * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(scene->fade.done) = point;
    }
}
