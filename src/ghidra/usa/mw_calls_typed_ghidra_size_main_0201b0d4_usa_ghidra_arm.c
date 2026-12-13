/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveChannelEntryAt main_0201b0d4_usa_ghidra
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;

/* Field `offset` of remote port `index` (THIS) and of the one after it
 * (NEXT), addressed from the manager by byte offset: remotePorts starts at
 * 0x28 and MpRemotePort is 12 bytes, so the next one starts at 0x34. The
 * manager->remotePorts[index] form compiles differently. */
#define THIS_WORD(offset) (*(unsigned *)((u8 *)manager + index * 0xc + 0x28 + (offset)))
#define NEXT_WORD(offset) (*(unsigned *)((u8 *)manager + index * 0xc + 0x34 + (offset)))
#define THIS_BYTE(offset) (((u8 *)manager)[index * 0xc + 0x28 + (offset)])
#define NEXT_BYTE(offset) (((u8 *)manager)[index * 0xc + 0x34 + (offset)])

/* Removes remote port `index`, moving the later ones down field by field
 * (tag, aid, port, ready, removed, owner). The count is read as an int
 * in all three places; reading it as unsigned compiles differently. */
void RemoveChannelEntryAt(MpSRMgr *manager,unsigned index)

{
  if (*(int *)&manager->remotePortCount == 0) {
    return;
  }
  for (; index < *(int *)&manager->remotePortCount - 1U; index = index + 1) {
    THIS_WORD(0x0) = NEXT_WORD(0x0);
    THIS_BYTE(0x4) = NEXT_BYTE(0x4);
    THIS_BYTE(0x5) = NEXT_BYTE(0x5);
    THIS_BYTE(0x6) = NEXT_BYTE(0x6);
    THIS_BYTE(0x7) = NEXT_BYTE(0x7);
    THIS_WORD(0x8) = NEXT_WORD(0x8);
  }
  manager->remotePortCount = *(int *)&manager->remotePortCount - 1U;
  return;
}
