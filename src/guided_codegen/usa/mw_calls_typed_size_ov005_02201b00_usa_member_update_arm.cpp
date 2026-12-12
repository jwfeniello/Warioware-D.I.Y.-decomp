/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferPanelEntrySprites ov005_02201b00_usa_member_update
#define UpdateTransferChoiceWidgets target_02201a5c
#define UpdateTransferEntrySprites target_022026c4
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void UpdateTransferChoiceWidgets(void *, int, int, int),
    UpdateTransferEntrySprites(void *, int);
typedef void (Receiver::*Callback)();
extern "C" void RefreshTransferPanelEntrySprites(u8 *self, int value,
                                                 Callback handler) {
  if (*(int *)(self + 0x255c) == value)
    return;
  Receiver *obj = (Receiver *)self;
  if (handler)
    (obj->*handler)();
  UpdateTransferChoiceWidgets(self, value, 1, 1);
  UpdateTransferEntrySprites(self, value);
  *(int *)(self + 0x255c) = value;
}
