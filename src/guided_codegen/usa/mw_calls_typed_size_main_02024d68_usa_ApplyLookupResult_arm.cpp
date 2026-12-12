/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyLookupResult main_02024d68_usa_ApplyLookupResult
#define SendPacketAndRecordResult target_02024a88
#define SetUniqueEntry target_02024db4
/* NAMES END */
struct Key {
  int a, b;
};
struct Result {
  int a, b, c;
};
extern "C" {
int SendPacketAndRecordResult(void *, Result *, Key *);
int SetUniqueEntry(void *, Result *, int);
}

extern "C" int ApplyLookupResult(void *s, Key key, int mode) {
  Result result;
  if (!SendPacketAndRecordResult(s, &result, &key))
    return 2;
  return SetUniqueEntry(s, &result, mode);
}
