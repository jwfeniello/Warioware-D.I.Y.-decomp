/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveSimplePacket main_02018c8c_usa_WriteIndexedBlock
#define MpAssertFailed target_0201856c
#define GetSimpleRecvOffset target_02018d64
#define GetMpHandlePacketNumber target_02018a0c
#define SetMpHandleProgress target_02018b30
#define IsExpectedPacket target_02018ba0
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned U;
typedef unsigned char u8;
extern "C" {
void MpAssertFailed(int line);
U GetMpHandlePacketNumber(MpSimpleRecvHandle *);
/* byte offset of a packet: packet * packetSize, clamped to size */
U GetSimpleRecvOffset(MpSimpleRecvHandle *, U packet);
void SetMpHandleProgress(MpSimpleRecvHandle *, U progress);
int IsExpectedPacket(MpSimpleRecvHandle *, U packet);
void MI_CpuCopy8(const void *source, void *destination, U size);
}
/* std::min, as a reference like the matched code has it. */
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

/* CMpSimpleRecvHandle's receive function (vtable slot 4): when `packet` is
 * the expected packet of the window, copies its `size` bytes to their
 * place in the buffer, counts it and moves progress to the next packet's
 * offset. Other packets are ignored. */
extern "C" void ReceiveSimplePacket(MpSimpleRecvHandle *receiver, u8 *data, U size,
                                  U packet) {
  MpSRHandle *base = &receiver->recv.base;
  if (IsExpectedPacket(receiver, packet)) {
    U offset = GetSimpleRecvOffset(receiver, base->windowSize * base->window + packet);
    U count = smaller(receiver->bufferSize - offset, size);
    if (!count)
      MpAssertFailed(829);
    MI_CpuCopy8(data, receiver->buffer + offset, count);
    if (base->packetIndex >= base->windowSize)
      MpAssertFailed(834);
    ++base->packetIndex;
    SetMpHandleProgress(receiver, GetSimpleRecvOffset(receiver, GetMpHandlePacketNumber(receiver)));
  }
}
