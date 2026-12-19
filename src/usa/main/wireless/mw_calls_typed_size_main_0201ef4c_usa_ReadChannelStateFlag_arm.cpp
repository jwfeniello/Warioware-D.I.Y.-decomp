/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMpScanning main_0201ef4c_usa_ReadChannelStateFlag
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};

/* Whether a WM scan is running (MpMgr.scanning). */
extern "C" int IsMpScanning(MpMgr *session) {
  int result;
  {
    InterruptGuard irq;
    result = session->scanning;
  }
  return result;
}
