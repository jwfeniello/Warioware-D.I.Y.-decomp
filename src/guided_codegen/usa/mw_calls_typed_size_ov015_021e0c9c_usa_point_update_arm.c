/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShipJob ov015_021e0c9c_usa_point_update
#define gSaveManagerHigh target_021cad24
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern s32 target_020ca010;
extern SaveManagerHigh gSaveManagerHigh;
extern CallbackWords gJobEditorCallbacks[];
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);

/* JOB_CB_SHIP, the yes of "Ship it?": marks the game shipped
 * (CreationHeader.state = JOB_STATE_SHIPPED), fades the
 * screen out and then leaves (JOB_CB_SHIPPED). */
void ShipJob(JobEditor *editor) {
    gSaveManagerHigh.writeRecord->state = JOB_STATE_SHIPPED;
    ResetMenuSoundState(&target_020ca010, 0x10);
    ShowControlWithParams(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_SHIPPED].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_SHIPPED].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
