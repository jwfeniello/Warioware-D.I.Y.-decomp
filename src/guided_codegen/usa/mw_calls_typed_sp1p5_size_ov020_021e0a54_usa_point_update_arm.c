/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressContinueButton ov020_021e0a54_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Animation RestartControlAnimation plays on a pressed button. */
#define BUTTON_PRESSED_ANIMATION 8U

extern int RestartControlAnimation();
extern int ActivateButtonAndPlaySound();

/* Step table entry PLAY_STEP_CONTINUE_BUTTON, the press handler of the
 * pause menu's continue button (pauseMenuItems[1]): plays the button's
 * press, locks input, restarts the button's pressed animation and makes its
 * end run PLAY_STEP_RESUME (ClearFlagAndRefreshRecordScreen). */
void PressContinueButton(MicrogamePlay *play, PlayWidget *button) {
    ActivateButtonAndPlaySound((int) play, button, 0U, 1, 0);
    play->controlFlags |= PLAY_INPUT_LOCKED;
    RestartControlAnimation(button, BUTTON_PRESSED_ANIMATION);
    PLAY_SET_CALLBACK(button->done, PLAY_STEP_RESUME);
}
