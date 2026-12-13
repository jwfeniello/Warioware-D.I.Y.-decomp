/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEncodedRecordSize main_0201bebc_usa_GetEncodedRecordSize
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" void MpAssertFailed(int line);

/* Bytes EncodeRecordBlock produces for a record of this kind: the kind
 * byte plus the fields of the kind. */
extern "C" int GetEncodedRecordSize(MpSRMgr *manager, const MpRecord *record) {
  unsigned size = 0;
  size += 1;
  switch (record->kind) {
  case 1:
    size += 1;
    break;
  case 2:
    break;
  case MP_RECORD_PEER_STATE:
    size += 4;
    break;
  case MP_RECORD_OPEN:
    size += 5;
    break;
  case MP_RECORD_CLOSE:
    size += 4;
    break;
  case MP_RECORD_CLAIM:
    size += 4;
    break;
  case MP_RECORD_REJECT:
    size += 4;
    break;
  case 8:
    size += 9;
    break;
  case 9:
    size += 9;
    break;
  case 10:
    size += 9;
    break;
  default:
    MpAssertFailed(3464);
    break;
  }
  return size;
}
