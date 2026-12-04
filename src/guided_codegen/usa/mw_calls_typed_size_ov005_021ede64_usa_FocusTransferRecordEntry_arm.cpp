typedef unsigned char u8;
extern "C" {
extern int target_021a2bd8, target_021a2b80, target_021a2bd0;
extern u8 *target_021a2bb8, target_020c0544[], target_020c0588[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02011960(u8 *, int, int), target_022026c4(u8 *, u8 *),
    target_021ed7dc(u8 *), target_022022b0(u8 *),
    target_02201e48(u8 *, int, int, int), target_022021d4(u8 *, int, int, int),
    target_02202ec4(u8 *, int), target_02202f1c(u8 *, int);
u8 *target_020b6384(u8 *, u8 *, u8 *, int), *target_021ed528(u8 *, int, int);
int target_02202ae0(u8 *, int, u8 *, int *);
}

extern "C" void ov005_021ede64_usa_FocusTransferRecordEntry(u8 *s, u8 *entry) {
  if (*(u8 **)(s + 0x255c) != entry) {
    if (!s[0x254f])
      target_02037bd4(s, entry, target_021a2bd8 != 0, 0, 0);
    else {
      u8 *w = entry;
      if (w)
        w = target_020b6384(w, target_020c0544, target_020c0588, -1);
      target_02011960(w, target_021a2bd8 != 0, 0);
    }
    target_022026c4(s, entry);
    *(u8 **)(s + 0x255c) = entry;
  }
  target_021ed7dc(s);
  *(int *)(s + 0x25cc) = target_021a2b80;
  s[0x25ab] = 1;
  u8 *record = target_021ed528(s, target_021a2b80, target_021a2bd0);
  int group = *(int volatile *)&target_021a2b80;
  int slot = target_021a2bd0;
  u8 *base = target_021a2bb8;
  int index = 0;
  u8 *data = group * 512 + base + slot * 256;
  target_022022b0(s);
  if (*(int *)(record + 8) &&
      target_02202ae0(s, target_021a2b80, data, &index)) {
    target_02201e48(s, 0, 1, 0);
    target_022021d4(s, target_021a2b80, index, 2);
  } else {
    if (*(int *)(record + 8))
      target_02201e48(s, 0, 1, 0);
    target_02201e48(s, *(int *)(record + 8) != 0, 0, 1);
  }
  if (!target_021a2bd8) {
    if (*(int *)(record + 8)) {
      target_02202ec4(s, *(int *)(record + 24));
      return;
    }
    target_02202f1c(s, 0);
  }
}
