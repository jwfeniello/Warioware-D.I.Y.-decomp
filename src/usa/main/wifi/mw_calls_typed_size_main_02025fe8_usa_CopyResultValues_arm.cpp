/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnMyRecordIds main_02025fe8_usa_CopyResultValues
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* The smaller of two numbers, as a reference like std::min. */
static inline const int &Smaller(const int &a, const int &b) {
  return a < b ? a : b;
}

/* The storage's answer to TRANSFER_COMMAND_MY_RECORD_IDS: one row per
 * record, with its "recordid" field. Stores the number of records and as
 * many ids as the caller's array holds. */
extern "C" void OnMyRecordIds(int count, TransferField **rows, TransferWorker *worker) {
  if (!worker)
    TransferAssertFailed(7732);
  if (worker->recordIdCount)
    *worker->recordIdCount = count;
  if (worker->recordIds) {
    int n = Smaller(worker->recordIdCapacity, count);
    for (int i = 0; i < n; ++i) {
      if (rows[i]->type != TRANSFER_FIELD_INT)
        TransferAssertFailed(7747);
      worker->recordIds[i] = rows[i]->value;
    }
  }
}
