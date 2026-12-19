/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect main_02005ba4_usa_m2c
#define StopSoundEffect main_02005bb0_usa_m2c
#define NNS_SndPlayerStopSeq target_0208c230
#define NNS_SndArcPlayerStartSeq target_0208e930
/* NAMES END */
void NNS_SndPlayerStopSeq();
void NNS_SndArcPlayerStartSeq();

/* Plays a sound effect: (player, sound number). The arguments pass through in
 * their registers. */
void PlaySoundEffect(void) {
    NNS_SndArcPlayerStartSeq();
}

/* Stops the sound of a player: (player, frames to fade out in). */
void StopSoundEffect(void) {
    NNS_SndPlayerStopSeq();
}
