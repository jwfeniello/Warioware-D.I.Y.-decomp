/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRingBufferEntry main_02018080_usa_call
#define ConstructMpPeers main_0201abac_usa_call
#define MarkMpReceiversDone main_0201cfc8_usa_call
#define ClearMpChildSsid main_0201ea50_usa_call
#define ClearMpFoundParents main_0201ea74_usa_call
/* NAMES END */
#include "wwdiy/mic_input.h"
#include "wwdiy/multiplayer_calls.h"

/* The entry `age` steps back from the newest one of a ring of bytes (0 is
 * the newest). */
unsigned char *GetRingBufferEntry(ByteRing *ring, int age)
{
  int i;

  for (i = ring->next - 1 - age; i < 0; i += BYTE_RING_SIZE)
    ;
  return &ring->bytes[i];
}

/* ---- Local wireless ---- */

/* Manager: no buffers for the data of the peers (the constructor). */
void ConstructMpPeers(MpSRMgr *manager)
{
  unsigned int aid;

  for (aid = 0; aid < MP_MAX_PEERS; ++aid)
    manager->peers[aid].data = 0;
}

/* Manager: peer `aid` has left, so every receiver that waits for it counts
 * it as done. */
void MarkMpReceiversDone(MpSRMgr *manager, int aid)
{
  unsigned int i;
  MpRecvHandle *receiver;

  for (i = 0; i < MP_MAX_HANDLES; ++i) {
    receiver = manager->receivers[i];
    if (receiver != 0 && aid == receiver->aid)
      receiver->base.doneMask |= 1 << aid;
  }
}

/* Session: clears the 24 bytes a child sends to the parent it connects to. */
void ClearMpChildSsid(MpMgr *session)
{
  unsigned int i;

  for (i = 0; i < MP_CHILD_SSID_SIZE; ++i)
    session->pad1C78[i] = 0;
}

/* Session: forgets the parents found by scanning and the chosen one. */
void ClearMpFoundParents(MpMgr *session)
{
  int i;

  for (i = 0; i < MP_MAX_FOUND_PARENTS; ++i) {
    session->foundParents[i].timer = 0;
    session->scanResults[i].timer = 0;
  }
  session->chosenParent.timer = 0;
}
