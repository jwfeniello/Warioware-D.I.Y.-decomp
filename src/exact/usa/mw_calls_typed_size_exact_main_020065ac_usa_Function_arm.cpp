typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 target_020b3f68(s32 num, s32 den);
}

struct State { u32 counter; u8 vol; u8 pad[3]; s16 *hist; };

extern "C" void main_020065ac_usa_Function(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    s32 mix; s32 gain[2]; /* [0] = unity, [1] = dry gain */ State *state; s32 echo; u32 off; s16 *hist; u32 i;
    if (skip != 0)
        return;
    state = (State *)arg;
    if (state == 0 || state->hist == 0)
        return;
    state->counter = state->counter + 1;
    if (state->counter >= 15)
        state->counter = 0;
    mix = target_020b3f68(state->vol << 12, 0x7f);
    off = (count * state->counter) >> 1;
    hist = state->hist;
    gain[1] = (gain[0] = 0x1000) - mix;
    echo = target_020b3f68(mix * 0x46, 0x64);
    {
    for (i = 0; i < (count >> 1); i++) {
        left[i] = (s16)((gain[1] * left[i] + echo * (hist + off)[i]) / 4096);
        right[i] = (s16)((gain[1] * right[i] + echo * (hist + off)[i]) / 4096);
    }}
}
