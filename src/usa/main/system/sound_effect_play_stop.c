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
