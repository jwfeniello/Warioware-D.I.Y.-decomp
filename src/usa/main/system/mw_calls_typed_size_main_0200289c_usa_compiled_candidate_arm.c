/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueDmaFill main_0200289c_usa_compiled_candidate
#define EnqueueDmaRequest target_02002b8c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;

void EnqueueDmaRequest(DmaQueue *, void *);

/* Queues a DMA fill of `size` bytes at `dest` with `value`, in 16-bit
 * units when `width` is DMA_WIDTH_16 and 32-bit ones otherwise (the name
 * QueueDmaFill is wrong). The command is a DmaCommand; its
 * target word is built with masks (address, channel 3 at bits 28-29, the
 * width at bit 30, fill at bit 31) and the width is tested twice, as in
 * the matched source: the DmaTarget bitfields compile to one test less. */
void QueueDmaFill(DmaQueue *queue, s32 dest, s32 value, s32 size, s32 width) {
    struct {
        s32 source;
        s32 target;
        s32 size;
        s32 owned;
    } command;

    s32 bit;
    s32 wide;

    command.target = (((command.target & 0xF0000000) | (dest & ~0xF0000000)) & ~0x30000000) | 0x30000000;
    if (width != DMA_WIDTH_16) {
        wide = 1;
    } else {
        wide = 0;
    }
    command.source = value;
    if (wide != 0) {
        bit = 1;
    } else {
        bit = 0;
    }
    command.target = (((command.target & ~0x40000000) | ((u32) (bit << 0x1F) >> 1)) & ~0x80000000) | 0x80000000;
    command.size = size;
    command.owned = 0;
    EnqueueDmaRequest(queue, &command.source);
}
