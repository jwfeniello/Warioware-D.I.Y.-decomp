/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupChannelCallback main_0201d52c_usa_LookupChannelCallback
#define gNoCallback target_020bfc00
/* NAMES END */
class Receiver;
typedef void (Receiver::*Callback)();
struct Entry {
  int first, second;
  Callback callback;
};
struct HandlerEntry {
  Callback callback;
  int first, second;
};
extern "C" {
extern Entry target_020b76cc[];
extern HandlerEntry target_020b76d4[];
extern Callback gNoCallback;
}

extern "C" Callback LookupChannelCallback(int a, int b) {
  for (unsigned i = 0; i < 21; ++i) {
    if (a == target_020b76cc[i].first && b == target_020b76cc[i].second) {
      return target_020b76d4[i].callback;
    }
  }
  return gNoCallback;
}
