typedef unsigned char u8;
extern "C" {
extern u8 target_020ca010[];
void target_02011960(u8 *, int, int), target_020061c8(u8 *),
    target_020060e8(u8 *, int);
}

extern "C" void ov027_021e0140_usa_SelectAudioPlaybackMode(u8 *s, u8 *button) {
  int selected = button[188] - 1;
  for (int i = 0; i <= 3; i++) {
    if (i == selected)
      target_02011960(s + 0x8510 + (i + 1) * 0x170, 0, 1);
    else if (i == *(int *)(s + 0xd1d8) && selected != *(int *)(s + 0xd1d8))
      target_02011960(s + 0x8510 + (i + 1) * 0x170, 0, 0);
  }
  *(int *)(s + 0xd1d8) = selected;
  switch (selected) {
  case 0:
    target_020061c8(target_020ca010);
    break;
  case 1:
    target_020060e8(target_020ca010, 0);
    break;
  case 2:
    target_020060e8(target_020ca010, 5);
    break;
  case 3:
  default:
    target_020060e8(target_020ca010, 4);
    break;
  }
}
