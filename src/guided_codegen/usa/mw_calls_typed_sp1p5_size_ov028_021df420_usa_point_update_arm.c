/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveComicPlayer ov028_021df420_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/comic_player.h"

extern int ShowControlWithParams();

/* Leaves the player (after the back button): fades out, then COMIC_STEP_END
 * ends the scene. */
void LeaveComicPlayer(ComicPlayer *scene) {
    signed char speed;

    speed = 1;
    ShowControlWithParams(&scene->fade, COMIC_FADE_OUT, COMIC_FADE_COLOR, 1, speed);
    {
        SceneCallback next = gComicSteps[COMIC_STEP_END];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = next;
    }
}
