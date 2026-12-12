/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferWidgetsWrapper ov005_02201898_usa_callback_state
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" void UpdateTransferChoiceWidgets(void *, void *, int, int);
extern "C" void RefreshTransferWidgetsWrapper(u8 *self, u8 *item) {
  for (int i = 0; i < 23; i++) {
    if (self + 0x4adc + i * 0x170 == item) {
      if (*(int *)(item + 0x24) <= 0) {
        UpdateTransferChoiceWidgets(self, item, 1, 1);
        if (((Callback *)(self + 0x28d54))[i])
          (((Receiver *)self)->*(((Callback *)(self + 0x28d54))[i]))(item);
      }
      return;
    }
  }
}
