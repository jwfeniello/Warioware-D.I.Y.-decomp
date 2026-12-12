/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundPattern ov018_021f6550_usa_SelectSoundPattern
#define GetArrangementBarX target_021f44b0
#define InitTempoTiming target_020346e8
#define UpdatePlaybackTimeDigits target_021f374c
#define SetControlVisibility target_0200ea20
#define DoNothing_021f5ba0 target_021f5ba0
#define UpdateSoundPatternMarker target_021f39e0
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern short target_0220b5de[];
extern int target_020c94f4[], target_021a2c0c;
extern u8 target_021a2b75;
short GetArrangementBarX(u8 *, int);
void InitTempoTiming(u8 *, int), UpdatePlaybackTimeDigits(u8 *),
    SetControlVisibility(u8 *, int), DoNothing_021f5ba0(u8 *, int),
    UpdateSoundPatternMarker(u8 *);
}
extern "C" void SelectSoundPattern(u8 *editor, int index) {
  InitTempoTiming(editor + 0x1c5e4, index * 32);
  UpdatePlaybackTimeDigits(editor);
  short x = target_0220b5de[(index + 25) * 32];
  target_020c94f4[125] = -32;
  *(short *)(editor + 0x12e60) = x - 8;
  *(short *)(editor + 0x12e62) = GetArrangementBarX(editor, index);
  *(short *)(editor + 0xda28) = 32;
  *(short *)(editor + 0xda2a) = 51;
  *(short *)(editor + 0xdb98) = 32;
  *(short *)(editor + 0xdb9a) = 51;
  *(short *)(editor + 0xdd08) = 31;
  if (target_021a2b75)
    *(short *)(editor + 0xdd0a) = target_021a2c0c * 20 + 70;
  else if (editor[0x1c5d0] && editor[0x1c5d2])
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  else
    *(short *)(editor + 0xdd0a) = 110;
  for (int i = 0; i < 5; ++i)
    SetControlVisibility(editor + 0xce94 + (i + 11) * 0x170, 0);
  DoNothing_021f5ba0(editor, index);
  UpdateSoundPatternMarker(editor);
}
