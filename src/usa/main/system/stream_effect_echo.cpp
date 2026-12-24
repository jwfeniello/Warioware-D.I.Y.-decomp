#include "wwdiy/system.h"
typedef signed short s16;
typedef unsigned long u32;
typedef long s32;

/* Samples are kept for this many callbacks, one block of 0x444 bytes (546
 * samples) each. */
#define ECHO_BLOCKS SOUND_EFFECT_PERIOD
#define ECHO_BLOCK_SIZE 0x444

/* Stream effect 0 (SOUND_EFFECT_0), called for each block of the left and
 * right channels (`count` bytes, count / 2 samples each): an echo. Keeps the
 * last 15 blocks of both channels in the 32 KB work area (samples the left,
 * rate the right one) and mixes the oldest one into the new block, by
 * level/127 * 0.5. Does nothing when `skip` is set or there is no state or
 * work area. */
extern "C" void StreamEffectEcho(s16 *left, s16 *right, u32 count, int skip, void *arg) {
    if (skip != 0)
        return;
    SoundEffectState *state = (SoundEffectState *)arg;
    if (state == 0)
        return;
    if (state->samples == 0 || state->rate == 0)
        return;
    state->counter++;
    if (state->counter >= ECHO_BLOCKS)
        state->counter = 0;
    u32 newest = state->counter * ECHO_BLOCK_SIZE >> 1;
    u32 oldest = (state->counter + 1) % ECHO_BLOCKS * ECHO_BLOCK_SIZE >> 1;
    s16 *leftBlocks = state->samples;
    s16 *rightBlocks = (s16 *)state->rate;
    s32 mix = (state->level << 11) / 0x7f >> 1;
    for (u32 i = 0; i < count >> 1; i++) {
        (leftBlocks + newest)[i] = left[i];
        (rightBlocks + newest)[i] = right[i];
        left[i] = ((FX_ONE - mix) * (leftBlocks + newest)[i] + mix * (leftBlocks + oldest)[i]) / 4096;
        right[i] = ((FX_ONE - mix) * (rightBlocks + newest)[i] + mix * (rightBlocks + oldest)[i]) / 4096;
    }
}
