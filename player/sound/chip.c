/* Software model of the DS sound hardware (ARM7 registers 0x04000400-0x0400051f).

   The sound driver writes these registers exactly as on the DS; this file
   turns them into samples. Behaviour follows GBATEK "DS Sound":
     - 16 channels; PCM8, PCM16, IMA-ADPCM (ch 0-15), PSG square (ch 8-13),
       noise (ch 14-15).
     - Each channel's timer counts up at 33.513982 MHz / 2 from TMR and
       advances one sample per overflow. Output holds the latest sample
       (no interpolation).
     - Volume 0-127 (127 acts as 128), divider >> 0/1/2/4, pan 0-127
       (127 acts as 128), mixed, master volume 0-127, then 10-bit output
       with 0x200 bias, sampled every 1024 system cycles (~32728 Hz).
   Channel restarts are reported by the driver through snd7_chip_touch()
   (added to the channel setup/stop functions at build time) because the
   driver clears and sets the start bit within one pass. */
#include <string.h>
#include "chip.h"

unsigned char snd7_io[0x200];  /* offset from 0x04000400 */

#define CNT(ch) (*(unsigned *)(snd7_io + (ch) * 16 + 0x0))
#define SAD(ch) (*(unsigned *)(snd7_io + (ch) * 16 + 0x4))
#define TMR(ch) (*(unsigned short *)(snd7_io + (ch) * 16 + 0x8))
#define PNT(ch) (*(unsigned short *)(snd7_io + (ch) * 16 + 0xa))
#define LEN(ch) (*(unsigned *)(snd7_io + (ch) * 16 + 0xc))
#define SOUNDCNT (*(unsigned short *)(snd7_io + 0x100))

enum { FMT_PCM8, FMT_PCM16, FMT_ADPCM, FMT_PSG };

typedef struct {
    int running;
    int restart;          /* reprogrammed since the last start */
    unsigned timer;       /* 16-bit counter */
    int pos;              /* sample position; negative = start delay */
    int sample;           /* current output, signed 16-bit */
    /* ADPCM state, and the state saved at the loop start */
    int adpcm_value, adpcm_index, loop_value, loop_index;
    unsigned noise;
} Channel;

static Channel ch_state[16];

static const short adpcm_table[89] = {
    0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x0010, 0x0011, 0x0013, 0x0015,
    0x0017, 0x0019, 0x001C, 0x001F, 0x0022, 0x0025, 0x0029, 0x002D, 0x0032, 0x0037, 0x003C, 0x0042,
    0x0049, 0x0050, 0x0058, 0x0061, 0x006B, 0x0076, 0x0082, 0x008F, 0x009D, 0x00AD, 0x00BE, 0x00D1,
    0x00E6, 0x00FD, 0x0117, 0x0133, 0x0151, 0x0173, 0x0198, 0x01C1, 0x01EE, 0x0220, 0x0256, 0x0292,
    0x02D4, 0x031C, 0x036C, 0x03C3, 0x0424, 0x048E, 0x0502, 0x0583, 0x0610, 0x06AB, 0x0756, 0x0812,
    0x08E0, 0x09C3, 0x0ABD, 0x0BD0, 0x0CFF, 0x0E4C, 0x0FBA, 0x114C, 0x1307, 0x14EE, 0x1706, 0x1954,
    0x1BDC, 0x1EA5, 0x21B6, 0x2515, 0x28CA, 0x2CDF, 0x315B, 0x364B, 0x3BB9, 0x41B2, 0x4844, 0x4F7E,
    0x5771, 0x602F, 0x69CE, 0x7462, 0x7FFF};
static const signed char index_table[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

void snd7_chip_touch(int ch) {
    if (ch >= 0 && ch < 16) ch_state[ch].restart = 1;
}

void snd7_chip_reset(void) {
    memset(snd7_io, 0, sizeof snd7_io);
    memset(ch_state, 0, sizeof ch_state);
}

static void start(int ch) {
    Channel *c = &ch_state[ch];
    unsigned cnt = CNT(ch);
    int fmt = (cnt >> 29) & 3;
    c->running = 1;
    c->restart = 0;
    c->timer = TMR(ch);
    c->sample = 0;
    /* The hardware needs a few timer periods to fill its FIFO before the
       first sample (as measured on hardware and used by melonDS). */
    c->pos = fmt == FMT_ADPCM ? -11 : fmt == FMT_PSG ? -1 : -3;
    c->noise = 0x7fff;
    if (fmt == FMT_ADPCM) {
        unsigned header = *(const unsigned *)(SAD(ch) & ~3u);
        c->adpcm_value = (short)(header & 0xffff);
        c->adpcm_index = (header >> 16) & 0x7f;
        if (c->adpcm_index > 88) c->adpcm_index = 88;
        c->loop_value = c->adpcm_value;
        c->loop_index = c->adpcm_index;
    }
}

static void stop(int ch) {
    ch_state[ch].running = 0;
    CNT(ch) &= ~0x80000000u;
}

/* Advance one sample in the channel's data. */
static void next_sample(int ch) {
    Channel *c = &ch_state[ch];
    unsigned cnt = CNT(ch);
    int fmt = (cnt >> 29) & 3, repeat = (cnt >> 27) & 3;
    if (c->pos < 0) { ++c->pos; return; }
    if (fmt == FMT_PSG) {
        if (ch >= 14) {
            if (c->noise & 1) { c->noise = (c->noise >> 1) ^ 0x6000; c->sample = -0x7fff; }
            else { c->noise >>= 1; c->sample = 0x7fff; }
        } else if (ch >= 8) {
            int duty = (cnt >> 24) & 7;
            c->sample = (c->pos & 7) <= 6 - duty ? -0x7fff : 0x7fff;  /* high for duty+1 of 8 steps */
            c->pos = (c->pos + 1) & 7;
            return;
        } else
            c->sample = 0;
        ++c->pos;
        return;
    }
    const unsigned char *data = (const unsigned char *)(SAD(ch) & ~3u);
    int per_word = fmt == FMT_PCM8 ? 4 : fmt == FMT_PCM16 ? 2 : 8;
    int loop_start = PNT(ch) * per_word, total = (PNT(ch) + (LEN(ch) & 0x3fffff)) * per_word;
    int first = fmt == FMT_ADPCM ? 8 : 0;  /* ADPCM: the first word is the header */
    if (c->pos == 0) c->pos = first;
    if (c->pos >= total) {
        if (repeat == 1) {
            c->pos = loop_start;
            if (fmt == FMT_ADPCM) { c->adpcm_value = c->loop_value; c->adpcm_index = c->loop_index; }
        } else {
            stop(ch);
            c->sample = 0;
            return;
        }
    }
    switch (fmt) {
    case FMT_PCM8: c->sample = (signed char)data[c->pos] << 8; break;
    case FMT_PCM16: c->sample = ((const short *)data)[c->pos]; break;
    case FMT_ADPCM: {
        if (c->pos == loop_start && loop_start > first - 1) {
            c->loop_value = c->adpcm_value;
            c->loop_index = c->adpcm_index;
        }
        int nibble = (data[c->pos >> 1] >> ((c->pos & 1) * 4)) & 15;
        int step = adpcm_table[c->adpcm_index];
        int diff = step >> 3;
        if (nibble & 1) diff += step >> 2;
        if (nibble & 2) diff += step >> 1;
        if (nibble & 4) diff += step;
        if (nibble & 8) { c->adpcm_value -= diff; if (c->adpcm_value < -0x7fff) c->adpcm_value = -0x7fff; }
        else { c->adpcm_value += diff; if (c->adpcm_value > 0x7fff) c->adpcm_value = 0x7fff; }
        c->adpcm_index += index_table[nibble & 7];
        if (c->adpcm_index < 0) c->adpcm_index = 0;
        if (c->adpcm_index > 88) c->adpcm_index = 88;
        c->sample = c->adpcm_value;
        break;
    }
    }
    ++c->pos;
}

/* One output sample (1024 system cycles = 512 channel timer ticks). */
void snd7_chip_sample(short *left, short *right) {
    static const int shift[4] = {0, 1, 2, 4};
    long long l = 0, r = 0;
    for (int ch = 0; ch < 16; ++ch) {
        Channel *c = &ch_state[ch];
        unsigned cnt = CNT(ch);
        if (!(cnt & 0x80000000u)) { c->running = 0; continue; }
        if (!c->running || c->restart) start(ch);
        /* timer: 512 ticks per output sample */
        unsigned t = c->timer + 512;
        while (t >= 0x10000) {
            t = t - 0x10000 + TMR(ch);
            next_sample(ch);
            if (!c->running) break;
        }
        c->timer = t & 0xffff;
        if (!c->running) continue;
        int vol = cnt & 0x7f, pan = (cnt >> 16) & 0x7f;
        if (vol == 127) vol = 128;
        long long v = ((long long)c->sample * vol) >> shift[(cnt >> 8) & 3];  /* 16.7 */
        int rp = pan == 127 ? 128 : pan;
        l += v * (128 - rp);  /* 16.14 */
        r += v * rp;
    }
    int master = SOUNDCNT & 0x7f;
    if (master == 127) master = 128;
    if (!(SOUNDCNT & 0x8000)) master = 0;
    l = (l * master) >> 21;  /* back to 16-bit range */
    r = (r * master) >> 21;
    /* 10-bit DAC with 0x200 bias */
    int lo = (int)(l >> 6) + 0x200, ro = (int)(r >> 6) + 0x200;
    if (lo < 0) lo = 0; if (lo > 0x3ff) lo = 0x3ff;
    if (ro < 0) ro = 0; if (ro > 0x3ff) ro = 0x3ff;
    *left = (short)((lo - 0x200) << 6);
    *right = (short)((ro - 0x200) << 6);
}
