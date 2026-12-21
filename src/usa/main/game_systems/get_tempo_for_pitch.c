unsigned short _s32_div_f();

#define SEMITONES 12

/* The tempo at which a song sounds `semitones` higher or lower: `bpm` rises in
 * even steps to twice the tempo an octave up and falls to half of it an octave
 * down. */
int GetTempoForPitch(int bpm, int semitones) {
    int scaled;

    if (semitones == 0) {
        return bpm;
    }
    scaled = bpm * semitones;
    if (semitones > 0) {
        return bpm + _s32_div_f(scaled, SEMITONES);
    }
    return bpm + _s32_div_f(scaled, SEMITONES * 2);
}
