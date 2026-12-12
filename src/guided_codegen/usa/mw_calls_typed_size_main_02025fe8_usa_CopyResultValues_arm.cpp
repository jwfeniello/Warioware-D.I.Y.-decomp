/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyResultValues main_02025fe8_usa_CopyResultValues
#define MemClearWrapper target_02020b8c
/* NAMES END */
struct Result {
  int pad, type, value;
};
struct Sink {
  char gap[4092];
  int *out;
  int capacity;
  int *count;
};
extern "C" void MemClearWrapper(int);
static inline const int &minimum(const int &a, const int &b) {
  return a < b ? a : b;
}

extern "C" void CopyResultValues(int count, Result **results,
                                                   Sink *sink) {
  if (!sink)
    MemClearWrapper(7732);
  if (sink->count)
    *sink->count = count;
  if (sink->out) {
    int n = minimum(sink->capacity, count);
    for (int i = 0; i < n; ++i) {
      if (results[i]->type != 2)
        MemClearWrapper(7747);
      sink->out[i] = results[i]->value;
    }
  }
}
