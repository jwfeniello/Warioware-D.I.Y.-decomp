typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern s32 gSound;
extern SaveManagerHigh gSaveManagerHigh;
extern CallbackWords gJobEditorCallbacks[];
void StopMusic(void *, s32);
void StartDisplayFade(void *, s32, s32, s32, u8);

/* JOB_CB_SHIP, the yes of "Ship it?": marks the game shipped
 * (CreationHeader.origin = CREATION_JOB), fades the
 * screen out and then leaves (JOB_CB_SHIPPED). */
void ShipJob(JobEditor *editor) {
    gSaveManagerHigh.writeRecord->origin = CREATION_JOB;
    StopMusic(&gSound, 0x10);
    StartDisplayFade(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_SHIPPED].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_SHIPPED].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
