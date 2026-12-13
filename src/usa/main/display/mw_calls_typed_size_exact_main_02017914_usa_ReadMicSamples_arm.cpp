/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadMicSamples main_02017914_usa_ReadMicSamples
#define InvalidateAndCopySamples target_02017a84
#define ReturnZero_02093934 target_02093934
#define MI_CpuFill8 target_0209561c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

/* The start of CMic, the microphone (see FlushAndStartDmaTransfer). */
struct Mic {
    const void *vtable;
    u32 buffer;            /* 0x04 the sample ring buffer, as an address */
    u32 bufferSize;        /* 0x08 bytes */
    int amp;               /* 0x0C */
    s32 type;              /* 0x10 MICAutoParam.type */
    u8 pad14[0x2C - 0x14];
    u8 sampling : 1;       /* 0x2C auto sampling started */
};

extern "C" int ReturnZero_02093934(void);
/* Probably MIC_GetLastSamplingAddress: the address of the newest sample. */
extern "C" u32 target_0209b2dc(void);
extern "C" void MI_CpuFill8(void *dst, int value, u32 size);
/* Invalidates the source from the data cache, then copies. */
extern "C" void InvalidateAndCopySamples(u32 src, void *dst, u32 size);
extern "C" int _s32_div_f(int a, int b);

/* MICSamplingType MIC_SAMPLING_TYPE_SIGNED_12BIT: 16-bit signed samples. */
#define MIC_TYPE_SIGNED_12BIT 3

#pragma always_inline on

/* Copies the newest `size` bytes of samples (ending at the last sampled
 * address, wrapping around the ring buffer) to `dst` and removes their
 * average (DC offset), clamped to 16 bits. Only for a running sampler of
 * signed 12-bit samples, with `size` at most the buffer size and `dst` and
 * `size` multiples of 4; returns 1 on success. When the last sample
 * address is not inside the buffer `dst` is zeroed and 0 returned. */
extern "C" int ReadMicSamples(Mic *mic, s16 *dst, u32 size) {
    if (size > mic->bufferSize)
        return 0;
    if ((u32)dst & 3)
        return 0;
    if (size & 3)
        return 0;
    if (mic->sampling) {
        switch (mic->type) {
        case MIC_TYPE_SIGNED_12BIT: {
            u32 last;
            if (ReturnZero_02093934() != 0)
                last = 0;
            else
                last = target_0209b2dc();
            u32 base;
            if (last == 0 || last < (base = mic->buffer) || last >= mic->bufferSize + base) {
                MI_CpuFill8(dst, 0, size);
                return 0;
            }
            u32 len = mic->bufferSize;
            u32 start = (last & ~3) - size;
            if (start < base) {
                /* Wrapped: the older part is at the end of the buffer. */
                u32 tail = base - start;
                InvalidateAndCopySamples(start + len, dst, tail);
                InvalidateAndCopySamples(mic->buffer, (u8 *)dst + tail, size - tail);
            } else {
                InvalidateAndCopySamples(start, dst, size);
            }
            int count = size >> 1;
            int sum = 0;
            for (int i = 0; i < count; i++)
                sum += dst[i];
            int average = _s32_div_f(sum, count);
            for (int i = 0; i < count; i++) {
                int v = dst[i] - average;
                if (v > 0x7fff)
                    v = 0x7fff;
                if (v < -0x8000)
                    v = -0x8000;
                dst[i] = v;
            }
            return 1;
        }
        }
    }
    return 0;
}
