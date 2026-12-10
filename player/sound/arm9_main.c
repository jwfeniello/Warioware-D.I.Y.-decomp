/* ARM9 side of the player's sound: Nintendo's SND command layer and
   NitroSystem sound archive player, talking to the ARM7 module (snd7.dll)
   through direct calls in place of the PXI FIFO, plus audio output.

   The player calls snd_host_init() once, snd_host_frame() once per 60 Hz
   frame (as the game calls NNS_SndMain from its frame loop), and
   snd_host_output() to produce audio for that frame. */
#include <nitro/misc.h>
#include <nitro/os.h>
#include <nitro/snd.h>
#include <nnsys/snd.h>
#include <nnsys/fnd.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <mmsystem.h>

extern void (*pxi_peer)(u32 tag, u32 data);
void pxi_receive(u32 tag, u32 data);

static void (*arm7_init)(void (*)(u32, u32));
static void (*arm7_pxi)(u32, u32);
static void (*arm7_render)(short *, int);
static double (*arm7_rate)(void);

static NNSSndArc arc;
static NNSSndHeapHandle heap;
static double sample_carry;
static int ready;

static void to_arm7(u32 tag, u32 data) { arm7_pxi(tag, data); }
static void to_arm9(u32 tag, u32 data) { pxi_receive(tag, data); }

/* Audio output: a ring of waveOut buffers fed once per frame. */
enum { BUFFERS = 6, MAX_FRAME = 1200 };
static HWAVEOUT wave;
static WAVEHDR headers[BUFFERS];
static short buffers[BUFFERS][MAX_FRAME * 2];
static int next_buffer;
static FILE *wav_file;
static unsigned wav_samples;

int snd_host_init(const char *sdat_path, const char *wav_path) {
    HMODULE m = LoadLibraryA("snd7.dll");
    if (!m) return 0;
    arm7_init = (void *)GetProcAddress(m, "snd7_init");
    arm7_pxi = (void *)GetProcAddress(m, "snd7_pxi");
    arm7_render = (void *)GetProcAddress(m, "snd7_render");
    arm7_rate = (void *)GetProcAddress(m, "snd7_sample_rate");
    FILE *f = fopen(sdat_path, "rb");
    if (!f || !arm7_init) return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    void *sdat = malloc(size);
    fread(sdat, 1, size, f);
    fclose(f);

    pxi_peer = to_arm7;
    arm7_init(to_arm9);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(&arc, sdat);
    static unsigned char heap_memory[4 << 20];
    heap = NNS_SndHeapCreate(heap_memory, sizeof heap_memory);
    NNS_SndArcPlayerSetup(heap);
    /* What the microgame player has loaded: the always-resident common
       group (system sounds, Wario's OK/NG voices), the instrument and drum
       notes, and the action sound effects. */
    if (!NNS_SndArcLoadGroup(0, heap)) return 0;  /* GROUP_COMMON1 */
    NNS_SndArcLoadGroup(1, heap);  /* GROUP_INST1 */
    NNS_SndArcLoadGroup(2, heap);  /* GROUP_PETIT1 */

    int rate = (int)(arm7_rate() + 0.5);
    if (wav_path) {
        wav_file = fopen(wav_path, "wb");
        unsigned char header[44] = {0};
        if (wav_file) fwrite(header, 1, 44, wav_file);
    } else {
        WAVEFORMATEX fmt = {WAVE_FORMAT_PCM, 2, (DWORD)rate, (DWORD)rate * 4, 4, 16, 0};
        waveOutOpen(&wave, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL);
    }
    ready = 1;
    return 1;
}

void snd_host_frame(void) {
    if (ready) NNS_SndMain();
}

/* Produce one 60 Hz frame of audio (545 or 546 samples). */
void snd_host_output(void) {
    if (!ready) return;
    sample_carry += arm7_rate() / 59.8261;  /* DS frame rate */
    int count = (int)sample_carry;
    sample_carry -= count;
    if (count > MAX_FRAME) count = MAX_FRAME;
    short *buf = buffers[next_buffer];
    arm7_render(buf, count);
    if (wav_file) {
        fwrite(buf, 4, count, wav_file);
        wav_samples += count;
        return;
    }
    if (!wave) return;
    WAVEHDR *h = &headers[next_buffer];
    if (h->dwFlags & WHDR_PREPARED) {
        while (!(h->dwFlags & WHDR_DONE)) Sleep(1);
        waveOutUnprepareHeader(wave, h, sizeof *h);
    }
    memset(h, 0, sizeof *h);
    h->lpData = (LPSTR)buf;
    h->dwBufferLength = count * 4;
    waveOutPrepareHeader(wave, h, sizeof *h);
    waveOutWrite(wave, h, sizeof *h);
    next_buffer = (next_buffer + 1) % BUFFERS;
}

void snd_host_close(void) {
    if (wav_file) {
        unsigned rate = (unsigned)(arm7_rate() + 0.5), bytes = wav_samples * 4;
        unsigned char h[44] = {'R', 'I', 'F', 'F'};
        unsigned v;
        v = 36 + bytes; memcpy(h + 4, &v, 4);
        memcpy(h + 8, "WAVEfmt ", 8);
        v = 16; memcpy(h + 16, &v, 4);
        h[20] = 1; h[22] = 2;
        memcpy(h + 24, &rate, 4);
        v = rate * 4; memcpy(h + 28, &v, 4);
        h[32] = 4; h[34] = 16;
        memcpy(h + 36, "data", 4);
        memcpy(h + 40, &bytes, 4);
        fseek(wav_file, 0, SEEK_SET);
        fwrite(h, 1, 44, wav_file);
        fclose(wav_file);
        wav_file = NULL;
    }
}

/* File system: the archive is in memory, so these are never reached. */
BOOL FS_IsAvailable(void) { return TRUE; }
