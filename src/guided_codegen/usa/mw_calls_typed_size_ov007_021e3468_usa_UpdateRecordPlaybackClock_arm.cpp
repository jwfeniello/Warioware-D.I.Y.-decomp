/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordPlaybackClock ov007_021e3468_usa_UpdateRecordPlaybackClock
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ComputeRecordTempoValue target_02031e90
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short);
int ComputeRecordTempoValue(u8 *);
}

extern "C" void UpdateRecordPlaybackClock(u8 *s) {
  u8 *record = (*(u8 **)(s + 0x11fb0));
  if (!record) {
    SetControlVisibility(s + 0x3d9c, 0);
    SetSpriteAnimationIndex(s + 13028, 80);
    SetSpriteAnimationIndex(s + 13396, 80);
    SetSpriteAnimationIndex(s + 13764, 80);
    return;
  }
  int seconds = (*(int *)(s + 0x11f28) / ((record[257] + 6) * 341)) / 60;
  if (seconds > ComputeRecordTempoValue(record + 256))
    seconds = ComputeRecordTempoValue((*(u8 **)(s + 0x11fb0)) + 256);
  int overrideTime = *(int *)(s + 0x11f30);
  if (overrideTime) {
    seconds = (overrideTime / 4096) / 60 + 1;
    SetControlVisibility(s + 0x3d9c, 1);
  } else
    SetControlVisibility(s + 0x3d9c, 0);
  SetSpriteAnimationIndex(s + 0x32e4, (short)(seconds / 60) + 80);
  short sec = seconds % 60;
  SetSpriteAnimationIndex(s + 0x3454, sec / 10 + 80);
  SetSpriteAnimationIndex(s + 0x35c4, sec % 10 + 80);
  int t = *(int *)(s + 0x11f28);
  int length = (*(u8 **)(s + 0x11fb0))[258] * 0xf0000;
  *(short *)(s + 0x3c40) =
      (((t / 256) * 256 / (length / 256)) * 104) / 256 + 15;
}
