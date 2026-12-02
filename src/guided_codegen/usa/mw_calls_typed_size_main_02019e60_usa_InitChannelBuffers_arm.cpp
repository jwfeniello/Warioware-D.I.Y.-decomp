typedef unsigned U;
typedef unsigned char u8;
struct State {
  u8 pad[0x1620];
  void *buffer;
  U size, stride;
};
struct Cfg {
  u8 pad[0x34], channels;
};
extern "C" {
extern Cfg *target_021a2b34;
extern int target_020c090c[], target_020c091c, target_020c0924;
void target_02019f64(State *), target_0201a870(State *),
    target_0201ac1c(State *), target_0201acb0(State *), target_0201856c(int);
U target_0201d454(State *), target_0201d3ec(State *);
void *target_0201e23c(Cfg *, U);
}
template <class T> static inline const T &larger(const T &a, const T &b) {
  return a < b ? b : a;
}

extern "C" void main_02019e60_usa_InitChannelBuffers(State *s) {
  U first;
  U second;
  int num;
  target_02019f64(s);
  target_0201a870(s);
  target_0201ac1c(s);
  target_0201acb0(s);
  second = target_0201d454(s);
  first = target_0201d3ec(s);
  U size = larger(first, second);
  if (size) {
    if (target_021a2b34->channels > 10)
      target_0201856c(1610);
    s->stride = (size + 31) & ~31;
    num = target_021a2b34->channels;
    const int *count = num < target_020c090c[4] ? &target_020c091c : &num;
    if (target_020c090c[6] >= *count)
      count = &target_020c0924;
    s->size = s->stride * (*count);
    s->buffer = target_0201e23c(target_021a2b34, s->size);
  }
}
