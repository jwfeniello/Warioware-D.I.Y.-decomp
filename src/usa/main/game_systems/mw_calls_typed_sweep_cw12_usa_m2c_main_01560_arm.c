/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTempoForPitch main_0203465c_usa_m2c_sweep_cw12_natural
#define _s32_div_f target_020b3f68
/* NAMES END */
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
