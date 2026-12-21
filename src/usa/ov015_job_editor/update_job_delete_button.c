typedef int s32;
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"

void SetControlVisibility(void *control, s32 visible);
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gJobSelectedPart;
extern s32 gJobEditorTab;
/* 1 when the game's part has been painted (its byte at GAME_PART_UNPAINTED
 * is 0). */
s32 IsGamePartPainted();

/* Shows the delete button only on the parts tab and only when the chosen
 * part has been painted. */
void UpdateJobDeleteButton(JobEditor *editor) {
    s32 hide;
    void *button;

    if (IsGamePartPainted(gSaveManagerHigh.writeRecord, gJobSelectedPart) == 0) {
        hide = 1;
    } else {
        hide = 0;
    }
    if (gJobEditorTab == JOB_TAB_TITLE) {
        hide = 1;
    }
    button = &editor->partButtons[JOB_BUTTON_DELETE];
    if (hide != 0) {
        SetControlVisibility(button, 0);
        return;
    }
    SetControlVisibility(button, 1);
}
