/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordPlaybackPosition ov007_021e2554_usa_SetRecordPlaybackPosition
#define SeekTempoTiming target_02034728
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define InitTempoTiming target_020346e8
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}
extern "C" {
void InitTempoTiming(void *, int), SeekTempoTiming(void *, int);
}

extern "C" void SetRecordPlaybackPosition(u8 *s) {
  int x = *GetTouchPosition(gTouchInput);
  if (x > 119)
    x = 119;
  if (x < 15)
    x = 15;
  u8 *record = *(u8 **)(s + 0x11fb0);
  int duration = (record[258] * 0xf0000) / 512;
  int fraction = ((x - 15) << 12) / 104;
  int frames = duration * fraction;
  int step = ((frames / 8) / (record[257] * 10 + 60)) * 120;
  InitTempoTiming(s + 0x11f14, 0);
  for (int i = 0; i < 4; i++)
    SeekTempoTiming(s + 0x11f14, step / 4);
  int previous;
  do {
    previous = *(int *)(s + 0x11f20);
    SeekTempoTiming(s + 0x11f14, 0);
  } while (previous != *(int *)(s + 0x11f20));
  *(int *)(s + 0x11f30) = 0;
}
