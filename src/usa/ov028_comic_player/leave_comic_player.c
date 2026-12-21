#include "wwdiy/comic_player.h"

extern int StartDisplayFade();

/* Leaves the player (after the back button): fades out, then COMIC_STEP_END
 * ends the scene. */
void LeaveComicPlayer(ComicPlayer *scene) {
    signed char speed;

    speed = 1;
    StartDisplayFade(&scene->fade, COMIC_FADE_OUT, COMIC_FADE_COLOR, 1, speed);
    {
        SceneCallback next = gComicSteps[COMIC_STEP_END];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
