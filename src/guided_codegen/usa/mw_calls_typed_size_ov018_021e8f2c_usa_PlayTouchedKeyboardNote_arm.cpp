/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayTouchedKeyboardNote ov018_021e8f2c_usa_PlayTouchedKeyboardNote
#define gMusicEditTrack target_021a2c48
#define ClampInt_021de4e0 target_021de4e0
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define PlayMelodicTrackNote target_021eb994
#define PlayDrumTrackNote target_021ebb68
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
extern "C" {
extern u8 target_020c97d8[], target_021fb13c[];
unsigned short *GetTouchHistoryEntry(u8 *, int);
short GetTouchYRelative_021e6d90(u8 *, int);
void ClampInt_021de4e0(int *, int, int),
    PlayMelodicTrackNote(u8 *, int, int, int, int, int),
    PlayDrumTrackNote(u8 *, int, int, int, int);
}

/* Plays the key under the stylus on the on-screen keyboard. The touch's
 * height above y = 76 picks the key: 6 px per note slot (0-24) on a melodic
 * track, 11 px per drum (0-13) on the rhythm track. On a melodic track, a
 * touch at or right of the keyboard's x origin on a slot whose
 * target_021fb13c entry is >= 3 moves to the slot below (lower 4 px of the
 * slot) or above. The note plays only when it differs from the last one
 * (editor +0x2b75c). */
extern "C" void PlayTouchedKeyboardNote(u8 *editor, u8 *keyboard) {
  int touch = keyboard[30];
  short origin = *(short *)(keyboard + 16);
  short dx = *GetTouchHistoryEntry(target_020c97d8, touch) - origin;
  short y = GetTouchYRelative_021e6d90(keyboard, touch);
  if (gMusicEditTrack != 4) {
    int height = 76 - y;
    int note = height / 6;
    ClampInt_021de4e0(&note, 0, 24);
    if (target_021fb13c[note] >= 3 && dx >= 0) {
      if (height - note * 6 <= 3)
        --note;
      else
        ++note;
    }
    if (note != *(int *)(editor + 0x2b75c)) {
      *(int *)(editor + 0x2b75c) = note;
      PlayMelodicTrackNote(editor, 16, gMusicEditTrack, note, 1, 1);
    }
  } else {
    int drum = (76 - y) / 11;
    ClampInt_021de4e0(&drum, 0, 13);
    if (drum != *(int *)(editor + 0x2b75c)) {
      *(int *)(editor + 0x2b75c) = drum;
      PlayDrumTrackNote(editor, 16, drum, 1, 1);
    }
  }
}
