typedef unsigned char u8;
extern "C" {
extern u8 target_021a0b20[], target_021a0b5c[], *target_021cb850;
void target_02008e20(u8 *, int), target_01ff8398(u8 *, int),
    target_01ff8f88(u8 *, u8 *, int, int, int),
    target_02016854(u8 *, u8 *, int, int), target_020168f8(u8 *),
    target_020169b0(u8 *, int, int, int, int, int, int),
    target_0200910c(u8 *, int, int, int, int, u8 *);
u8 *target_02032274(u8 *, int);
int target_021e2330(u8 *, u8 *, int);
}

extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_021a0b48[];

extern "C" void ov014_021e1e3c_usa_DrawSelectedRecordPreview(u8 *s) {
  u8 *other = target_021a0b5c;
  u8 *layer = target_021a0ad0 + (80);
  target_02008e20(other, 0);
  target_02008e20(layer, 0);
  u8 **record = &target_021cb850;
  u8 *data = *(u8 *volatile *)record;
  int index = *(volatile int *)(s + 0x12968);
  if (target_021e2330(s, data, index)) {
    target_01ff8398(s + 0x2500, 0);
    target_01ff8f88(s + 0x2500, target_02032274(*record, *(int *)(s + 0x12968)),
                    14, 1, 1);
    target_02016854(s + 0x730c, s + 0x2500, 39, 2);
    *(u8 **)(s + 0x730c) = s + 0x2500;
    target_020168f8(s + 0x730c);
    target_020169b0(s + 0x730c, 4, 4, 0, 1, 0, 0);
    target_0200910c(layer, 3, 3, 26, 18, s + 0x25c8);
  }
}
