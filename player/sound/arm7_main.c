/* The DS sound CPU (ARM7) as a native module: Nintendo's sound driver plus
   the sound chip model, run on a cycle-accurate clock.

   On the DS the driver thread wakes every SND_PROC_INTERVAL OS ticks
   (0xAA8 = 174592 system cycles = 170.5 output samples) for its periodic
   work, and also whenever the ARM9 posts commands. The pass itself is the
   same as SndThread in the SDK's snd_main.c. */
#include <nitro/types.h>
#include <nitro/snd/common/main.h>
#include <nitro/snd/common/global.h>
#include <nitro/snd/common/exchannel.h>
#include <nitro/snd/common/seq.h>
#include <nitro/snd/common/alarm.h>
#include <nitro/snd/common/command.h>
#include <nitro/snd/common/util.h>
#include <nitro/snd/common/work.h>
#include "chip.h"

#define EXPORT __declspec(dllexport)
#define CYCLES_PER_SAMPLE 1024
#define CYCLES_PER_INTERVAL (SND_PROC_INTERVAL * 64)

extern u64 snd_host_ticks;
extern void (*pxi_peer)(u32 tag, u32 data);
void pxi_receive(u32 tag, u32 data);

static u64 cycles, next_interval;
static int wake_pending;

/* The SDK posts a wake-up message to the sound thread; run a pass soon. */
BOOL SND_SendWakeupMessage(void) { wake_pending = 1; return TRUE; }

static void pass(BOOL periodic) {
    SND_UpdateExChannel();
    SND_CommandProc();
    SND_SeqMain(periodic);
    SND_ExChannelMain(periodic);
    SND_UpdateSharedWork();
    (void)SND_CalcRandom();
}

EXPORT void snd7_init(void (*send_to_arm9)(u32 tag, u32 data)) {
    pxi_peer = send_to_arm9;
    snd7_chip_reset();
    SND_CommandInit();
    /* SndThread start-up */
    SND_ExChannelInit();
    SND_SeqInit();
    SND_AlarmInit();
    SND_Enable();
    SND_SetOutputSelector(SND_OUTPUT_MIXER, SND_OUTPUT_MIXER, SND_CHANNEL_OUT_MIXER, SND_CHANNEL_OUT_MIXER);
    SND_SetMasterVolume(SND_MASTER_VOLUME_MAX);
    cycles = 0;
    next_interval = 0x10000ull * 64;  /* SND_ALARM_COUNT_P1: first periodic pass */
}

/* A word from the ARM9 over the PXI FIFO. */
EXPORT void snd7_pxi(u32 tag, u32 data) {
    pxi_receive(tag, data);
    if (wake_pending) {
        wake_pending = 0;
        pass(FALSE);
    }
}

/* Produce `count` stereo samples, running the driver on schedule. */
EXPORT void snd7_render(short *out, int count) {
    for (int i = 0; i < count; ++i) {
        while (cycles >= next_interval) {
            snd_host_ticks = next_interval / 64;
            pass(TRUE);
            next_interval += CYCLES_PER_INTERVAL;
        }
        snd7_chip_sample(&out[2 * i], &out[2 * i + 1]);
        cycles += CYCLES_PER_SAMPLE;
        snd_host_ticks = cycles / 64;
    }
}

EXPORT double snd7_sample_rate(void) { return 33513982.0 / CYCLES_PER_SAMPLE; }

