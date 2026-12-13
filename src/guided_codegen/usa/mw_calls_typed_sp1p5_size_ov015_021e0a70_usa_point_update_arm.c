/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveJobEditor ov015_021e0a70_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/job_editor.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern CallbackWords gJobEditorCallbacks[];
extern s32 ShowControlWithParams();

/* JOB_CB_LEAVE: fades the screen out and then closes the job editor
 * (JOB_CB_CLOSE). */
void LeaveJobEditor(JobEditor *editor) {
    ShowControlWithParams(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_CLOSE].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_CLOSE].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
