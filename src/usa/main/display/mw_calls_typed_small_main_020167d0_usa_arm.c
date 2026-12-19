/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeCanvasEffectBuffers main_020167d0_usa_call
#define InitTileLayer main_0201683c_usa_body
#define SetTileLayer main_02016854_usa_body
#define InitHelpText main_02016fac_usa_body
#define RestartHelpText main_02017330_usa_call
#define SetHelpTextAndRestart main_020176ac_usa_call
#define ConstructMic main_020176e8_usa_body
#define DestructMic main_02017718_usa_call
#define DeleteMic main_02017738_usa_call
#define FreeMicSampling main_02017828_usa_call
#define SetMicAmpSetting main_02017858_usa_call
#define InvalidateAndCopySamples main_02017a84_usa_call
#define ResetPitchDetector main_02017b60_usa_call
#define PushRingBufferByte main_02017ef0_usa_body
#define FreeHeapLocked target_0200274c
#define gMicVtable target_020c0904
#define OS_IsRunOnEmulator target_02093934
#define OperatorDelete_02002878 target_02002878
#define StopMicSampling target_020178dc
#define DC_InvalidateRange target_02093df0
#define MIi_CpuCopy32 target_02095540
#define MI_CpuFill8 target_0209561c
#define PM_SetAmpGain target_0209bc68
/* NAMES END */
#include "wwdiy/canvas.h"
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The start of CMic, the microphone (see StartMicSampling). */
typedef struct Mic {
    const void *vtable;
    void *buffer;                  /* 0x04 the sample ring buffer (heap) */
    u32 bufferSize;                /* 0x08 bytes */
    int amp;                       /* 0x0C SetMicAmpSetting */
    u8 autoParam[0x2C - 0x10];     /* 0x10 NitroSDK MICAutoParam */
    u8 sampling : 1;               /* 0x2C auto sampling started */
} Mic;

/* CMic's pitch detector (CMic + 0x30; see DetectPitch). */
typedef struct PitchDetector {
    u8 pad0[0xD84];                /* the sine table, the window and the FFT */
    int magnitude[128];            /* 0xD84 of the spectrum's bins */
    int frequency;                 /* 0xF84 Hz */
    int note;                      /* 0xF88 MIDI note number, 0 none */
    int cents;                     /* 0xF8C */
    int peak;                      /* 0xF90 largest |sample| */
    int bin;                       /* 0xF94 the strongest bin */
    int centroid;                  /* 0xF98 */
} PitchDetector;
CANVAS_FIELD(PitchDetector, frequency, 0xF84);

/* A ring of the last 32 bytes (GetRingBufferEntry reads it). */
#define RING_BYTES 32
typedef struct ByteRing {
    u8 bytes[RING_BYTES];
    int count;                     /* 0x20 entries, at most RING_BYTES */
    int next;                      /* 0x24 index the next byte goes to */
} ByteRing;

extern void *const gMicVtable[];      /* CMic's vtable */

void FreeHeapLocked(void *block);
void OperatorDelete_02002878(void *object);
void target_02017330(SceneHelpText *help);     /* RestartHelpText, below */
void target_02017828();                        /* FreeMicSampling, below */
void StopMicSampling();
int OS_IsRunOnEmulator(void);
void DC_InvalidateRange(void *start, u32 size);
void MIi_CpuCopy32(const void *source, void *destination, u32 size);
void MI_CpuFill8(void *destination, int value, u32 size);
void PM_SetAmpGain(int amp);

/* Frees the buffers of a canvas effect (InitCanvasEffectBuffers and the like)
 * when it has ended. */
void FreeCanvasEffectBuffers(CanvasBitmap *canvas)
{
    if (canvas->buffers[2] != 0) {
        FreeHeapLocked(canvas->buffers[2]);
        canvas->buffers[2] = 0;
    }
    if (canvas->buffers[3] != 0) {
        FreeHeapLocked(canvas->buffers[3]);
        canvas->buffers[3] = 0;
    }
    if (canvas->buffers[0] != 0) {
        FreeHeapLocked(canvas->buffers[0]);
        canvas->buffers[0] = 0;
    }
    if (canvas->buffers[1] != 0) {
        FreeHeapLocked(canvas->buffers[1]);
        canvas->buffers[1] = 0;
    }
}

/* A tile layer that shows nothing yet, meant for the main screen's BG0. */
void InitTileLayer(CanvasTileLayer *layer)
{
    layer->surface = 0;
    layer->target = GRAPHICS_MAIN_ENGINE | GRAPHICS_BG;
    layer->tile = 0;
}

/* Chooses the canvas a tile layer shows, and the BG or sprites (GRAPHICS_*
 * flags) and first VRAM tile it uses. UploadTileLayer sends the pixels. */
void SetTileLayer(CanvasTileLayer *layer, const CanvasSurface *surface, u32 target, unsigned short tile)
{
    layer->surface = surface;
    layer->target = target;
    layer->tile = tile;
}

/* The scrolling help line before it has a BG or a text. */
void InitHelpText(SceneHelpText *help)
{
    help->target = 0;
    help->scroll = 0;
    help->penX = 0;
    help->color = 1;
    help->speed = 1;
    help->text = 0;
    help->nextText = 0;
    help->textIndex = 0;
    help->heightTiles = 0;
    help->finished = 0;
    help->changed = 1;
}

#define SCREEN_WIDTH 256

/* Clears the help line and starts its text again, entering from the right
 * edge of the screen. */
void RestartHelpText(SceneHelpText *help)
{
    ((const MenuCharCanvasMethods *)help->charCanvas.methods)->clear(&help->charCanvas, 1);
    help->penX = SCREEN_WIDTH;
    help->textIndex = 0;
    help->scroll = 0;
    help->finished = 0;
    help->color = 2;
}

/* Shows `text` on the help line from its start, also when it is the text
 * already shown (SetHelpText lets that run on). */
void SetHelpTextAndRestart(SceneHelpText *help, const char *text)
{
    target_02017330(help);
    help->text = text;
}

/* CMic's constructor: no sample buffer (InitMicSampling makes one), not
 * sampling. */
void ConstructMic(Mic *mic)
{
    mic->vtable = gMicVtable;
    mic->buffer = 0;
    mic->bufferSize = 0;
    mic->amp = 1;
    mic->sampling = 0;
}

/* CMic's destructor and deleting destructor; the microphone, the argument of
 * FreeMicSampling, is still in its register. */
Mic *DestructMic(Mic *mic)
{
    mic->vtable = gMicVtable;
    target_02017828();
    return mic;
}

Mic *DeleteMic(Mic *mic)
{
    mic->vtable = gMicVtable;
    target_02017828();
    OperatorDelete_02002878(mic);
    return mic;
}

/* Stops the sampling and frees the sample buffer. */
void FreeMicSampling(Mic *mic)
{
    StopMicSampling();                     /* (mic), still in its register */
    if (mic->buffer != 0) {
        FreeHeapLocked(mic->buffer);
        mic->buffer = 0;
    }
    mic->bufferSize = 0;
}

/* Sets the microphone's amplification (probably the gain): a change is sent to
 * the ARM7. OS_IsRunOnEmulator always lets it. */
void SetMicAmpSetting(Mic *mic, int amp)
{
    if (mic->amp != amp) {
        mic->amp = amp;
        if (OS_IsRunOnEmulator() == 0) {
            PM_SetAmpGain(amp);
        }
    }
}

/* Copies samples out of the buffer the ARM7 writes: what the data cache holds
 * of them is thrown away first. */
void InvalidateAndCopySamples(const void *samples, void *destination, u32 size)
{
    if (size != 0) {
        DC_InvalidateRange((void *)samples, size);
        MIi_CpuCopy32(samples, destination, size);
    }
}

/* Clears the results of a pitch detection: no note. */
void ResetPitchDetector(PitchDetector *detector)
{
    MI_CpuFill8(detector->magnitude, 0, sizeof(detector->magnitude));
    detector->frequency = 0;
    detector->note = 0;
    detector->cents = 0;
    detector->peak = 0;
    detector->centroid = 0;
    detector->bin = 0;
}

/* Adds a byte to a ring of 32, over the oldest one when it is full; the note
 * tracker keeps the latest notes in two of them (PushTrackedNote). */
void PushRingBufferByte(ByteRing *ring, u8 value)
{
    ring->bytes[ring->next] = value;
    ring->next = ring->next + 1;
    if (ring->next >= RING_BYTES) {
        ring->next = 0;
    }
    if (ring->count < RING_BYTES) {
        ring->count = ring->count + 1;
    }
}
