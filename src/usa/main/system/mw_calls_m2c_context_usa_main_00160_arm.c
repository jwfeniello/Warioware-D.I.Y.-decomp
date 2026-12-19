/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundOnce main_02005bbc_usa_context
#define PlaySoundIfEnabled main_02005b84_usa_context
#define NNS_SndArcPlayerStartSeq target_0208e930
/* NAMES END */
#include "wwdiy/system.h"

void NNS_SndArcPlayerStartSeq();

/* The word block at data_0219f010; the byte at 0xD0 (BSS before the backup
 * device) allows sounds, probably a sound option. */
extern unsigned char target_0219f010[];
#define SOUND_ALLOWED target_0219f010[0xD0]

/* A sound handle of a screen. */
typedef struct SoundPlayer {
    int handle;
    unsigned char playing;             /* 0x4 set by PlaySoundOnce */
} SoundPlayer;

/* Plays a sound effect unless the handle has already played one; the caller
 * clears `playing` to allow the next (StopSoundPlayer). */
void PlaySoundOnce(SoundPlayer *player, int sound) {
    if (player->playing != 0) {
        return;
    }
    NNS_SndArcPlayerStartSeq(player, sound);
    player->playing = 1;
}

/* Plays a sound effect if sounds are allowed. */
void PlaySoundIfEnabled(int player, int sound) {
    if (SOUND_ALLOWED == 0) {
        return;
    }
    NNS_SndArcPlayerStartSeq(player, sound);
}
