/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundOutputMode main_020060b8_usa_context
#define NNS_SndCaptureChangeOutputEffect target_0208f074
/* NAMES END */
void NNS_SndCaptureChangeOutputEffect();

#define SETTING_SPEAKERS 0
#define SETTING_HEADPHONES 1
#define OUTPUT_EFFECT_SPEAKERS 0           /* the sound library's values */
#define OUTPUT_EFFECT_HEADPHONES 2

/* Applies the sound output setting (SAVE_FLAG_SOUND_MODE): 0 "for listening
 * through the DS system speakers" (message 0x180009), 1 "makes the game sound
 * better through headphones" (0x18000a). `sound` is not used. */
void SetSoundOutputMode(int sound, int setting) {
    switch (setting) {
    case SETTING_SPEAKERS:
        NNS_SndCaptureChangeOutputEffect(OUTPUT_EFFECT_SPEAKERS);
        return;
    case SETTING_HEADPHONES:
        NNS_SndCaptureChangeOutputEffect(OUTPUT_EFFECT_HEADPHONES);
        return;
    }
}
