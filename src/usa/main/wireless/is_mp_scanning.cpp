#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_lib_nitro.h"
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
