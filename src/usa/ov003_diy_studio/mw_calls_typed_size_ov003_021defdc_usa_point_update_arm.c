/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenLessonFirstMessage ov003_021defdc_usa_point_update
#define StartMaskTransition target_020463c0
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

/* The accesses are volatile and the callback is copied as a two-word
 * struct: the plain forms compile differently. */
#define VOLATILE(field) (*(volatile __typeof__(field) *)&(field))

extern s32 gStudioCallbacks[];
void StartMaskTransition(MenuMask *window, s8 state, s16 frames, s16 v);

/* Opens the speech window for the "finish Lesson 1" message on the first
 * visit while making is locked; once open it runs
 * STUDIO_CALLBACK_LESSON_MESSAGE. Locks the scene's input meanwhile. */
void OpenLessonFirstMessage(DiyStudio *studio) {
    VOLATILE(studio->speech.bits) = (u8) (VOLATILE(studio->speech.bits) & ~4);
    StartMaskTransition(&studio->speech, STUDIO_SPEECH_OPEN, 8, -1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_LESSON_MESSAGE * 2]);
        point.y = VOLATILE(gStudioCallbacks[STUDIO_CALLBACK_LESSON_MESSAGE * 2 + 1]) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&VOLATILE(studio->speech.done) = point;
    }
    VOLATILE(studio->base.control.flags) = (u8) (VOLATILE(studio->base.control.flags) | SCENE_CONTROL_LOCKED);
}
