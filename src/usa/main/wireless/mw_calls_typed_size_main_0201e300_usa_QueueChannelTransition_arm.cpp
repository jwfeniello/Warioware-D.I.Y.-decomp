/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueMpStates main_0201e300_usa_QueueChannelTransition
#define AppendMpState target_0201edc4
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define GetMpTargetState target_0201e430
#define UpdateMpBusyFlag target_0201ebe0
#define LookupMpStepHandler target_0201d52c
#define QueueMpStates_data_020b781c target_020b781c
#define QueueMpStates_data_020b7820 target_020b7820
/* NAMES END */
#include "wwdiy/multiplayer.h"
class CMpMgr;
typedef void (CMpMgr::*StepHandler)();
/* The route table at 020b781c, 0x44 bytes per entry: from-state,
 * to-state, and up to 15 states to pass on the way, ended by
 * MP_STATE_END. */
struct Route {
  int from, to, via[15];
};
/* The same table seen from 020b7820 (the to-state of entry 0); reading
 * the to-state through Route compiles differently. */
struct RouteDestination {
  int to, rest[16];
};
#define MP_ROUTES 6
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
int GetMpTargetState(MpMgr *);
void AppendMpState(MpMgr *, int), UpdateMpBusyFlag(MpMgr *);
StepHandler LookupMpStepHandler(int, int);
extern Route QueueMpStates_data_020b781c[];
extern RouteDestination QueueMpStates_data_020b7820[];
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};

/* Queues the states that lead from the last queued state to `dest`:
 * a route from the route table, or `dest` itself when a single step
 * handler exists. Nothing is queued while the session has an error.
 * Returns 1 when queued. */
extern "C" int QueueMpStates(MpMgr *session, int dest) {
  InterruptGuard irq;
  if (session->error)
    return 0;
  int cur = GetMpTargetState(session);
  int found = 0;
  for (unsigned i = 0; i < MP_ROUTES; ++i) {
    Route *route = &QueueMpStates_data_020b781c[i];
    if (cur == route->from && dest == route->to) {
      for (int j = 0; j < 15; ++j) {
        if (route->via[j] == MP_STATE_END)
          break;
        AppendMpState(session, route->via[j]);
      }
      AppendMpState(session, QueueMpStates_data_020b7820[i].to);
      found = 1;
      break;
    }
  }
  if (!found && LookupMpStepHandler(cur, dest)) {
    AppendMpState(session, dest);
    found = 1;
  }
  if (!found)
    return 0;
  UpdateMpBusyFlag(session);
  return 1;
}
