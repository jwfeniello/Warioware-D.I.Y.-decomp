/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshDrumColumnNotes ov018_021ea6a8_usa_RefreshDrumColumnNotes
#define SetControlVisibility target_0200ea20
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditTrack target_021a2c48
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
struct Bar {
  u8 data[0x114];
};
struct W {
  u8 bytes[368];
};
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int);
}

extern "C" void RefreshDrumColumnNotes(u8 *s, int step) {
  int scroll = *(short *)(s + 0xafc8) - 120;
  for (int row = 0; row < 4; ++row) {
    int slot = step + (row << 5);
    int note =
        (step + (signed char *)(&((Bar *)gMusicEditSong)[gMusicEditPatternIndex]) +
         (row << 5))[135];
    u8 *w = ((W *)(s + 0xb08c))[slot].bytes;
    SetSpriteAnimationIndex(w + 200, note + 83);
    *(short *)(w + 22) = (-note) * 11 + 72;
    SetControlVisibility(w, note != -1);
    w[32] |= 16;
    if (scroll + *(short *)(w + 20) < -96)
      SetControlVisibility(w, 0);
    if (scroll + *(short *)(w + 20) > 96)
      SetControlVisibility(w, 0);
    int sel = *(int *)(s + 0x2b754);
    if (sel == step && row != 0) {
      long pos = (long)gMusicEditSong + gMusicEditPatternIndex * 276;
      pos += sel;
      if (note == ((signed char *)pos)[135])
        SetControlVisibility(w, 0);
    }
  }
}
