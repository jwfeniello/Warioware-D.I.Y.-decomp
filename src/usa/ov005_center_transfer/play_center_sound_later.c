#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_system.h"

/* Plays a sound, now or in `delay` frames; with `needsWindow` the frames count
 * only while a window is open. */
void PlayCenterSoundLater(CenterScene *scene, int sound, int delay, signed char needsWindow) {
    if (delay > 0) {
        scene->soundDelay = delay;
        scene->delayedSound = sound;
        scene->delayedSoundNeedsWindow = needsWindow;
        return;
    }
    PlaySoundEffect(scene->soundB, sound);
}
