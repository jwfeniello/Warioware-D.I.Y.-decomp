#include "wwdiy/job_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_menu_ui.h"

void target_021e0a70(void *editor);
/* Byte 0xD3 is set while the job is being saved (SaveJob) and cleared
 * here; meaning unknown. */
extern unsigned char target_0219f010[];

/* JOB_CB_SAVE_DONE, run when the saving animation of SaveJob ends: hides
 * the prompt and copies the work buffer back (UpdateSavedCreationCopy). */
void FinishJobSave(JobEditor *editor) {
    CancelPromptWindow(editor);
    target_0219f010[0xD3] = 0;
    UpdateSavedCreationCopy(gSaveManager, gWorkCreation, 0);
}

/* JOB_CB_SAVE_DONE_LEAVE, the same after SaveJobAndLeave, which then also
 * leaves the screen (LeaveJobEditor). */
void FinishJobSaveAndLeave(JobEditor *editor) {
    CancelPromptWindow(editor);
    target_021e0a70(editor);
    target_0219f010[0xD3] = 0;
    UpdateSavedCreationCopy(gSaveManager, gWorkCreation, 0);
}
