typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
void target_020076b4(u8 *), target_02007780(u8 *), target_02092b9c(u16),
    target_020038a0();
int target_02003928(unsigned, void *, unsigned, int), target_02003ab4();
}

extern "C" int main_02007600_usa_RetryDeviceTransfer(u8 *state,
                                                     unsigned address,
                                                     void *data,
                                                     unsigned size) {
  int ok = 1;
  target_020076b4(state);
  for (int i = 0; i < 16; i++) {
    target_02007780(state);
    ok = target_02003928(address, data, size, -1);
    target_02092b9c((u16) * (int *)(state + 0x10cc));
    if (ok)
      break;
    if (target_02003ab4() == 3) {
      target_02007780(state);
      target_020038a0();
      target_02092b9c((u16) * (int *)(state + 0x10cc));
    } else
      return 0;
  }
  if (!ok)
    return 0;
  return 1;
}
