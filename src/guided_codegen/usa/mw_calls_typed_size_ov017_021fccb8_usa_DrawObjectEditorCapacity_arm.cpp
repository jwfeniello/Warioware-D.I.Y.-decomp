typedef unsigned char u8;
extern "C" {
extern int target_021a2c64, target_021a2ba0, target_021a2ba4;
extern u8 *target_021cb850;
extern u8 target_021a0ae4[];
int target_0203127c(u8 *, int), target_0203135c(u8 *),
    target_02031408(u8 *, int), target_02031200(u8 *, int, int),
    target_02031458(u8 *, int, int);
void target_02008fe0(u8 *, int, int, u8 *),
    target_02037970(u8 *, int, int, int, int, int),
    target_02037ad4(u8 *, int, int, int, int, int), target_02005ba4(u8 *, int);
}

extern "C" void ov017_021fccb8_usa_DrawObjectEditorCapacity(u8 *s) {
  int available;
  u8 **const game = &target_021cb850;
  int cost;
  *(int *)(s + 0xfbcc) = target_0203127c(*game, target_021a2c64);
  available = target_0203135c(*game);
  if (target_02031408(*game, target_021a2c64) == 1)
    available += target_02031200(*game, target_021a2c64, target_021a2ba0);
  cost = target_02031458(*game, target_021a2ba4, *(int *)(s + 0xfbd0)) *
         (*(int *)(s + 0xfbcc));
  u8 *const layer = target_021a0ae4;
  target_02008fe0(layer, 3, 5, s + 0x262c);
  target_02037970(layer, 9, 7, available, 3, 15);
  target_02037970(layer, 17, 7, cost, 3, 15);
  target_02037970(layer, 25, 7, available - cost, 3, 15);
}
