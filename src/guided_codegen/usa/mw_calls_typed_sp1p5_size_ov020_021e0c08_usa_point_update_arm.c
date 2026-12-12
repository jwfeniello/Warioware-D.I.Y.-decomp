/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRetryButton ov020_021e0c08_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Animation RestartControlAnimation plays on a pressed button. */
#define BUTTON_PRESSED_ANIMATION 8U

extern int RestartControlAnimation();
extern int ActivateButtonAndPlaySound();

/* Step table entry PLAY_STEP_RETRY_BUTTON, the score panel's button: locks
 * input, plays the press, restarts the score panel's pressed animation and
 * makes its end run PLAY_STEP_RESTART, which starts a new session. */
void PressRetryButton(MicrogamePlay *play, unsigned char *button) {
    play->controlFlags |= PLAY_INPUT_LOCKED;
    ActivateButtonAndPlaySound((int) play, button, 0U, 1, 0);
    play->scorePanel.timer = 0;
    RestartControlAnimation(&play->scorePanel, BUTTON_PRESSED_ANIMATION);
    PLAY_SET_CALLBACK(play->scorePanel.done, PLAY_STEP_RESTART);
}
