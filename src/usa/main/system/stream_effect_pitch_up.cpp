#include "wwdiy/system.h"
typedef signed short s16;
typedef unsigned long u32;
typedef long s32;

extern "C" int FX_Div(int a, int b);

/* Samples are kept for this many callbacks, one block of 0x444 bytes (546
 * samples) each. */
#define ECHO_BLOCKS SOUND_EFFECT_PERIOD
#define ECHO_BLOCK_SIZE 0x444
#define SAMPLE_MAX 0x7fff
#define SAMPLE_MIN (-0x8000)

/* SOUND_EFFECT_5 of the sound stream: raises the pitch. Each block is squeezed
 * to a shorter time (level 127 makes it half as long), faded in and out, and
 * laid over the end of the block before, so that the sound stays continuous;
 * the result is scaled and clipped. `left` and `right` are `count` bytes of
 * 16-bit samples, changed in place. Like the echo (StreamEffectEcho) it keeps
 * its blocks in the work area (samples the left, rate the right one) and does
 * nothing when `skip` is set or there is no state or work area. */
extern "C" void StreamEffectPitchUp(s16 *left, s16 *right, u32 count, int skip, void *arg) {
    s16 nextLeft, nextRight, r, l;
    s32 mixedRight, mixedLeft;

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
    /* The squeezed block is built in the block of the next callback; its
     * second half moves to that block's start at the end. */
    u32 work = (state->counter + 1) % ECHO_BLOCKS * ECHO_BLOCK_SIZE >> 1;
    u32 current = state->counter * ECHO_BLOCK_SIZE >> 1;
    s16 *leftBlocks = state->samples;
    s16 *rightBlocks = (s16 *)state->rate;
    s32 shift = (state->level << 12) / 0x7f >> 1;
    u32 samples = count >> 1;
    s32 scale = FX_ONE - shift;
    s32 length = (s32)(samples * scale) >> 12;
    s32 ramp = length / 4;
    u32 half = samples >> 1;

    for (u32 i = 0; i < samples; i++) {
        (leftBlocks + work)[i] = 0;
        (rightBlocks + work)[i] = 0;
    }
    for (int k = 0; k < length; k++) {
        int gain = scale;
        if (k < length / 4)
            gain = gain * k / ramp;
        if (k > length - ramp)
            gain = gain * (length - k) / ramp;
        s32 at = FX_Div(k << 12, scale);
        s32 index = at >> 12;
        if (index >= samples)
            break;
        l = left[index];
        r = right[index];
        if (index + 1 < count >> 1) {
            s32 part = at - (index << 12);
            nextLeft = left[index + 1];
            nextRight = right[index + 1];
            l = l + part * (nextLeft - l) / 4096;
            r = r + part * (nextRight - r) / 4096;
        }
        (leftBlocks + work)[k] = l * gain / 4096;
        (rightBlocks + work)[k] = r * gain / 4096;
        if (k < (s32)half) {
            s32 to = k + half;
            (leftBlocks + current)[to] = (leftBlocks + work)[k];
            (rightBlocks + current)[to] = (rightBlocks + work)[k];
        }
    }
    s32 mix = shift * 3 / 4;
    mix += FX_ONE * 3 / 4;
    for (u32 i = 0; i < samples; i++) {
        l = (leftBlocks + work)[i];
        r = (rightBlocks + work)[i];
        nextLeft = (leftBlocks + current)[i];
        nextRight = (rightBlocks + current)[i];
        mixedLeft = (l + nextLeft * 3 / 4) * mix / 4096;
        mixedRight = (r + nextRight * 3 / 4) * mix / 4096;
        if (mixedLeft > SAMPLE_MAX)
            mixedLeft = SAMPLE_MAX;
        else if (mixedLeft < SAMPLE_MIN)
            mixedLeft = SAMPLE_MIN;
        if (mixedRight > SAMPLE_MAX)
            mixedRight = SAMPLE_MAX;
        else if (mixedRight < SAMPLE_MIN)
            mixedRight = SAMPLE_MIN;
        left[i] = mixedLeft;
        right[i] = mixedRight;
    }
    for (int k = 0; k < (int)half; k++) {
        (leftBlocks + work)[k] = (leftBlocks + work + half)[k];
        (rightBlocks + work)[k] = (rightBlocks + work + half)[k];
    }
    for (u32 i = half; i < samples; i++) {
        (leftBlocks + work)[i] = 0;
        (rightBlocks + work)[i] = 0;
    }
}
