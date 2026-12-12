/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRecord main_02034ca8_usa_CopyRecord
/* NAMES END */
struct RecordData {
  int words[16];
};
struct Record {
  int value;
  RecordData data;
};
extern "C" Record *CopyRecord(Record *dest,
                                                const Record *src) {
  dest->value = src->value;
  dest->data = src->data;
  return dest;
}
