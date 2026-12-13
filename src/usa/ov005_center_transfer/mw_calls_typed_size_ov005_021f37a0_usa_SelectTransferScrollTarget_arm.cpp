/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferScrollTarget ov005_021f37a0_usa_SelectTransferScrollTarget
#define ClampInt_021f384c target_021f384c
#define UpdateTransferChoiceWidgets target_02201a5c
#define PlaySoundEffect target_02005ba4
#define RefreshTransferRecordList target_021f43c0
#define IsTransferRecordScrolling target_021f2d08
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
int IsTransferRecordScrolling(u8 *), target_021f37a0(u8 *, void *, int);
void ClampInt_021f384c(int *, int, int), UpdateTransferChoiceWidgets(u8 *, void *, int, int),
    PlaySoundEffect(void *, int), RefreshTransferRecordList(u8 *, int);
}

extern "C" int SelectTransferScrollTarget(u8 *s, void *w,
                                                             int row) {
  List *p = &target_021a2b90->list;
  ClampInt_021f384c(&row, 0, p->count - 1);
  if (w)
    UpdateTransferChoiceWidgets(s, w, 1, 1);
  if (p->to == row)
    return 0;
  if (!w)
    PlaySoundEffect(s + 0x4bb88, 5);
  p->to = row;
  p->frame = 0;
  RefreshTransferRecordList(s, -1);
  return 1;
}
