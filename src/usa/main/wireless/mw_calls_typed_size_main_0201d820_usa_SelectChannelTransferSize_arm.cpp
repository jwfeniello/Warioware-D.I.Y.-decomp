/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMpPacketDataSize main_0201d820_usa_SelectChannelTransferSize
#define GetMpConfig target_0201eb90
#define FitsChannelPacketSize target_0201f358
#define GetMpParentPacketSize target_0201d3ec
#define GetMpChildPacketSize target_0201d454
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* Returns the configuration block, &session->ggid (asserting the WM
 * buffers are not allocated yet); calling it for every access is the
 * retail shape. */
int *GetMpConfig(MpMgr *);
unsigned GetMpParentPacketSize(void *), GetMpChildPacketSize(void *);
int FitsChannelPacketSize(unsigned, unsigned, unsigned);
}
/* Word indices in the configuration block. */
enum { CONFIG_PARENT_DATA_SIZE = 3, CONFIG_CHILD_DATA_SIZE = 4 }; /* MpMgr.parentDataSize, childDataSize */

/* Picks the largest even packet data size (2 to 512) for which both MP
 * packet sizes fit FitsChannelPacketSize for field24 AIDs, the parent
 * packet stays within 508 bytes and the child packet within 510, and
 * stores it as both parentDataSize and childDataSize. */
extern "C" void SelectMpPacketDataSize(MpMgr *session) {
  unsigned best;
  unsigned children;
  unsigned parentSize;
  unsigned childSize;
  unsigned n;
  children = session->field24;
  best = 0;
  for (n = 2; n <= 512; n += 2) {
    GetMpConfig(session)[CONFIG_PARENT_DATA_SIZE] = n;
    GetMpConfig(session)[CONFIG_CHILD_DATA_SIZE] = n;
    parentSize = (unsigned short)GetMpParentPacketSize(session->srMgr);
    childSize = (unsigned short)GetMpChildPacketSize(session->srMgr);
    if (!FitsChannelPacketSize(parentSize, childSize, children) || parentSize > 508 || childSize > 510)
      break;
    best = n;
  }
  GetMpConfig(session)[CONFIG_PARENT_DATA_SIZE] = best;
  GetMpConfig(session)[CONFIG_CHILD_DATA_SIZE] = best;
}
