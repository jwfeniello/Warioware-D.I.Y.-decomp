typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
u8 *target_0201d91c(u8 *);
void target_020186dc(u8 *), target_02018744(u8 *, int),
    target_02018c48(u8 *, u8 *, int), target_02019c64(u8 *, u8 *);
}

extern "C" int ov005_021e5a34_usa_ReadTransferSelectionAndReply(u8 *s,
                                                                int reply) {
  u8 *manager = target_021a2b34;
  u8 *connection = target_0201d91c(manager);
  u8 choice = 0;
  int ready = 0;
  switch (*(unsigned *)(s + 232)) {
  case 0:
    ready = 1;
    break;
  case 1:
  case 2:
    break;
  case 3:
    if (s[293] < 10)
      choice = s[293];
    else
      s[1] = 1;
    ready = 1;
    break;
  case 4:
    ready = 1;
    s[1] = 1;
    break;
  }
  if (ready && reply) {
    target_020186dc(s + 228);
    target_02018744(s + 228, 0);
    *(int *)(s + 268) = 12;
    int id = manager[0x23c3];
    target_02018744(s + 228, 0);
    *(int *)(s + 272) = id;
    target_02018c48(s + 228, s + 293, 1);
    target_02019c64(connection, s + 228);
  }
  return choice;
}
