typedef unsigned char u8;
struct Canvas {
  u8 bytes[40];
};
extern "C" {
extern int target_021a2bec, target_021a2c34;
extern u8 target_01ffe200[];
int target_0202da58(u8 *), target_01ff8024(u8 *);
u8 *target_02002840(unsigned), *target_01ff9bc0(u8 *);
void target_01ff9ccc(u8 *, int), target_01ff9e48(u8 *),
    target_01ff82f0(Canvas *, int, int),
    target_0202c934(u8 *, Canvas *, int, int, int), target_01ff9ca0(u8 *),
    target_02002878(u8 *), target_02016854(u8 *, Canvas *, int, int),
    target_020168f8(u8 *);
}

extern "C" void ov008_021e2c6c_usa_RenderRecordSlotPreviews(u8 *s) {
  u8 *work;
  u8 *record;
  int i;
  if (target_021a2c34)
    return;
  for (i = 0; i < 2; i++) {
    record = s + 0x24c8 + i * 65536;
    if (target_0202da58(record)) {
      work = target_02002840(0x321e4);
      if (work)
        work = target_01ff9bc0(work);
      target_01ff9ccc(work, target_01ff8024(target_01ffe200));
      *(u8 **)work = record;
      target_01ff9e48(work);
      Canvas *c = &((Canvas *)(s + 0x224d8))[i];
      target_01ff82f0(c, 24, 16);
      target_0202c934(work, c, 1, 0, 1);
      if (work) {
        target_01ff9ca0(work);
        target_02002878(work);
      }
    }
  }
  target_02016854(s + 0x2fb44, &((Canvas *)(s + 0x224d8))[target_021a2bec], 39,
                  1);
  target_020168f8(s + 0x2fb44);
}
