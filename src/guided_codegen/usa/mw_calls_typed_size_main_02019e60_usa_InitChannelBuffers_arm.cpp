/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitChannelBuffers main_02019e60_usa_InitChannelBuffers
#define ResetChannelManagerSlots target_02019f64
#define AllocateAlignedBuffers target_0201a870
#define InitChannelRequests target_0201ac1c
#define ClearChannelRequests target_0201acb0
#define MemCopyWrapper target_0201856c
#define GetSendBufferSize target_0201d454
#define GetReceiveBufferSize target_0201d3ec
#define AllocChannelBufferAligned target_0201e23c
/* NAMES END */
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
void ResetChannelManagerSlots(State *), AllocateAlignedBuffers(State *),
    InitChannelRequests(State *), ClearChannelRequests(State *), MemCopyWrapper(int);
U GetSendBufferSize(State *), GetReceiveBufferSize(State *);
void *AllocChannelBufferAligned(Cfg *, U);
}
template <class T> static inline const T &larger(const T &a, const T &b) {
  return a < b ? b : a;
}

extern "C" void InitChannelBuffers(State *s) {
  U first;
  U second;
  int num;
  ResetChannelManagerSlots(s);
  AllocateAlignedBuffers(s);
  InitChannelRequests(s);
  ClearChannelRequests(s);
  second = GetSendBufferSize(s);
  first = GetReceiveBufferSize(s);
  U size = larger(first, second);
  if (size) {
    if (target_021a2b34->channels > 10)
      MemCopyWrapper(1610);
    s->stride = (size + 31) & ~31;
    num = target_021a2b34->channels;
    const int *count = num < target_020c090c[4] ? &target_020c091c : &num;
    if (target_020c090c[6] >= *count)
      count = &target_020c0924;
    s->size = s->stride * (*count);
    s->buffer = AllocChannelBufferAligned(target_021a2b34, s->size);
  }
}
