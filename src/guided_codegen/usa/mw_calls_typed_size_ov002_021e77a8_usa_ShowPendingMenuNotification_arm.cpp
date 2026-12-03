typedef unsigned char u8;
struct Flags {
  unsigned char refresh : 1, ready : 1, pad : 6;
};
extern "C" {
extern u8 target_021cc990[], target_021a2760[], target_021a4d24[],
    target_021a2d24[], target_021a57a6[];
void target_021e78b4(u8 *), target_02043ae4(u8 *, u8 *),
    target_021dfe10(u8 *, int, int);
int target_02034e88(u8 *);
u8 *target_0200c3cc(u8 *, int);
}
struct Menu {
  u8 prefix[0x2dc52];
  Flags flags;
};

extern "C" void ov002_021e77a8_usa_ShowPendingMenuNotification(u8 *scene) {
  if (((Flags *)(scene + 0x2dc52))->refresh &&
      ((Flags *)(scene + 0x2dc52))->ready) {
    ((Flags *)(scene + 0x2dc52))->refresh = 0;
    target_021e78b4(scene);
    if (target_02034e88(target_021cc990))
      target_02043ae4(scene + 0x23e8,
                      target_0200c3cc(target_021a2760, 0x5003d));
    return;
  }
  {
    int i = 2;
    int bits = *(int *)(target_021a4d24 + 0xb2c);
    int one = 1;
    for (; i <= 8; i++) {
      if (bits & (one << i)) {
        int idx = i - 2;
        target_021dfe10(target_021a2d24, i, 0);
        if (i <= 6 && !target_021a57a6[idx])
          target_021a57a6[idx] = 1;
        if (target_02034e88(target_021cc990))
          target_02043ae4(scene + 0x23e8,
                          target_0200c3cc(target_021a2760, idx + 0x5003e));
        return;
      }
    }
  }
}
