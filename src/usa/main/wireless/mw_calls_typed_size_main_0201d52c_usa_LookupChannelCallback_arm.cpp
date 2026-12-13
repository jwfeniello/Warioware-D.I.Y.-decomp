/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupMpStepHandler main_0201d52c_usa_LookupChannelCallback
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/multiplayer.h"
class CMpMgr;
/* A step handler: a member function of CMpMgr (8 bytes; the handlers are
 * 0x0201f498-0x0201fba0). */
typedef void (CMpMgr::*StepHandler)();
/* The step table at 020b76cc, 16 bytes per entry: from-state, to-state,
 * handler. */
struct StepEntry {
  int from, to;
  StepHandler handler;
};
/* The same table seen from 020b76d4, the handler of entry 0, so that the
 * handler is the first member; reading it through StepEntry compiles
 * differently. */
struct HandlerView {
  StepHandler handler;
  int nextFrom, nextTo;
};
extern "C" {
extern StepEntry target_020b76cc[];
extern HandlerView target_020b76d4[];
extern StepHandler gNoCallback;
}
#define MP_STEP_HANDLERS 21

/* Returns the handler that moves the session from state `from` to the
 * adjacent state `to` (enum MpState), or a null handler when the two are
 * not adjacent. */
extern "C" StepHandler LookupMpStepHandler(int from, int to) {
  for (unsigned i = 0; i < MP_STEP_HANDLERS; ++i) {
    if (from == target_020b76cc[i].from && to == target_020b76cc[i].to) {
      return target_020b76d4[i].handler;
    }
  }
  return gNoCallback;
}
