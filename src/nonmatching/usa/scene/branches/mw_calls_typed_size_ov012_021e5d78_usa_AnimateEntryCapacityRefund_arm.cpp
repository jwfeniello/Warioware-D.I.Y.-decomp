typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021b5d24[], target_021cad24[], target_021a0ae4[],
    target_021a0ad0[];
extern int target_021a2c98, target_021a2ca8;
u16 target_0203135c(u8 *), target_02031188(u8 *, int);
int target_02031200(u8 *, int, int);
void target_02005ba4(u8 *, int), target_02008fe0(u8 *, int, int, u8 *),
    target_02037ad4(u8 *, int, int, int, int, int),
    target_02037970(u8 *, int, int, int, int, int), target_021e87d4(u8 *, int),
    target_02030328(u8 *, int), target_021e7318(u8 *), target_021e8460(u8 *),
    target_021e896c(u8 *, int, int), target_0200ee2c(u8 *, int);
}

extern "C" int ov012_021e5d78_usa_AnimateEntryCapacityRefund(u8 *scene,
                                                             u8 *animation) {
  int amount;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  amount = *(int *)(animation + 12) >> 12;
  u16 available = target_0203135c((*owner));
  u16 needed = target_02031188((*owner), target_021a2ca8 - 1);
  if (needed >= amount && (amount & 1))
    target_02005ba4(scene + 0x285c, 39);
  if (amount > needed)
    amount = needed;
  u8 *layer = (target_021a0ad0 + 20);
  target_02008fe0(layer, 3, 5, scene + 0x2820);
  target_02037ad4(layer, 9, 7, available + amount, 3, 15);
  target_02037970(layer, 17, 7, needed - amount, 3, 15);
  target_02037970(layer, 25, 7, available + needed, 3, 15);
  target_021e87d4(scene, available + amount);
  if (*(int *)(animation + 12) < (needed + 30) * 4096)
    return 0;
  target_02030328((*owner), target_021a2ca8 - 1);
  target_021e7318(scene);
  target_021e8460(scene);
  target_021e896c(scene, target_021a2ca8 - 1, 0);
  target_0200ee2c(scene + 0xcca4, 0);
  target_0200ee2c(scene + 0xd05c, 0);
  return 1;
}