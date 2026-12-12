/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAudioPlaybackMode ov027_021e0140_usa_SelectAudioPlaybackMode
#define LoadSoundBuffer target_020060e8
#define SetEntryAnimation target_02011960
#define StopSoundAndFreeBuffer target_020061c8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020ca010[];
void SetEntryAnimation(u8 *, int, int), StopSoundAndFreeBuffer(u8 *),
    LoadSoundBuffer(u8 *, int);
}

extern "C" void SelectAudioPlaybackMode(u8 *s, u8 *button) {
  int selected = button[188] - 1;
  for (int i = 0; i <= 3; i++) {
    if (i == selected)
      SetEntryAnimation(s + 0x8510 + (i + 1) * 0x170, 0, 1);
    else if (i == *(int *)(s + 0xd1d8) && selected != *(int *)(s + 0xd1d8))
      SetEntryAnimation(s + 0x8510 + (i + 1) * 0x170, 0, 0);
  }
  *(int *)(s + 0xd1d8) = selected;
  switch (selected) {
  case 0:
    StopSoundAndFreeBuffer(target_020ca010);
    break;
  case 1:
    LoadSoundBuffer(target_020ca010, 0);
    break;
  case 2:
    LoadSoundBuffer(target_020ca010, 5);
    break;
  case 3:
  default:
    LoadSoundBuffer(target_020ca010, 4);
    break;
  }
}
