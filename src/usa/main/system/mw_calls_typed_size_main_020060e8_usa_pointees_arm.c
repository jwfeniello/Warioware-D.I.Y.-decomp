/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStreamEffect main_020060e8_usa_pointees
#define LoadFile target_02001304
#define StopStreamEffect target_020061c8
#define AllocWithFlags target_02002730
#define NNS_SndCaptureSetOutputEffectCallback target_0208f148
#define MIi_CpuClearFast target_02095568
#define gStreamEffects target_020b7508
#define str_Sound_NoiseData1_32k_bin target_020bff18
#define str_Sound_NoiseData2_Grange_32k_bin target_020bff34
/* NAMES END */
#include "wwdiy/system.h"

int *LoadFile();
int *AllocWithFlags();
void NNS_SndCaptureSetOutputEffectCallback();
void MIi_CpuClearFast();
void StopStreamEffect();
extern unsigned int gStreamEffects[SOUND_EFFECT_COUNT];  /* the effect callbacks, enum SoundEffect */
extern char str_Sound_NoiseData1_32k_bin[];     /* "/Sound/NoiseData1_32k.bin" */
extern char str_Sound_NoiseData2_Grange_32k_bin[];     /* "/Sound/NoiseData2_Grange_32k.bin" */

#define EFFECT_WORK_SIZE 0x8000

/* Selects the effect of the sound stream: stops the stream and frees the old
 * effect data (StopStreamEffect), installs the effect's callback with
 * sound->effect as its argument and resets its counter, then gives effects 0
 * and 5 a cleared 32 KB work area (its second half as `rate`) and effects 3
 * and 4 their noise file. Returns 0 for an effect out of range, else 1. */
int SetStreamEffect(SoundSystem *sound, int effect) {
    int *buffer;
    int *noise1;
    int *noise2;

    StopStreamEffect();
    if ((effect < 0) || (effect >= SOUND_EFFECT_COUNT)) {
        return 0;
    }
    NNS_SndCaptureSetOutputEffectCallback(gStreamEffects[effect], &sound->effect);
    sound->effect.counter = 0;
    switch (effect) {
    default:
        break;
    case SOUND_EFFECT_0:
    case SOUND_EFFECT_5:
        buffer = AllocWithFlags(EFFECT_WORK_SIZE);
        sound->effectBuffer = buffer;
        sound->effect.samples = (short *)buffer;
        sound->effect.rate = (unsigned int *)((unsigned char *)sound->effectBuffer + EFFECT_WORK_SIZE / 2);
        MIi_CpuClearFast(0, sound->effectBuffer, EFFECT_WORK_SIZE);
        break;
    case SOUND_EFFECT_NOISE:
        noise1 = LoadFile(str_Sound_NoiseData1_32k_bin);
        sound->effectBuffer = noise1;
        sound->effect.samples = (short *)noise1;
        break;
    case SOUND_EFFECT_DISTORT:
        noise2 = LoadFile(str_Sound_NoiseData2_Grange_32k_bin);
        sound->effectBuffer = noise2;
        sound->effect.samples = (short *)noise2;
        break;
    }
    return 1;
}
