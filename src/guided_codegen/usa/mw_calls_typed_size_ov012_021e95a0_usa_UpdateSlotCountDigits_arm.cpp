typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
int target_02031200(u8 *, int, int);
long long target_020b3f68(int, int);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200e560(u8 *, short, short);
}

extern "C" void ov012_021e95a0_usa_UpdateSlotCountDigits(u8 *scene, int slot) {
  u8 active = (scene + slot)[0x1e828];
  short shift = active == 0 ? 0 : 4;
  target_0200e560(scene + 0x64a4 + (slot + 4) * 368, shift, shift);
  target_0200e560(scene + 0x64a4 + (slot + 8) * 368, shift, shift);
  target_0200e560(scene + 0x64a4 + (slot + 16) * 368, shift, shift);
  target_0200e560(scene + 0x64a4 + (slot + 20) * 368, shift, shift);
  target_0200e560(scene + 0x64a4 + (slot + 24) * 368, shift, shift);
  target_02011960(scene + 0x64a4 + (slot + 0) * 368, 0, active);
  target_02011960(scene + 0x64a4 + (slot + 12) * 368, 0, active);
  target_02011960(scene + 0x64a4 + (slot + 12) * 368, 0, active);
  int count =
      target_02031200(*(u8 **)(target_021cad24 + 0xb2c), scene[0x5ec8], slot);
  if (count >= 10) {
    int offset = active ? 0 : 10;
    int digit = (int)target_020b3f68(count, 10);
    target_02011960(scene + 0x64a4 + (slot + 20) * 368, 0, digit + offset);
    target_0200ea20(scene + 0x64a4 + (slot + 20) * 368, 1);
  } else
    target_0200ea20(scene + 0x64a4 + (slot + 20) * 368, 0);
  int offset = active ? 0 : 10;
  int digit = (int)(target_020b3f68(count, 10) >> 32);
  target_02011960(scene + 0x64a4 + (slot + 24) * 368, 0, digit + offset);
}
