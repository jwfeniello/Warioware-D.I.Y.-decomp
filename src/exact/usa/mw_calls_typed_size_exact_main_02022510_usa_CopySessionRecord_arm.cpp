/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTransferConfig main_02022510_usa_CopySessionRecord
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Copies worker settings field by field (the name as one block). */
extern "C" void CopyTransferConfig(TransferConfig *out, const TransferConfig *in) {
  out->unknown0 = in->unknown0;
  out->unknown4 = in->unknown4;
  out->threadPriority = in->threadPriority;
  out->mode = in->mode;
  out->friendCapacity = in->friendCapacity;
  out->friendDataSize = in->friendDataSize;
  out->unknown18 = in->unknown18;
  out->unknown1C = in->unknown1C;
  out->unknown20 = in->unknown20;
  out->unknown24 = in->unknown24;
  out->name = in->name;
  out->dmaNo = in->dmaNo;
  out->sslPriority = in->sslPriority;
  out->flags = in->flags;
  out->unknown64 = in->unknown64;
  out->unknown68 = in->unknown68;
  out->unknown6C = in->unknown6C;
}
