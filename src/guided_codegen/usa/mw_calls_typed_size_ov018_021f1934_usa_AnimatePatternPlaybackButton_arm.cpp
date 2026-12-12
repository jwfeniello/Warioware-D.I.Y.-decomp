/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimatePatternPlaybackButton ov018_021f1934_usa_AnimatePatternPlaybackButton
#define StartWidgetMotion target_0200d78c
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
#define UpdateAnimationTimer target_0200d814
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEffect target_02005ba4
#define DynamicCast target_020b6384
#define gMusicSong target_021a2c1c
#define SetSoundEditorMode target_021f66a4
#define SaveSongUndoSnapshot target_021f4584
#define MoveSongRecord target_021f7238
#define SelectSoundPattern target_021f6550
#define PositionSoundPatternCursor target_021f3460
#define BuildSoundPatternBeatMasks target_021f6f18
#define RefreshArrangementBarImages target_021f3560
#define DoNothing_021f5ba0 target_021f5ba0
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
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
extern MemberCallbackRecord target_0220a244[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int), *GetArrayElement16(u8 *, int);
int SumAnimFrameDurations(u8 *);
void UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, unsigned short, short, short, short, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int), PlaySoundEffect(u8 *, int);
}

extern "C" void AnimatePatternPlaybackButton(u8 *s, u8 *w) {
  int end;
  u8 *p = w;
  if (w)
    p = DynamicCast(w, target_020c0544, target_020c0588, -1);
  if (s[0x209e8]) {
    int t = SumAnimFrameDurations(GetArrayElement16(*(u8 **)(s + 0x24d4), 405));
    end = t + SumAnimFrameDurations(GetArrayElement16(*(u8 **)(s + 0x24d4), 404));
    p[44] &= ~1;
    UpdateAnimationTimer(p + 36);
    StartWidgetMotion(p + 36, 0, 405, 0, 0, 0, 1);
    StartWidgetMotion(p + 36, t, 404, 0, 0, 0, 9);
    StartWidgetMotion(p + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[49];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    AnimatePromptTextFromTable(s, w, 1, 0);
    PlaySoundEffect(s + 0x25a0, 17);
  } else if (s[0x209e9]) {
    int t = SumAnimFrameDurations(GetArrayElement16(*(u8 **)(s + 0x24d4), 406));
    end = t + SumAnimFrameDurations(GetArrayElement16(*(u8 **)(s + 0x24d4), 403));
    p[44] &= ~1;
    UpdateAnimationTimer(p + 36);
    StartWidgetMotion(p + 36, 0, 406, 0, 0, 0, 1);
    StartWidgetMotion(p + 36, t, 403, 0, 0, 0, 9);
    StartWidgetMotion(p + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[48];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    AnimatePromptTextFromTable(s, w, 2, 0);
    PlaySoundEffect(s + 0x25a0, 18);
  } else {
    unsigned short t =
        SumAnimFrameDurations(GetArrayElement16(*(u8 **)(s + 0x24d4), 407));
    p[44] &= ~1;
    UpdateAnimationTimer(p + 36);
    StartWidgetMotion(p + 36, 0, 407, 0, 0, 0, 1);
    StartWidgetMotion(p + 36, t, 401, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[47];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(p + 164) = cb;
    AnimatePromptTextFromTable(s, w, 0, 0);
    PlaySoundEffect(s + 0x25a0, 3);
  }
  s[88] |= 128;
}
