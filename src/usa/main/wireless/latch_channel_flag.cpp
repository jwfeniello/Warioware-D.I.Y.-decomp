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

/* Copies field17C9 to field17C8 with interrupts off (once a frame, from
 * UpdateChannelState). */
extern "C" void LatchChannelFlag(MpMgr *session) {
  {
    InterruptGuard irq;
    session->field17C8 = session->field17C9;
  }
}
