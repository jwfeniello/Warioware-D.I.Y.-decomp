struct RecordData {
  int words[16];
};
struct Record {
  int value;
  RecordData data;
};
extern "C" Record *main_02034ca8_usa_CopyRecord(Record *dest,
                                                const Record *src) {
  dest->value = src->value;
  dest->data = src->data;
  return dest;
}
