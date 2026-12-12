/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatTransferScrollDown ov005_021f7248_usa_RepeatTransferScrollDown
#define IsTransferRecordScrolling target_021f2d08
#define SelectTransferScrollTarget target_021f37a0
#define ClampInt_021f384c target_021f384c
#define UpdateTransferChoiceWidgets target_02201a5c
#define PlaySoundEffect target_02005ba4
#define RefreshTransferRecordList target_021f43c0
/* NAMES END */
typedef unsigned char u8;
struct List {
  u8 pad[4];
  int current, from, to, item, offset, frame, repeat;
  u8 r[0xc34 - 0xc20];
  int count;
};
struct State {
  u8 pad[0xf64];
  List list;
};
extern "C" {
extern State *target_021a2b90;
int IsTransferRecordScrolling(u8 *), SelectTransferScrollTarget(u8 *, void *, int);
void ClampInt_021f384c(int *, int, int), UpdateTransferChoiceWidgets(u8 *, void *, int, int),
    PlaySoundEffect(void *, int), RefreshTransferRecordList(u8 *, int);
}

extern "C" void RepeatTransferScrollDown(u8 *s) {
  List *p = &target_021a2b90->list;
  if (--p->repeat < 0 && !IsTransferRecordScrolling(s)) {
    SelectTransferScrollTarget(s, 0, p->current + 1);
    target_021a2b90->list.repeat = 8;
  }
}
