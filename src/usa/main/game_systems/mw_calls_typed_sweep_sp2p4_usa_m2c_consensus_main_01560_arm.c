/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMicrogameWonSound main_0203411c_usa_m2c_consensus_sweep_sp2p4_byte
#define PlayMicrogameLostSound main_02034144_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void PlaySoundEffect(void *, int);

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
