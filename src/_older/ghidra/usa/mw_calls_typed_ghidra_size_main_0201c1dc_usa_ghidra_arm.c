/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMpRecord main_0201c1dc_usa_ghidra
#define SetMpPeer target_0201ae58
#define AddChannelEntry target_0201afa8
#define MarkChannelEntry target_0201b050
#define QueueChannelCommandRecord target_0201be58
#define CancelWindowRecords target_0201c0ac
#define HandleResendRecord target_0201c788
#define HandleWindowDoneRecord target_0201c8e8
#define HandleWindowReplyRecord target_0201ce94
#define HandleClaimRecord target_0201cf28
#define HandleRejectRecord target_0201cf74
/* NAMES END */
#include "wwdiy/multiplayer.h"

typedef unsigned int uint;
extern void SetMpPeer();
extern void AddChannelEntry();
extern void MarkChannelEntry();
extern void QueueChannelCommandRecord();
extern void CancelWindowRecords();
extern void HandleResendRecord();
extern void HandleWindowDoneRecord();
extern void HandleWindowReplyRecord();
extern void HandleClaimRecord();
extern void HandleRejectRecord();

/* Acts on a record received from `aid` (decoded by the record receivers).
 * The callees are declared without prototypes, as in the matched source,
 * so each argument is passed with the width written here. */
void HandleMpRecord(MpSRMgr *manager, MpRecord *record, unsigned char aid)

{
  uint aidWord;
  
  aidWord = (uint)aid;
  switch(record->kind) {
  case MP_RECORD_NONE:
    break;
  case MP_RECORD_1:
    if (manager->field1514 == record->u.bytes[0]) {
      manager->field1514 = manager->field1514 + 1;
    }
    break;
  case MP_RECORD_2:
    manager->field151A = 1;
    break;
  case MP_RECORD_PEER_STATE:
    SetMpPeer(manager,(uint)record->u.peer.aid,(unsigned char)record->u.peer.state,record->u.peer.value,0);
    break;
  case MP_RECORD_OPEN:
    AddChannelEntry(manager,aid,record->u.port.port,MP_RECORD_TAG(record));
    break;
  case MP_RECORD_CLOSE:
    MarkChannelEntry(manager,aid,MP_RECORD_TAG(record));
    break;
  case MP_RECORD_CLAIM:
    HandleClaimRecord(manager,aidWord,MP_RECORD_TAG(record));
    break;
  case MP_RECORD_REJECT:
    HandleRejectRecord(manager,aidWord,MP_RECORD_TAG(record));
    break;
  case MP_RECORD_8:
    HandleResendRecord(manager,aidWord,record->u.port.tag,(uint)record->u.port.port,record->u.port.packet);
    break;
  case MP_RECORD_9:
    QueueChannelCommandRecord(manager,aid,record->u.window.tag,record->u.window.window,(uint)record->u.window.port);
    HandleWindowDoneRecord(manager,aidWord,record->u.window.tag,record->u.window.window,(uint)record->u.window.port);
    break;
  case MP_RECORD_10:
    CancelWindowRecords(manager,aid,record->u.window.tag,record->u.window.window,(uint)record->u.window.port);
    HandleWindowReplyRecord(manager,aidWord,record->u.window.tag,record->u.window.window,(uint)record->u.window.port);
  }
  return;
}
