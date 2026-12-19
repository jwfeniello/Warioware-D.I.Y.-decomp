/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildSimpleSendPacket main_02018a20_usa_AppendIndexedBlock
#define MpAssertFailed target_0201856c
#define GetMpHandlePacketNumber target_02018a0c
#define GetSimpleSendOffset target_020189dc
#define SetMpHandleProgress target_02018b30
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned U;
typedef unsigned char u8;
extern "C" {
void MpAssertFailed(int line);
/* packet number: window * windowSize + packetIndex */
U GetMpHandlePacketNumber(MpSimpleSendHandle *);
/* byte offset of a packet: packet * packetSize, clamped to size */
U GetSimpleSendOffset(MpSimpleSendHandle *, U packet);
void SetMpHandleProgress(MpSimpleSendHandle *, U progress);
void MI_CpuCopy8(const void *source, void *destination, U size);
}
/* std::min and std::max, as references like the matched code has them. */
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }
static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }
/* the same as smaller() with the operands swapped; the order matters */
static inline const U &clampAvailable(const U &room, const U &block) {
  return block < room ? block : room;
}

/* CMpSimpleSendHandle's buildPacket (vtable slot 5): copies the next
 * packetSize bytes of the data (fewer at the end, at most `capacity`) into
 * `packet`, counts the packet and moves progress up to the next packet's
 * offset. Returns the index of the packet in the window. */
extern "C" int BuildSimpleSendPacket(MpSimpleSendHandle *sender, u8 *packet, U capacity) {
  MpSRHandle *base = &sender->send.base;
  if (base->packetIndex >= base->windowSize)
    MpAssertFailed(689);
  U offset = GetSimpleSendOffset(sender, GetMpHandlePacketNumber(sender));
  U amount = clampAvailable(base->size - offset, U(base->packetSize));
  amount = smaller(capacity, amount);
  if (sender->send.field30 < 1)
    MpAssertFailed(696);
  MI_CpuCopy8(sender->data + offset, packet, amount);
  ++base->packetIndex;
  SetMpHandleProgress(sender,
                      larger(GetSimpleSendOffset(sender, GetMpHandlePacketNumber(sender)),
                             U(base->progress)));
  return base->packetIndex - 1;
}
