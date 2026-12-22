typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/job_editor.h"
#include "wwdiy/decls/main_display.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern CallbackWords gJobEditorCallbacks[];

/* JOB_CB_LEAVE: fades the screen out and then closes the job editor
 * (JOB_CB_CLOSE). */
void LeaveJobEditor(JobEditor *editor) {
    StartDisplayFade(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_CLOSE].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_CLOSE].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
