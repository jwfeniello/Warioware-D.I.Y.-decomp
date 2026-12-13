/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyResultValues main_02025fe8_usa_CopyResultValues
#define TransferAssertFailed target_02020b8c
/* NAMES END */
/* One result row of an operation C call: `value` is read only from rows
 * of type 2. */
struct ResultRow {
  int pad, type, value;
};
/* Where the caller wants the results; `out` sits 0xFFC bytes into this
 * record (what the record is has not been identified). */
struct ResultSink {
  char gap[4092];
  int *out;              /* +0xFFC */
  int capacity;          /* +0x1000 */
  int *count;            /* +0x1004 */
};
extern "C" void TransferAssertFailed(int);
static inline const int &minimum(const int &a, const int &b) {
  return a < b ? a : b;
}

/* Probably an operation C result callback (count, rows, param): stores the
 * row count and copies the values of up to `capacity` rows (each must be
 * of type 2) to the caller's array. */
extern "C" void CopyResultValues(int count, ResultRow **rows, ResultSink *sink) {
  if (!sink)
    TransferAssertFailed(7732);
  if (sink->count)
    *sink->count = count;
  if (sink->out) {
    int n = minimum(sink->capacity, count);
    for (int i = 0; i < n; ++i) {
      if (rows[i]->type != 2)
        TransferAssertFailed(7747);
      sink->out[i] = rows[i]->value;
    }
  }
}
