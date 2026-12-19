/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackThreadMain ov005_022032f0_usa_ProcessTransferCompressionBuffer
#define MI_CpuCopy8 target_020956d8
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define MI_UncompressLZ8 target_02095860
#define MI_CompressLZFastImpl target_02095af8
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned U;
extern "C" {
void *AllocWithFlags(int, int);
void FreeHeapLocked(void *), MI_CpuCopy8(const void *, void *, U),
    MI_UncompressLZ8(const void *, void *);
U MI_CompressLZFastImpl(const void *source, U size, void *target, void *work, int);
}
#define LZ_WORK_SIZE 0x2400
/* CenterScene.transferBuffer, packSource, packSize, packOffset, packTarget and
 * transferSize; the scene comes in as bytes. */
#define TRANSFER_BUFFER 0x39fb4
#define PACK_SOURCE (*(void **)(scene + 0x4b1a8))
#define PACK_SIZE (*(U *)(scene + 0x4b1ac))
#define PACK_OFFSET (*(U *)(scene + 0x4b1b0))
#define PACK_TARGET (*(void **)(scene + 0x4b1b4))
#define PACKED_SIZE (*(U *)(scene + 0x4b1b8))

/* The pack thread's work, by packSize and transferSize (the packed bytes in
 * transferBuffer):
 *   both set         copies transferSize bytes, which were not packed, to
 *                    packTarget
 *   packSize only    packs packSize bytes of packSource into transferBuffer
 *                    (LZ77), or copies them if that does not save anything
 *   transferSize only  unpacks to packTarget; the data's first word says how
 *                    many bytes come out
 * transferSize is the size of the result, 0 if the packed data is too short to
 * be right. */
extern "C" void PackThreadMain(unsigned char *scene) {
  U size = PACK_SIZE;
  if (size && PACKED_SIZE) {
    MI_CpuCopy8((scene + TRANSFER_BUFFER) + PACK_OFFSET,
                    PACK_TARGET, PACKED_SIZE);
  } else if (size) {
    void *input = PACK_SOURCE;
    void *work = AllocWithFlags(LZ_WORK_SIZE, 0);
    U length = MI_CompressLZFastImpl(input, size, scene + TRANSFER_BUFFER, work, 0);
    if (work)
      FreeHeapLocked(work);
    if (!length || length >= size) {
      length = size;
      MI_CpuCopy8(input, scene + TRANSFER_BUFFER, size);
    }
    PACKED_SIZE = length;
  } else {
    unsigned char *input = (scene + TRANSFER_BUFFER) + PACK_OFFSET;
    U unpacked = *(U *)input >> 8;
    if (PACKED_SIZE < unpacked) {
      PACKED_SIZE = 0;
      return;
    }
    MI_UncompressLZ8(input, PACK_TARGET);
    PACKED_SIZE = unpacked;
  }
}
