#include "wwdiy/title_screen.h"
typedef int s32;

/* SetControlVisibility takes two arguments; it is declared with four as in
 * the matched code, whose call passes `time` and `elapsed` where the
 * retail code leaves them in r2 and r3. */
void  SetControlVisibility(void *, s32, s32, s32);
void target_0200ea20(void *, s32);

/* Hides both captions once caption `number` is shown and the step has run
 * longer than `time` (whole ticks of TitleScreen.sequence.time). */
void HideOpeningCaptions(TitleScreen *title, s32 number, s32 time) {
    s32 elapsed;

    elapsed = (s32) title->sequence.time >> 0xC;
    if (title->caption != number) {
        return;
    }
    if (elapsed <= time) {
        return;
    }
    SetControlVisibility(&title->captions[0], 0, time, elapsed);
    target_0200ea20(&title->captions[1], 0);
}
