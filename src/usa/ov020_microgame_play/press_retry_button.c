#include "wwdiy/microgame_play.h"

/* Animation StartMotionDelay plays on a pressed button. */
#define BUTTON_PRESSED_ANIMATION 8U

extern int StartMotionDelay();
extern int ShowButtonStateAndPlaySound();

/* Step table entry PLAY_STEP_RETRY_BUTTON, the score panel's button: locks
 * input, plays the press, restarts the score panel's pressed animation and
 * makes its end run PLAY_STEP_RESTART, which starts a new session. */
void PressRetryButton(MicrogamePlay *play, unsigned char *button) {
    play->controlFlags |= PLAY_INPUT_LOCKED;
    ShowButtonStateAndPlaySound((int) play, button, 0U, 1, 0);
    play->scorePanel.timer = 0;
    StartMotionDelay(&play->scorePanel, BUTTON_PRESSED_ANIMATION);
    PLAY_SET_CALLBACK(play->scorePanel.done, PLAY_STEP_RESTART);
}
