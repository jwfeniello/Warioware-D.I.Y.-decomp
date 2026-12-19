/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendLinkCommand ov005_021ff748_usa_variable_lifetimes
#define AssertMpHandleBusy target_02018744
#define gMpMgr target_021a2b34
#define RegisterChannelItem target_020199fc
#define GetTransferChannelChecked target_0201d91c
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define SetChannelRequestParams target_0201896c
#define WithdrawSentCommand target_021e6cbc
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned int u32;
typedef unsigned char u8;
extern int RegisterChannelItem();
extern int GetTransferChannelChecked();
extern u8 gMpMgr[];
extern unsigned int GetActiveChannelMask_0201e1ac();
extern void AssertMpHandleBusy();
extern void SetChannelRequestParams();
extern void WithdrawSentCommand();

/* Offsets in CenterLink: the command handle (commandOut) and its state, port,
 * AID and destination mask, and the byte it sends. */
#define COMMAND_OUT 152
#define COMMAND_STATE 156
#define COMMAND_PORT 192
#define COMMAND_AID 196
#define COMMAND_UNKNOWN30 200
#define COMMAND_DEST_MASK 204
#define SENT_COMMAND 292
#define LINK_INDEX (0x28E7C / 4)       /* CenterScene.link */
#define LINK_FAILED 0x28E8C            /* CenterScene.linkFailed */

/* Sends a one-byte command (enum CenterLinkCommand) to the partner on port 12.
 * If the one before is still under way the link is marked as failed. */
void  SendLinkCommand(void *scene, char command)
{
  int state; 
  int link; 
  int channel; 
  void *session; 
  void *manager; 
  int sent; 
  unsigned int destMask; 
  session = (void *)(*(u32 *)gMpMgr);
  link = *((u32 *)scene + LINK_INDEX);
  channel = GetTransferChannelChecked((void *)(*(u32 *)gMpMgr));
  state = *(u32 *)(link + COMMAND_STATE);
  manager = (void *)channel;
  if ( state == MP_HANDLE_REGISTERED )
  {
    sent = 0;
  }
  else if ( state == MP_HANDLE_ACTIVE )
  {
    sent = 0;
  }
  else
  {
    WithdrawSentCommand((void *)link);
    AssertMpHandleBusy((void *)(link + COMMAND_OUT), 0);
    *(u32 *)(link + COMMAND_PORT) = CENTER_PORT_REPLY;
    AssertMpHandleBusy((void *)(link + COMMAND_OUT), 0);
    *(u32 *)(link + COMMAND_AID) = 0;
    AssertMpHandleBusy((void *)(link + COMMAND_OUT), 0);
    *(u32 *)(link + COMMAND_UNKNOWN30) = 1;
    destMask = GetActiveChannelMask_0201e1ac(session, 0);
    AssertMpHandleBusy((void *)(link + COMMAND_OUT), 0);
    *(u32 *)(link + COMMAND_DEST_MASK) = destMask;
    *(u8 *)(link + SENT_COMMAND) = command;
    SetChannelRequestParams((void *)(link + COMMAND_OUT), (void *)(link + SENT_COMMAND), 1);
    RegisterChannelItem(manager, (void *)(link + COMMAND_OUT));
    sent = 1;
  }
  if ( sent == 0 )
    *((u8 *)scene + LINK_FAILED) = 1;
}
