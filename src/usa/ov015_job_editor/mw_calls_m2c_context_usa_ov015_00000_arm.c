/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishJobSave ov015_021e0dac_usa_context
#define FinishJobSaveAndLeave ov015_021e0a34_usa_context
#define CopyFromSaveDataBuffer target_0202b2ec
#define gSaveManager target_021a2d24
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/job_editor.h"

void CopyFromSaveDataBuffer(void *manager, void *buffer, int index);
void CancelPromptWindow(void *scene);
void target_021e0a70(void *editor);
/* Byte 0xD3 is set while the job is being saved (SaveJob) and cleared
 * here; meaning unknown. */
extern unsigned char target_0219f010[];
extern unsigned char gSaveManager[];
/* gSaveManager.workBuffers[1]: the game being worked on. */
extern unsigned char target_021b5d24[];

/* JOB_CB_SAVE_DONE, run when the saving animation of SaveJob ends: hides
 * the prompt and copies the work buffer back (CopyFromSaveDataBuffer). */
void FinishJobSave(JobEditor *editor) {
    CancelPromptWindow(editor);
    target_0219f010[0xD3] = 0;
    CopyFromSaveDataBuffer(gSaveManager, target_021b5d24, 0);
}

/* JOB_CB_SAVE_DONE_LEAVE, the same after SaveJobAndLeave, which then also
 * leaves the screen (LeaveJobEditor). */
void FinishJobSaveAndLeave(JobEditor *editor) {
    CancelPromptWindow(editor);
    target_021e0a70(editor);
    target_0219f010[0xD3] = 0;
    CopyFromSaveDataBuffer(gSaveManager, target_021b5d24, 0);
}
