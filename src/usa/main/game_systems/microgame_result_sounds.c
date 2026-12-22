#include "wwdiy/microgame_engine.h"
#include "wwdiy/decls/main_system.h"


#define NO_SOUND (-1)

/* Display slot 19: the sound of a microgame that is won. */
void PlayMicrogameWonSound(MicrogameDisplay *display) {
    short sound;

    sound = display->wonSound;
    if (sound == NO_SOUND) {
        return;
    }
    PlaySoundEffect(display->resultPlayer, sound);
}

/* Display slot 20: the sound of a microgame that is lost. */
void PlayMicrogameLostSound(MicrogameDisplay *display) {
    short sound;

    sound = display->lostSound;
    if (sound == NO_SOUND) {
        return;
    }
    PlaySoundEffect(display->resultPlayer, sound);
}
