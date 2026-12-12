/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryDeviceTransfer main_02007600_usa_RetryDeviceTransfer
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define RetryCardOperation target_020076b4
#define RetryCardCommandB5 target_020038a0
#define ReadCardWithRetry target_02003928
#define GetCardStatus target_02003ab4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
void RetryCardOperation(u8 *), AcquireDeviceLock(u8 *), UnlockCartridge(u16),
    RetryCardCommandB5();
int ReadCardWithRetry(unsigned, void *, unsigned, int), GetCardStatus();
}

extern "C" int RetryDeviceTransfer(u8 *state,
                                                     unsigned address,
                                                     void *data,
                                                     unsigned size) {
  int ok = 1;
  RetryCardOperation(state);
  for (int i = 0; i < 16; i++) {
    AcquireDeviceLock(state);
    ok = ReadCardWithRetry(address, data, size, -1);
    UnlockCartridge((u16) * (int *)(state + 0x10cc));
    if (ok)
      break;
    if (GetCardStatus() == 3) {
      AcquireDeviceLock(state);
      RetryCardCommandB5();
      UnlockCartridge((u16) * (int *)(state + 0x10cc));
    } else
      return 0;
  }
  if (!ok)
    return 0;
  return 1;
}
