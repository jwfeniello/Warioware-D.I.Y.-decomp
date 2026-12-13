/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnLoginDone main_0202453c_usa_backend
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern void TransferAssertFailed();

/* DWC_LoginAsync's callback (DWCLoginCallback: error, profileID, param):
 * asserts that the login call is in flight and not yet answered, then
 * marks it answered with the error. */
void OnLoginDone(int error, int profileId, TransferWorker *worker)
{
  if (worker == 0) {
    TransferAssertFailed(0x1679);
  }
  if (worker->initialized == 0) {
    TransferAssertFailed(0x167a);
  }
  if (worker->slots[0].answered != 0) {
    TransferAssertFailed(0x167b);
  }
  worker->slots[0].answered = 1;
  worker->slots[0].value = error;
  return;
}
