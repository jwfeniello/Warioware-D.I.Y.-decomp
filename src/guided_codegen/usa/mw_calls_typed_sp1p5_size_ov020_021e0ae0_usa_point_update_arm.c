/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressQuitButton ov020_021e0ae0_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Animation RestartControlAnimation plays on a pressed button. */
#define BUTTON_PRESSED_ANIMATION 8U

extern int RestartControlAnimation();
extern int ActivateButtonAndPlaySound();

/* Step table entries PLAY_STEP_QUIT_BUTTON and PLAY_STEP_PAUSE_QUIT_BUTTON,
 * the press handler of the quit buttons (scoreButtons[1],
 * pauseMenuItems[2]): plays the button's press, clears its timer, locks
 * input, restarts its pressed animation and makes its end run
 * PLAY_STEP_QUIT. */
void PressQuitButton(MicrogamePlay *play, PlayWidget *button) {
    ActivateButtonAndPlaySound((int) play, button, 0U, 1, 0);
    button->timer = 0;
    play->controlFlags |= PLAY_INPUT_LOCKED;
    RestartControlAnimation(button, BUTTON_PRESSED_ANIMATION);
    PLAY_SET_CALLBACK(button->done, PLAY_STEP_QUIT);
}
