typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2bcc;
extern u8 target_021a0ae4[];
int target_0203135c(u8 *), target_0203127c(u8 *, int);
void target_02008fe0(u8 *, int, int, u8 *),
    target_02037970(u8 *, int, int, int, int, int);
}

extern "C" void ov017_021eda54_usa_DrawObjectSizeChange(u8 *s, int subtract) {
  u8 **const game = &target_021cb850;
  int total = target_0203135c((*game));
  int part = target_0203127c((*game), target_021a2bcc);
  int result = subtract ? total - part : total + part;
  u8 *const layer = target_021a0ae4;
  target_02008fe0(layer, 3, 5, subtract ? s + 0x2b3c : s + 0x2b50);
  target_02037970(layer, 9, 7, total, 3, 15);
  target_02037970(layer, 17, 7, part, 3, 15);
  target_02037970(layer, 25, 7, result, 4, 15);
}
