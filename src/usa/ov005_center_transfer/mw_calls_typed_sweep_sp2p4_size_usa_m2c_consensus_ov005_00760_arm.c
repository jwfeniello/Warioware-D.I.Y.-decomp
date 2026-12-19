/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayCenterSoundLater ov005_02201d50_usa_m2c_consensus_sweep_sp2p4_byte_s
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/center_exchange.h"
void PlaySoundEffect(void *, int);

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
