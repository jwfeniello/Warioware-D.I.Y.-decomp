/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadContestEntries ov005_021eab08_usa_ReadTransferResultFields
#define strcmp target_020ab570
#define gCenterFieldTheme target_02203b08
#define gCenterFieldRecordId target_02203b38
#define gCenterFieldFileId target_02203b68
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern unsigned char *gCenterWork;
/* The field names "m_no", "recordid" and "m_file_id". */
extern const char gCenterFieldTheme[], gCenterFieldRecordId[], gCenterFieldFileId[];
int strcmp(const char *, const char *);
}
#define FIELDS 3
#define RECORDS 2
/* A theme's number in "contest_us"; from 100 on it is a real entry, below
 * that the record that marks the last theme entered. */
#define FIRST_ENTRY_NUMBER 100
/* CenterStore.contestEntry, or the record from markExists on. */
struct ContestRecord {
  unsigned char exists, pad[3];
  int recordId, number, unused, fileId;
};

/* The storage service's answer to RequestContestEntries: the player's
 * records in the table "contest_us", at most an entry and the mark. */
extern "C" void ReadContestEntries(int count, CenterField **records) {
  if (count < 0 || count > RECORDS)
    return;
  if (!count)
    return;
  for (int i = 0; i < count; i++) {
    CenterField *fields = records[i];
    int number = -1;
    for (int j = 0; j < FIELDS; j++) {
      if (strcmp(fields[j].name, gCenterFieldTheme) == 0)
        number = fields[j].number;
    }
    if (number < 0)
      continue;
    ContestRecord *record = number >= FIRST_ENTRY_NUMBER ? (ContestRecord *)(gCenterWork + 0x1d58)
                                                         : (ContestRecord *)(gCenterWork + 0x1d74);
    record->exists = 1;
    record->number = number;
    for (int j = 0; j < FIELDS; j++) {
      const char *name = fields[j].name;
      if (!strcmp(name, gCenterFieldRecordId))
        record->recordId = fields[j].number;
      else if (!strcmp(name, gCenterFieldFileId))
        record->fileId = fields[j].number;
    }
  }
}
