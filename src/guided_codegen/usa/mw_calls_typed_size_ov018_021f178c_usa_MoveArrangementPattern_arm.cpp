/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveArrangementPattern ov018_021f178c_usa_MoveArrangementPattern
#define SetSoundEditorMode target_021f66a4
#define DoNothing_021f5ba0 target_021f5ba0
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshot target_021f4584
#define MoveSongRecord target_021f7238
#define SelectSoundPattern target_021f6550
#define PositionSoundPatternCursor target_021f3460
#define BuildSoundPatternBeatMasks target_021f6f18
#define RefreshArrangementBarImages target_021f3560
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define SetArrangementStripSpritePosition target_021f4464
#define SelectArrangementSlot target_021f6df4
#define GetArrangementBarX target_021f44b0
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *gMusicSong;
extern int target_021a2bfc;
extern u8 target_0220b5dc[];
void SetSoundEditorMode(u8 *, int), SaveSongUndoSnapshot(u8 *, int, int),
    MoveSongRecord(u8 *, int, int), SelectSoundPattern(u8 *, int),
    PositionSoundPatternCursor(u8 *, int), BuildSoundPatternBeatMasks(u8 *), RefreshArrangementBarImages(u8 *),
    DoNothing_021f5ba0(u8 *, int), UpdateSongLengthTimeDigits(u8 *), UpdatePlaybackTimeDigits(u8 *),
    SetArrangementStripSpritePosition(u8 *, int, short, short), SelectArrangementSlot(u8 *, int, int);
short GetArrangementBarX(u8 *, int);
}

extern "C" void MoveArrangementPattern(u8 *s, u8 *w) {
  s[88] &= ~128;
  s[0x22456] = 0;
  *(MemberCallbackRecord *)(w + 180) = target_020bfc00;
  int dst = (*(int *)(s + 0x1c60c));
  if (dst == -1) {
    SetSoundEditorMode(s, 0);
    return;
  }
  SaveSongUndoSnapshot(s, -1, dst);
  MoveSongRecord(s, (*(int *)(s + 0x1c608)), (*(int *)(s + 0x1c60c)));
  dst = (*(int *)(s + 0x1c60c));
  if ((*(int *)(s + 0x1c608)) < dst)
    target_021a2bfc = dst - 1;
  else
    target_021a2bfc = dst;
  SelectSoundPattern(s, target_021a2bfc);
  PositionSoundPatternCursor(s, 1);
  BuildSoundPatternBeatMasks(s);
  RefreshArrangementBarImages(s);
  DoNothing_021f5ba0(s, target_021a2bfc);
  UpdateSongLengthTimeDigits(s);
  UpdatePlaybackTimeDigits(s);
  SetSoundEditorMode(s, 0);
  for (int i = 0; i < gMusicSong[6]; ++i) {
    short y = GetArrangementBarX(s, i);
    short x = *(short *)(target_0220b5dc + i * 64 + 0x642);
    SetArrangementStripSpritePosition(s, i, x, y);
  }
  SelectArrangementSlot(s, target_021a2bfc, 0);
  DoNothing_021f5ba0(s, target_021a2bfc);
}
