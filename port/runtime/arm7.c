// The DS's second CPU, as far as the ARM9 can see it: words over the IPC
// FIFO. Sound goes to Nintendo's ARM7 sound driver (snd7.dll, built by
// player/sound/build_sound.py); the other services are answered here.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"

void io_fifo_push_to_arm9(u32 word);

static void (*snd7_init)(void (*)(u32, u32));
static void (*snd7_pxi)(u32, u32);
static void (*snd7_render)(short *, int);
static double (*snd7_rate)(void);

static void from_arm7(u32 tag, u32 data) { io_fifo_push_to_arm9((tag & 31) | (data << 6)); }

// ---- audio output ----
enum { BUFFERS = 6, MAX_SAMPLES = 2048 };
static HWAVEOUT wave;
static WAVEHDR headers[BUFFERS];
static short samples[BUFFERS][MAX_SAMPLES * 2];
static int next_buffer;
static double sample_carry;

void arm7_init(void) {
    DS32(0x027fff8c) = 0xffffffff;  // every ARM7 PXI handler is installed
    HMODULE m = LoadLibraryA("snd7.dll");
    if (!m) m = LoadLibraryA("../player/snd7.dll");
    if (!m) { port_log("no snd7.dll: no sound"); return; }
    snd7_init = (void *)GetProcAddress(m, "snd7_init");
    snd7_pxi = (void *)GetProcAddress(m, "snd7_pxi");
    snd7_render = (void *)GetProcAddress(m, "snd7_render");
    snd7_rate = (void *)GetProcAddress(m, "snd7_sample_rate");
    snd7_init(from_arm7);
    WAVEFORMATEX fmt = {0};
    fmt.wFormatTag = WAVE_FORMAT_PCM;
    fmt.nChannels = 2;
    fmt.nSamplesPerSec = 32768;
    fmt.wBitsPerSample = 16;
    fmt.nBlockAlign = 4;
    fmt.nAvgBytesPerSec = 32768 * 4;
    if (waveOutOpen(&wave, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) wave = 0;
}

// Once per frame: the sound produced during that frame.
void arm7_frame(void) {
    if (!snd7_render) return;
    sample_carry += snd7_rate() / 59.8261;
    int n = (int)sample_carry;
    sample_carry -= n;
    if (n > MAX_SAMPLES) n = MAX_SAMPLES;
    WAVEHDR *h = &headers[next_buffer];
    static int stuck = -1;
    if (stuck < 0) stuck = getenv("WWDIY_NOAUDIO") != 0;
    if (stuck || (wave && (h->dwFlags & WHDR_PREPARED) && !(h->dwFlags & WHDR_DONE))) {
        // Output is behind, or its device is gone: this frame's audio is
        // dropped, but the driver runs, since the game waits for it.
        static short dropped[MAX_SAMPLES * 2];
        snd7_render(dropped, n);
        return;
    }
    if (wave && (h->dwFlags & WHDR_PREPARED)) waveOutUnprepareHeader(wave, h, sizeof *h);
    snd7_render(samples[next_buffer], n);
    if (!wave) return;
    memset(h, 0, sizeof *h);
    h->lpData = (LPSTR)samples[next_buffer];
    h->dwBufferLength = (DWORD)n * 4;
    waveOutPrepareHeader(wave, h, sizeof *h);
    waveOutWrite(wave, h, sizeof *h);
    next_buffer = (next_buffer + 1) % BUFFERS;
}

// ---- the SPI devices (touch panel, power management, microphone, NVRAM) ----
// Requests are one or more words (START bit on the first, END on the last,
// command in bits 8-14 of the first); the ARM7 answers END | 0x8000 |
// command << 8 | result.
enum { TAG_NVRAM = 4, TAG_RTC = 5, TAG_TP = 6, TAG_SOUND = 7, TAG_PM = 8, TAG_MIC = 9 };
enum { START = 0x02000000, END = 0x01000000 };

static u32 spi_words[32][16];
static int spi_count[32];
static int tp_auto, tp_per_frame;

static void reply(u32 tag, u32 command, u32 result) { from_arm7(tag, END | 0x8000 | command << 8 | (result & 0xff)); }

void arm7_reply(u32 command, u32 result) { reply(TAG_MIC, command, result); }  // for mic.c
void mic_request(u32 command, const u32 *words, int count);
void mic_frame(void);

static void touch_sample(void) {
    u32 v = 0;
    if (host_touch) v = (u32)(host_touch_x * 16) | (u32)(host_touch_y * 16) << 12 | 1u << 24;
    DS16(0x027fffaa) = (u16)v;
    DS16(0x027fffac) = (u16)(v >> 16);
}

static void spi_request(u32 tag, const u32 *w, int n) {
    u32 command = w[0] >> 8 & 0x7f;
    switch (tag) {
    case TAG_TP:
        if (command == 0) touch_sample();
        if (command == 1) { tp_auto = 1; tp_per_frame = (int)(w[0] & 0xff) ? (int)(w[0] & 0xff) : 1; }
        if (command == 2) tp_auto = 0;
        reply(tag, command, 0);
        break;
    case TAG_PM:
        if (command == 0x65) {  // register read: the value comes back as REGnVALUE
            u32 reg = w[0] & 0xff;
            u32 value = reg == 0 ? 0x0d : 0;  // control: both screens' backlights and the sound amp on
            from_arm7(tag, END | 0x8000 | (0x70 + reg) << 8 | value);
        } else if (command == 0x67) {
            reply(tag, command, 0);
        } else {
            reply(tag, command, 0);
        }
        break;
    case TAG_MIC:
        mic_request(command, w, n);
        break;
    default:
        reply(tag, command, 0);
        break;
    }
}

// ---- real-time clock: the host's local time, BCD, in shared system work ----
static u8 bcd(int v) { return (u8)((v / 10) << 4 | v % 10); }

static void rtc_request(u32 data) {
    u32 command = data >> 8 & 0x7f;
    if (command >= 0x10 && command <= 0x12) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        u32 date = bcd(t.wYear % 100) | (u32)bcd(t.wMonth) << 8 | (u32)bcd(t.wDay) << 16 | (u32)(t.wDayOfWeek) << 24;
        u32 time = bcd(t.wHour) | (t.wHour >= 12 ? 0x40u : 0) | (u32)bcd(t.wMinute) << 8 | (u32)bcd(t.wSecond) << 16;
        if (command == 0x10) { DS32(0x027ffde8) = date; DS32(0x027ffdec) = time; }
        if (command == 0x11) DS32(0x027ffde8) = date;
        if (command == 0x12) DS32(0x027ffde8) = time;
    }
    from_arm7(TAG_RTC, 0x8000 | command << 8);
}

// ---- card backup (save data): a file next to the ROM ----
enum { TAG_FS = 11 };
extern const char *port_rom_path;
static u32 card_arg;  // the ARM9's CARDiCommandArg
static int card_expect_arg;
static u8 *save_data;
static u32 save_size;
static char save_path[MAX_PATH];

static void save_open(u32 size) {
    if (save_data && save_size >= size) return;
    if (!save_path[0]) {
        const char *env = getenv("WWDIY_SAVE");  // see card.c
        if (env && !strcmp(env, "-")) strcpy(save_path, "-");
        else if (env) snprintf(save_path, sizeof save_path, "%s.backup", env);
        else {
            snprintf(save_path, sizeof save_path, "%s", port_rom_path);
            char *dot = strrchr(save_path, '.');
            strcpy(dot ? dot : save_path + strlen(save_path), ".backup");
        }
    }
    u8 *p = (u8 *)malloc(size);
    memset(p, 0xff, size);
    if (save_data) memcpy(p, save_data, save_size);
    else {
        FILE *f = strcmp(save_path, "-") ? fopen(save_path, "rb") : 0;
        if (f) { size_t n = fread(p, 1, size, f); fclose(f); port_log("save: %s (%u bytes)", save_path, (u32)n); }
    }
    free(save_data);
    save_data = p;
    save_size = size;
}

static void save_flush(void) {
    if (!strcmp(save_path, "-")) return;
    FILE *f = fopen(save_path, "wb");
    if (f) { fwrite(save_data, 1, save_size, f); fclose(f); }
}

static void card_request(u32 req) {
    u32 a = card_arg;
    u32 src = DS32(a + 12), dst = DS32(a + 16), len = DS32(a + 20), total = DS32(a + 24);
    u32 result = 0;
    if (total) save_open(total);
    switch (req) {
    case 6:  // read
        if (save_data && src + len <= save_size) memcpy(DSPTR(dst), save_data + src, len);
        else result = 1;
        break;
    case 7: case 8:  // write / program
        if (save_data && dst + len <= save_size) { memcpy(save_data + dst, DSPTR(src), len); save_flush(); }
        else result = 1;
        break;
    case 9:  // verify
        if (!save_data || dst + len > save_size || memcmp(save_data + dst, DSPTR(src), len)) result = 1;
        break;
    case 10: case 11: case 15:  // erase page / sector / subsector
        if (save_data && dst + len <= save_size) { memset(save_data + dst, 0xff, len); save_flush(); }
        break;
    case 12:  // erase chip
        if (save_data) { memset(save_data, 0xff, save_size); save_flush(); }
        break;
    default:
        break;
    }
    if (port_verbose) port_log("card request %u src %08x dst %08x len %x -> %u", req, src, dst, len, result);
    DS32(a) = result;
    io_fifo_push_to_arm9(TAG_FS | 0x20 | 1u << 6);  // CARD_REQ_ACK, with the error bit as the SDK expects
}

// ---- words from the ARM9 ----
void arm7_receive(u32 word) {
    u32 tag = word & 31, data = word >> 6;
    if (tag == TAG_SOUND) {
        if (snd7_pxi) snd7_pxi(tag, data);
        return;
    }
    if (port_verbose) port_log("pxi to arm7: tag %u data %07x", tag, data);
    if (tag == TAG_RTC) { rtc_request(data); return; }
    if (tag == TAG_FS) {
        if (card_expect_arg) {
            card_arg = data;
            card_expect_arg = 0;
            io_fifo_push_to_arm9(TAG_FS | 0x20 | 1u << 6);
        } else if (data == 0) {
            card_expect_arg = 1;  // CARD_REQ_INIT: the argument block's address follows
        } else {
            card_request(data);
        }
        return;
    }
    if (tag == TAG_TP || tag == TAG_PM || tag == TAG_MIC || tag == TAG_NVRAM) {
        if (data & START) spi_count[tag] = 0;
        if (spi_count[tag] < 16) spi_words[tag][spi_count[tag]++] = data;
        if (data & END) spi_request(tag, spi_words[tag], spi_count[tag]);
        return;
    }
}

// Once per frame, besides sound: buttons, microphone and touch-panel
// auto-sampling.
void arm7_input_frame(void) {
    mic_frame();
    // As the ARM7 stores them, already in KEYINPUT's layout (the game ORs
    // this into KEYINPUT): X bit 10, Y bit 11, debug bit 13; 1 = released.
    u16 xy = 1u << 13;
    if (!(host_keys & 1024)) xy |= 1u << 10;
    if (!(host_keys & 2048)) xy |= 1u << 11;
    DS16(0x027fffa8) = xy;
    if (tp_auto)
        for (int i = 0; i < tp_per_frame; ++i) {
            touch_sample();
            from_arm7(TAG_TP, 0x10 << 8);
        }
}
