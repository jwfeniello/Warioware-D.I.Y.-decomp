/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateJobDeleteButton ov015_021e1954_usa_m2c_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define IsGamePartPainted target_02030b08
/* NAMES END */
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
