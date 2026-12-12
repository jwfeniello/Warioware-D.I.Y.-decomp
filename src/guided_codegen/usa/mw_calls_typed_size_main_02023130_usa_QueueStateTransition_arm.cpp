/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueStateTransition main_02023130_usa_QueueStateTransition
#define AppendStateSlot target_0202340c
#define GetLastConnectionState target_0202324c
#define LookupMappedPair target_02023050
#define UpdateStateBusyFlag target_020262cc
/* NAMES END */
class State;
typedef int (State::*Callback)();
struct Path {
  int from, to, steps[15];
};
struct Paths {
  Path rows[3];
};
extern "C" {
extern Paths target_020b7a7c;
int GetLastConnectionState(State *);
Callback LookupMappedPair(State *, int, int);
void AppendStateSlot(State *, int), UpdateStateBusyFlag(State *);
}

extern "C" int QueueStateTransition(State *s, int next) {
  Paths paths = target_020b7a7c;
  int current = GetLastConnectionState(s);
  int found = 0;
  for (unsigned i = 0; i < 3; ++i) {
    Path *p = &paths.rows[i];
    if (current == p->from && next == p->to) {
      for (int j = 0; j < 15; ++j) {
        if (p->steps[j] == 3)
          break;
        AppendStateSlot(s, p->steps[j]);
      }
      AppendStateSlot(s, paths.rows[i].to);
      found = 1;
      break;
    }
  }
  if (!found) {
    if (LookupMappedPair(s, current, next)) {
      AppendStateSlot(s, next);
      found = 1;
    }
  }
  if (!found)
    return 0;
  UpdateStateBusyFlag(s);
  return 1;
}
