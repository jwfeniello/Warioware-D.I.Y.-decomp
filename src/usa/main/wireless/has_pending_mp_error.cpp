#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_lib_nitro.h"
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};

/* Whether an error was raised and not yet taken over (pendingError). */
extern "C" int HasPendingMpError(MpMgr *session) {
  int result;
  {
    InterruptGuard irq;
    result = session->pendingError != MP_ERROR_NONE;
  }
  return result;
}
