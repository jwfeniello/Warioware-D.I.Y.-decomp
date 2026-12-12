/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeRecordListScrollThumb ov007_021e3b00_usa_SizeRecordListScrollThumb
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

extern "C" void SizeRecordListScrollThumb(u8 *s) {
  int count = *(int *)(s + 0x11384);
  int ratio = (count <= 5 ? 4096 : 20480 / count);
  int height = (ratio * 64) / 4096 + 8;
  (*(int *)(s + 0x11f80)) = height;
  (*(int *)(s + 0x11f84)) = height / 8;
  int left = (*(int *)(s + 0x11f80));
  for (int i = 0; i < (*(int *)(s + 0x11f84)) + 1; i++) {
    if (left >= 8)
      ((int *)(s + 0x11f88))[i] = i * 8 + 85;
    else
      ((int *)(s + 0x11f88))[i] = left + 85 + (i - 1) * 8;
    left -= 8;
  }
  for (int i = (*(int *)(s + 0x11f84)) + 1; i < 9; i++)
    ((int *)(s + 0x11f88))[i] = ((int *)(s + 0x11f88))[(*(int *)(s + 0x11f84))];
  *(int *)(s + 0x11fac) = 151 - (*(int *)(s + 0x11fa8) + 2);
}
