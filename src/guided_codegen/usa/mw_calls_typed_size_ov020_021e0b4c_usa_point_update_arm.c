/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuitPlaySession ov020_021e0b4c_usa_point_update
#define ShowControlWithParams target_02012198
#define ReleaseHandle_0208c230 target_0208c230_a2
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Widget field: its animation (GraphicsWidget.motion). */
#define WIDGET_MOTION 0x24
/* ReleaseHandle_0208c230 argument: probably the fade-out frames. */
#define MUSIC_FADE_FRAMES 30
/* ShowControlWithParams colour argument of the closing fade. */
#define FADE_SINGLE 1
#define FADE_OTHER 0x10

void UpdateAnimationTimer();
void ShowControlWithParams();
extern void ReleaseHandle_0208c230(void *, int);

/* Step table entry PLAY_STEP_QUIT, run when a quit button's pressed
 * animation ends: updates the button's animation, stops the steps, fades
 * the music out, starts the closing fade and makes its end run
 * PLAY_STEP_LEAVE. The same ending as FinishTimedSceneRound's. */
void QuitPlaySession(MicrogamePlay *play, int button) {
    UpdateAnimationTimer(button + WIDGET_MOTION);
    play->stepList.step = gNoCallback;
    ReleaseHandle_0208c230(play->music, MUSIC_FADE_FRAMES);
    if (gPlayMode == PLAY_MODE_SINGLE) {
        ShowControlWithParams(&play->fade, 2, FADE_SINGLE, 1, 1);
    } else {
        ShowControlWithParams(&play->fade, 2, FADE_OTHER, 1, 1);
    }
    PLAY_SET_CALLBACK(play->fade.done, PLAY_STEP_LEAVE);
}
