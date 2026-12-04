typedef unsigned char uchar;
extern "C" {
int target_02022cec(uchar *), target_02093410(uchar *), target_02094b6c();
void target_02020fe4(uchar *), target_020936b0(int), target_02094b80(int),
    target_020934dc(uchar *), target_02023c3c(uchar *);
void target_020219a8(uchar *, int *), target_02021984(uchar *, int *),
    target_02021960(uchar *, int *), target_0202193c(uchar *, int *);
}
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(saved); }
};

extern "C" void main_0202178c_usa_ReleaseWorkerResources(uchar *state) {
  uchar workerStopped;
  int status;

  if (state[0x0] != '\0') {
    if (state[0x1] == '\0') {
      while (status = target_02022cec(state), status == 0) {
        target_02020fe4(state);
        target_020936b0(10);
      }
    }
    if (state[0x1] == '\0') {
      {
        InterruptGuard guard;
        state[0x3112] = '\x01';
      }
      while (status = target_02093410((state + 0x1050)), status == 0) {
        {
          InterruptGuard guard;
          workerStopped = state[0x3111];
        }
        if (workerStopped != '\0')
          break;
        target_020936b0(1);
      }
      while (status = target_02093410((state + 0x1050)), status == 0) {
        target_020934dc((state + 0x1050));
        target_020936b0(1);
      }
      state[0x3112] = '\0';
    }
    target_020219a8(state, (int *)(state + 0x98));
    target_020219a8(state, (int *)(state + 0x94));
    target_020219a8(state, (int *)(state + 0x90));
    target_02021984(state, (int *)(state + 0x88));
    target_02021984(state, (int *)(state + 0x84));
    target_02021960(state, (int *)(state + 0x80));
    target_020219a8(state, (int *)(state + 0x7c));
    *(int *)(state + 0x8c) = 0;
    target_0202193c(state, (int *)(state + 0x78));
    target_0202193c(state, (int *)(state + 0x31c0));
    target_02021984(state, (int *)(state + 0x31d8));
    target_02021984(state, (int *)(state + 0x31d4));
    target_02021960(state, (int *)(state + 0x31d0));
    target_020219a8(state, (int *)(state + 0x31cc));
    state[0x0] = '\0';
    state[0x1] = '\0';
    target_02023c3c(state);
  }
  return;
}
