/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsLeapYear ov005_021de4e0_usa_IsLeapYear
#define IsTransferRecordScrolling target_021f2d08
#define SelectTransferScrollTarget target_021f37a0
#define RefreshTransferRecordList target_021f43c0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int IsTransferRecordScrolling(u8 *);
void SelectTransferScrollTarget(u8 *, int, int), RefreshTransferRecordList(u8 *, int);
}

extern "C" int IsLeapYear(int year) {
  if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
    return 1;
  return 0;
}
