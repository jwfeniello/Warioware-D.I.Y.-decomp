/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipOpening ov000_021e1024_usa_context
#define ShowTitle target_021e1a88
/* NAMES END */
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
