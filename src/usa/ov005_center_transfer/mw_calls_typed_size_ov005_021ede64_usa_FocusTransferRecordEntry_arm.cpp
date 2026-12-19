/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FocusTransferRecordEntry ov005_021ede64_usa_FocusTransferRecordEntry
#define SetTransferSelectionPreview target_02201e48
#define gTypeInfoCDisplayObject target_020c0544
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define UpdateTransferEntrySprites target_022026c4
#define UpdateTransferSlotActions target_021ed7dc
#define RequestTransferPreviewRefresh target_022022b0
#define OpenTransferRecordEntryPreview target_022021d4
#define SetTransferRecordCount target_02202ec4
#define UpdateTransferNumberWidgets target_02202f1c
#define DynamicCast target_020b6384
#define GetTransferRecordInPair target_021ed528
#define FindTransferRecordSlot target_02202ae0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2bd8, target_021a2b80, target_021a2bd0;
extern u8 *target_021a2bb8, gTypeInfoCDisplayObject[], target_020c0588[];
void ShowButtonStateAndPlaySound(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), UpdateTransferEntrySprites(u8 *, u8 *),
    UpdateTransferSlotActions(u8 *), RequestTransferPreviewRefresh(u8 *),
    SetTransferSelectionPreview(u8 *, int, int, int), OpenTransferRecordEntryPreview(u8 *, int, int, int),
    SetTransferRecordCount(u8 *, int), UpdateTransferNumberWidgets(u8 *, int);
u8 *DynamicCast(u8 *, u8 *, u8 *, int), *GetTransferRecordInPair(u8 *, int, int);
int FindTransferRecordSlot(u8 *, int, u8 *, int *);
}

extern "C" void FocusTransferRecordEntry(u8 *s, u8 *entry) {
  if (*(u8 **)(s + 0x255c) != entry) {
    if (!s[0x254f])
      ShowButtonStateAndPlaySound(s, entry, target_021a2bd8 != 0, 0, 0);
    else {
      u8 *w = entry;
      if (w)
        w = DynamicCast(w, gTypeInfoCDisplayObject, target_020c0588, -1);
      SetEntryAnimation(w, target_021a2bd8 != 0, 0);
    }
    UpdateTransferEntrySprites(s, entry);
    *(u8 **)(s + 0x255c) = entry;
  }
  UpdateTransferSlotActions(s);
  *(int *)(s + 0x25cc) = target_021a2b80;
  s[0x25ab] = 1;
  u8 *record = GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0);
  int group = *(int volatile *)&target_021a2b80;
  int slot = target_021a2bd0;
  u8 *base = target_021a2bb8;
  int index = 0;
  u8 *data = group * 512 + base + slot * 256;
  RequestTransferPreviewRefresh(s);
  if (*(int *)(record + 8) &&
      FindTransferRecordSlot(s, target_021a2b80, data, &index)) {
    SetTransferSelectionPreview(s, 0, 1, 0);
    OpenTransferRecordEntryPreview(s, target_021a2b80, index, 2);
  } else {
    if (*(int *)(record + 8))
      SetTransferSelectionPreview(s, 0, 1, 0);
    SetTransferSelectionPreview(s, *(int *)(record + 8) != 0, 0, 1);
  }
  if (!target_021a2bd8) {
    if (*(int *)(record + 8)) {
      SetTransferRecordCount(s, *(int *)(record + 24));
      return;
    }
    UpdateTransferNumberWidgets(s, 0);
  }
}
