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
int target_0202324c(State *);
Callback target_02023050(State *, int, int);
void target_0202340c(State *, int), target_020262cc(State *);
}

extern "C" int main_02023130_usa_QueueStateTransition(State *s, int next) {
  Paths paths = target_020b7a7c;
  int current = target_0202324c(s);
  int found = 0;
  for (unsigned i = 0; i < 3; ++i) {
    Path *p = &paths.rows[i];
    if (current == p->from && next == p->to) {
      for (int j = 0; j < 15; ++j) {
        if (p->steps[j] == 3)
          break;
        target_0202340c(s, p->steps[j]);
      }
      target_0202340c(s, paths.rows[i].to);
      found = 1;
      break;
    }
  }
  if (!found) {
    if (target_02023050(s, current, next)) {
      target_0202340c(s, next);
      found = 1;
    }
  }
  if (!found)
    return 0;
  target_020262cc(s);
  return 1;
}
