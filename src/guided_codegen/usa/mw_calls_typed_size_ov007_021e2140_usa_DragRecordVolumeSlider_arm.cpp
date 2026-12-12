/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordVolumeSlider ov007_021e2140_usa_DragRecordVolumeSlider
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}

extern "C" void DragRecordVolumeSlider(u8 *s, u8 *widget) {
  int x = *(int *)(s + 0x11f5c) +
          (*GetTouchPosition(gTouchInput) - *(int *)(s + 0x11f54));
  if (x > 243)
    x = 243;
  if (x < 197)
    x = 197;
  *(short *)(widget + 20) = x;
  int prev = (*(int *)(s + 0x11f34));
  (*(int *)(s + 0x11f34)) = ((x - 197) << 12) / 46;
  if (x >= 243)
    (*(int *)(s + 0x11f34)) = 4096;
  if (x <= 197)
    (*(int *)(s + 0x11f34)) = 0;
  for (int i = 0; i < 16; i++) {
    int threshold = (i << 12) / 16;
    if ((prev < threshold && (*(int *)(s + 0x11f34)) >= threshold) ||
        (prev >= threshold && (*(int *)(s + 0x11f34)) < threshold)) {
      PlaySoundEffect(s + 0xf350, 58);
      return;
    }
  }
}
