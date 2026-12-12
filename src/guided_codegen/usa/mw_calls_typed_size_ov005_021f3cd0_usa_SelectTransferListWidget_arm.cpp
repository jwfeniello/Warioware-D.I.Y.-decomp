/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferListWidget_021f3cd0 ov005_021f3cd0_usa_SelectTransferListWidget
#define RefreshTransferRecordList target_021f43c0
#define IsTransferRecordScrolling target_021f2d08
#define SelectTransferScrollTarget target_021f37a0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int IsTransferRecordScrolling(u8 *);
void SelectTransferScrollTarget(u8 *, int, int), RefreshTransferRecordList(u8 *, int);
}

extern "C" void SelectTransferListWidget_021f3cd0(u8 *s, u8 *widget) {
  int index = -1;
  for (int i = 0; i < 8; i++) {
    if (s + 0x14694 + i * 368 == widget) {
      index = i;
      break;
    }
  }
  if (index < 0)
    return;
  RefreshTransferRecordList(s, index);
}
