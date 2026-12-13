/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTransferResultFields ov005_021eab08_usa_ReadTransferResultFields
#define strcmp target_020ab570
/* NAMES END */
typedef unsigned char u8;
struct Field {
  const char *key;
  int kind, value, extra;
};
struct Result {
  u8 present, pad[3];
  int recordId, number, unused, fileId;
};
extern "C" {
extern u8 *target_021a2b90;
extern const char target_02203b08[], target_02203b38[], target_02203b68[];
int strcmp(const char *, const char *);
}

extern "C" void ReadTransferResultFields(int count,
                                                            Field **records) {
  if (count < 0 || count > 2)
    return;
  if (!count)
    return;
  for (int i = 0; i < count; i++) {
    Field *fields = records[i];
    int number = -1;
    for (int j = 0; j < 3; j++) {
      if (strcmp(fields[j].key, target_02203b08) == 0)
        number = fields[j].value;
    }
    if (number < 0)
      continue;
    Result *dst = number >= 100 ? (Result *)(target_021a2b90 + 0x1d58)
                                : (Result *)(target_021a2b90 + 0x1d74);
    dst->present = 1;
    dst->number = number;
    for (int j = 0; j < 3; j++) {
      const char *key = fields[j].key;
      if (!strcmp(key, target_02203b38))
        dst->recordId = fields[j].value;
      else if (!strcmp(key, target_02203b68))
        dst->fileId = fields[j].value;
    }
  }
}
