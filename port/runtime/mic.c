// The microphone, as the ARM7 offers it: single samples, or a timer that
// fills a buffer in main memory. The sound comes from the default recording
// device of Windows, which is open only while the game is sampling.
//   WWDIY_MIC=-         silence, no device
//   WWDIY_MIC=file.wav  a 16-bit PCM file, over and over
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"

void arm7_reply(u32 command, u32 result);  // on the microphone's tag (arm7.c)

enum { SAMPLE = 0x40, AUTO_ON = 0x41, AUTO_OFF = 0x42, AUTO_ADJUST = 0x43, BUFFER_FULL = 0x51 };
enum { OK = 0, BAD_COMMAND = 1, BAD_PARAMETER = 2, BAD_STATUS = 3 };
enum { TYPE_12BIT = 1, TYPE_SIGNED = 2, TYPE_LOOP = 16 };
enum { LAST_ADDRESS = 0x027fff90, LAST_VALUE = 0x027fff94 };
enum { RAM = 0x02000000, RAM_END = 0x02400000 };

static int running;
static u32 type, buffer, buffer_size, period, position;
static double carry;

// ---- the recording device ----
enum { BLOCKS = 12, BLOCK_MAX = 1024, QUEUE = 1 << 14 };
static HWAVEIN device;
static WAVEHDR headers[BLOCKS];
static s16 blocks[BLOCKS][BLOCK_MAX];
static int next_block;
static s16 queue[QUEUE];
static u32 queue_in, queue_out;  // counts; the difference is what is waiting
static int filling;              // collecting a reserve before playing from it
static u32 reserve;

static u32 sample_rate(void) { return (u32)(33513982.0 / period + 0.5); }

static void device_open(void) {
    WAVEFORMATEX f = {0};
    f.wFormatTag = WAVE_FORMAT_PCM;
    f.nChannels = 1;
    f.nSamplesPerSec = sample_rate();
    f.wBitsPerSample = 16;
    f.nBlockAlign = 2;
    f.nAvgBytesPerSec = f.nSamplesPerSec * 2;
    queue_in = queue_out = 0;
    next_block = 0;
    filling = 1;
    reserve = f.nSamplesPerSec / 25;
    if (waveInOpen(&device, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        device = 0;
        port_status("No microphone found: the game hears silence");
        return;
    }
    u32 n = f.nSamplesPerSec / 100;
    if (n > BLOCK_MAX) n = BLOCK_MAX;
    for (int i = 0; i < BLOCKS; ++i) {
        memset(&headers[i], 0, sizeof headers[i]);
        headers[i].lpData = (char *)blocks[i];
        headers[i].dwBufferLength = n * 2;
        waveInPrepareHeader(device, &headers[i], sizeof headers[i]);
        waveInAddBuffer(device, &headers[i], sizeof headers[i]);
    }
    waveInStart(device);
    port_status("The game is listening to the microphone");
}

static void device_close(void) {
    if (!device) return;
    waveInReset(device);
    for (int i = 0; i < BLOCKS; ++i) waveInUnprepareHeader(device, &headers[i], sizeof headers[i]);
    waveInClose(device);
    device = 0;
}

static void device_read(void) {
    for (int i = 0; device && i < BLOCKS && (headers[next_block].dwFlags & WHDR_DONE); ++i) {
        WAVEHDR *h = &headers[next_block];
        for (u32 k = 0; k < h->dwBytesRecorded / 2; ++k) queue[queue_in++ % QUEUE] = blocks[next_block][k];
        waveInAddBuffer(device, h, sizeof *h);
        next_block = (next_block + 1) % BLOCKS;
    }
    // The game runs a little slower than the device, or stood still: skip.
    if (queue_in - queue_out > 4 * reserve) queue_out = queue_in - reserve;
}

static s16 device_sample(void) {
    static s16 last;
    if (filling && queue_in - queue_out < reserve) return last;
    filling = 0;
    if (queue_in == queue_out) { filling = 1; return last; }
    return last = queue[queue_out++ % QUEUE];
}

// ---- a sound file in its place ----
static s16 *file_samples;
static u32 file_count, file_rate;
static double file_at;

static void file_load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { port_log("microphone: no file %s", path); return; }
    u8 head[12], chunk[8], format[16] = {0};
    if (fread(head, 1, 12, f) == 12 && !memcmp(head, "RIFF", 4) && !memcmp(head + 8, "WAVE", 4))
        while (fread(chunk, 1, 8, f) == 8) {
            u32 size;
            memcpy(&size, chunk + 4, 4);
            if (!memcmp(chunk, "data", 4)) {
                u32 channels = format[2];
                if (format[0] != 1 || format[14] != 16 || !channels || size > 64u << 20) break;
                s16 *all = malloc(size + 2);
                u32 n = (u32)fread(all, 2 * channels, size / (2 * channels), f);
                for (u32 i = 0; i < n; ++i) all[i] = all[i * channels];
                memcpy(&file_rate, format + 4, 4);
                file_samples = all;
                file_count = n;
                break;
            }
            u32 want = !memcmp(chunk, "fmt ", 4) && size >= 16 ? 16 : 0;
            if (want && fread(format, 1, 16, f) != 16) break;
            fseek(f, (long)(size - want + (size & 1)), SEEK_CUR);
        }
    fclose(f);
    if (!file_count) port_log("microphone: %s is not a 16-bit PCM file", path);
}

static s16 file_sample(void) {
    if (!file_count) return 0;
    s16 v = file_samples[(u32)file_at];
    file_at += (double)file_rate / sample_rate();
    while (file_at >= file_count) file_at -= file_count;
    return v;
}

// ---- requests ----
static const char *source(void) {
    static const char *s = (const char *)1;
    if (s == (const char *)1) {
        s = getenv("WWDIY_MIC");
        if (s && strcmp(s, "-")) file_load(s);
    }
    return s;
}

// A sample as the DS's converter gives it: 12 bits at the top, 0x8000 is silence.
static u16 convert(s16 v) {
    u16 s = (u16)((v & ~15) ^ 0x8000);
    if (!(type & TYPE_12BIT)) s >>= 8;
    if (type & TYPE_SIGNED) s ^= type & TYPE_12BIT ? 0x8000 : 0x80;
    return s;
}

// `w`: the data of the request's packets. Two of them make a word.
void mic_request(u32 command, const u32 *w, int n) {
    u32 value[4] = {0};
    for (int i = 1; i + 1 < n && i < 7; i += 2) value[i / 2] = (w[i] & 0xffff) << 16 | (w[i + 1] & 0xffff);
    if (command == SAMPLE) {
        if (running) { arm7_reply(command, OK); return; }  // the newest sample is there already
        type = w[0] & 0xff;
        DS16(LAST_VALUE) = convert(0);
        DS32(LAST_ADDRESS) = LAST_VALUE;
        arm7_reply(command, OK);
    } else if (command == AUTO_ON) {
        if (running) { arm7_reply(command, BAD_STATUS); return; }
        if (value[0] < RAM || value[0] >= RAM_END || value[1] > RAM_END - value[0] || !value[1] || !value[2]) {
            arm7_reply(command, BAD_PARAMETER);
            return;
        }
        type = w[0] & 0xff;
        buffer = value[0];
        buffer_size = value[1];
        period = value[2];
        position = 0;
        carry = 0;
        DS16(LAST_VALUE) = 0;
        DS32(LAST_ADDRESS) = 0;
        if (port_verbose) port_log("microphone: %u Hz, type %02x, %u bytes at %08x", sample_rate(), type, buffer_size, buffer);
        if (!source()) device_open();
        running = 1;
        arm7_reply(command, OK);
    } else if (command == AUTO_OFF) {
        if (!running) { arm7_reply(command, BAD_STATUS); return; }
        running = 0;
        device_close();
        arm7_reply(command, OK);
    } else if (command == AUTO_ADJUST) {
        if (!running || !value[0]) { arm7_reply(command, running ? BAD_PARAMETER : BAD_STATUS); return; }
        period = value[0];
        if (device) { device_close(); device_open(); }
        arm7_reply(command, OK);
    } else {
        arm7_reply(command, BAD_COMMAND);
    }
}

// Once per frame: the samples taken during it.
void mic_frame(void) {
    if (!running) return;
    device_read();
    carry += (double)CYCLES_PER_FRAME / period;
    int n = (int)carry;
    carry -= n;
    while (n-- && running) {
        u16 v = convert(device ? device_sample() : file_sample());
        if (type & TYPE_12BIT) {
            DS16(buffer + position) = v;
            DS16(LAST_VALUE) = v;
            DS32(LAST_ADDRESS) = buffer + position;
            position += 2;
        } else {  // two at a time
            static u8 first;
            if (position & 1) {
                DS16(buffer + position - 1) = (u16)(first | v << 8);
                DS16(LAST_VALUE) = (u16)(first | v << 8);
                DS32(LAST_ADDRESS) = buffer + position - 1;
            } else {
                first = (u8)v;
            }
            ++position;
        }
        if (position < buffer_size) continue;
        position = 0;
        if (!(type & TYPE_LOOP)) { running = 0; device_close(); }
        arm7_reply(BUFFER_FULL, OK);
    }
}
