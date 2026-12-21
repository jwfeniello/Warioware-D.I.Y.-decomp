#include "wwdiy/title_screen.h"
typedef int s32;

 ShowTitle();

/* The widget's press callback (TITLE_CALLBACK_SKIP): during the opening
 * (any step but the first and TITLE_STEP_TITLE_PANELS) jumps to the title
 * (ShowTitle). */
void SkipOpening(TitleScreen *title) {
    s32 step;

    step = title->sequence.step;
    if ((step != TITLE_STEP_FIRST) && (step != TITLE_STEP_TITLE_PANELS)) {
        ShowTitle(title);
    }
}
