typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
u8 *target_02202904(u8 *, int, int);
int target_0202d3c4();
void target_0202d8dc(u8 *), target_0202d914(u8 *);
}

extern "C" void ov005_02202a14_usa_ResetTransferRecordStatistics(u8 *s,
                                                                 int index) {
  u8 *r = target_02202904(s, index, 0);
  if (*(u16 *)(r + 0xd8) < 999)
    ++*(u16 *)(r + 0xd8);
  for (int i = 0; i < 3; i++)
    ((u16 *)(r + 0xc8))[i] = 0;
  *(u16 *)(r + 0xac) = target_0202d3c4();
  for (int i = 0; i < 12; i++)
    ((u16 *)(r + 0xb0))[i] = 0;
  target_0202d8dc(r);
  target_0202d914(r);
}
