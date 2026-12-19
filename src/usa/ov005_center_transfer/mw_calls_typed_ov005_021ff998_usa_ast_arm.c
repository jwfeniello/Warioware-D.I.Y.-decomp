/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLinkErrorMessage ov005_021ff998_usa_ast
#define gMpMgr target_021a2b34
#define HasTransferField0C target_0201daf4
#define GetTransferStateByte target_0201dc54
#define GetTransferChannelMode target_0201dc78
#define CountActiveChannels target_0201e204
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern void *gMpMgr;
int HasTransferField0C();              /* MpMgr.wmBuffer: the session is set up */
int GetTransferStateByte();            /* resetting after an error */
int GetTransferChannelMode();          /* MpMgr.error */
unsigned int CountActiveChannels();

/* What is wrong with the wireless link, as a message id, or -1: "Cannot
 * perform DS Wireless Communications." after a fatal error, "Connection was
 * interrupted." if the partner is needed and has gone, "A connection error has
 * occurred." for a failed transfer, an unknown command or no session. Errors
 * are not reported while the session is still resetting. */
int GetLinkErrorMessage(CenterScene *scene)
{
  int error;
  unsigned char partnerNeeded;
  int fatal;
  int partnerGone;
  int failed;
  void *session;
  session = gMpMgr;
  fatal = 0;
  partnerNeeded = scene->watchesLinkInput;
  partnerGone = 0;
  failed = 0;
  if (GetTransferStateByte(session) != 0)
  {
    return -1;
  }
  if (HasTransferField0C(session) == 0)
  {
    return CENTER_MESSAGE(0x7B);
  }
  error = GetTransferChannelMode(session);
  switch (error)
  {
    case 5:
      failed = 1;
      break;
    case 4:
      partnerGone = 1;
      break;
    case 1:
      fatal = 1;
      break;
  }
  if (CountActiveChannels(session) < 2U)
  {
    partnerGone = 1;
  }
  if ((scene->linkFailed == 0) && (scene->link->badCommand == 0))
  {
  }
  else
  {
    failed = 1;
  }
  if (partnerNeeded == 0)
  {
    partnerGone = 0;
  }
  if (fatal != 0)
  {
    return CENTER_MESSAGE(0x7C);
  }
  if (partnerGone != 0)
  {
    return CENTER_MESSAGE(0x7A);
  }
  if (failed != 0)
  {
    return CENTER_MESSAGE(0x7B);
  }
  return -1;
}
