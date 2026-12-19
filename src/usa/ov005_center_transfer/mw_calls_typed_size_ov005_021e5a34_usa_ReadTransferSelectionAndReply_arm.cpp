/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadPartnerCommand ov005_021e5a34_usa_ReadTransferSelectionAndReply
#define AssertMpHandleBusy target_02018744
#define gMpMgr target_021a2b34
#define GetTransferChannelChecked target_0201d91c
#define ResetMpHandle target_020186dc
#define SetChannelItemParams target_02018c48
#define RegisterPendingChannelItem target_02019c64
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern unsigned char *gMpMgr;
unsigned char *GetTransferChannelChecked(unsigned char *manager);
void ResetMpHandle(void *handle), AssertMpHandleBusy(void *handle, int busy),
    SetChannelItemParams(void *handle, unsigned char *data, int size),
    RegisterPendingChannelItem(unsigned char *receiver, void *handle);
}
#define COMMAND_PORT 12
#define COMMANDS 10                        /* enum CenterLinkCommand */

/* The command the partner has sent, CENTER_LINK_NONE while there is none.
 * An unknown command or a failed transfer sets link->badCommand. `take`
 * makes the receiver ready for the next command; without it the same one
 * is read again. */
extern "C" int ReadPartnerCommand(CenterLink *link, int take) {
  unsigned char *manager = gMpMgr;
  unsigned char *channel = GetTransferChannelChecked(manager);
  unsigned char command = CENTER_LINK_NONE;
  int ended = 0;
  switch ((unsigned)link->commandIn.recv.base.state) {
  case MP_HANDLE_IDLE:
    ended = 1;
    break;
  case MP_HANDLE_REGISTERED:
  case MP_HANDLE_ACTIVE:
    break;
  case MP_HANDLE_DONE:
    if (link->receivedCommand < COMMANDS)
      command = link->receivedCommand;
    else
      link->badCommand = 1;
    ended = 1;
    break;
  case MP_HANDLE_FAILED:
    ended = 1;
    link->badCommand = 1;
    break;
  }
  if (ended && take) {
    ResetMpHandle(&link->commandIn);
    AssertMpHandleBusy(&link->commandIn, 0);
    *(int *)&link->commandIn.recv.port = COMMAND_PORT;
    int partner = manager[0x23c3];
    AssertMpHandleBusy(&link->commandIn, 0);
    *(int *)&link->commandIn.recv.aid = partner;
    SetChannelItemParams(&link->commandIn, &link->receivedCommand, 1);
    RegisterPendingChannelItem(channel, &link->commandIn);
  }
  return command;
}
