/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStreamEffect main_020060e8_usa_pointees
#define LoadFile target_02001304
#define StopSoundAndFreeBuffer target_020061c8
#define AllocWithFlags target_02002730
#define SetSoundParamsLocked target_0208f148
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK * LoadFile();
M2C_UNK * AllocWithFlags();
M2C_UNK SetSoundParamsLocked();
M2C_UNK MemFill32();
extern M2C_UNK target_020b7508;    /* the effect callbacks, enum SoundEffect */
extern M2C_UNK target_020bff18;    /* "/Sound/NoiseData1_32k.bin" */
extern M2C_UNK target_020bff34;    /* "/Sound/NoiseData2_Grange_32k.bin" */
void StopSoundAndFreeBuffer();

#define EFFECT_WORK_SIZE 0x8000

/* Selects the effect of the sound stream (the name SetStreamEffect is
 * wrong): stops the stream and frees the old effect data
 * (StopSoundAndFreeBuffer), installs the effect's callback with
 * sound->effect as its argument and resets its counter, then gives
 * effects 0 and 5 a cleared 32 KB work area (its second half as `rate`)
 * and effects 3 and 4 their noise file. Returns 0 for an effect out of
 * range, else 1. */
s32 SetStreamEffect(SoundSystem *sound, s32 effect) {
    M2C_UNK *buffer;
    M2C_UNK *noise1;
    M2C_UNK *noise2;

    StopSoundAndFreeBuffer();
    if ((effect < 0) || (effect >= SOUND_EFFECT_COUNT)) {
        return 0;
    }
    SetSoundParamsLocked(*(u32 *)((u8 *)&target_020b7508 + ((effect * 4))), &sound->effect);
    sound->effect.counter = 0;
    switch (effect) {
    default:
        break;
    case SOUND_EFFECT_0:
    case SOUND_EFFECT_5:
        buffer = AllocWithFlags(EFFECT_WORK_SIZE);
        sound->effectBuffer = buffer;
        sound->effect.samples = (short *) buffer;
        sound->effect.rate = (unsigned int *) (((u8 *)(sound->effectBuffer) + EFFECT_WORK_SIZE / 2));
        MemFill32(0, sound->effectBuffer, EFFECT_WORK_SIZE);
        break;
    case SOUND_EFFECT_NOISE:
        noise1 = LoadFile(&target_020bff18);
        sound->effectBuffer = noise1;
        sound->effect.samples = (short *) noise1;
        break;
    case SOUND_EFFECT_DISTORT:
        noise2 = LoadFile(&target_020bff34);
        sound->effectBuffer = noise2;
        sound->effect.samples = (short *) noise2;
        break;
    }
    return 1;
}
