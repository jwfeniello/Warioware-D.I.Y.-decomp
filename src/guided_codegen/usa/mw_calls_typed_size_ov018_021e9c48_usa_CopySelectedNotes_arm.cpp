/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySelectedNotes ov018_021e9c48_usa_CopySelectedNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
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
struct Pattern {
  signed char pad[7];
  signed char tracks[4][32], drums[4][32], tail[13];
};

extern "C" void CopySelectedNotes(u8 *s) {
  for (int i = 0; i < 16; ++i) {
    ((signed char *)s + i)[0x2bdf9] = -1;
    for (int j = 0; j < 4; ++j)
      ((signed char *)s + i + j * 16)[0x2be09] = -1;
  }
  int page = *(int *)(s + 0x2b74c);
  int from = page + *(int *)(s + 0x2bf00) / 12,
      to = page + *(int *)(s + 0x2bf08) / 12;
  if (gMusicEditTrack != 4) {
    for (int i = from; i < to; ++i)
      if (i >= 0 && i < 32) {
        long row = (long)(((long)gMusicEditSong + gMusicEditPatternIndex * 276) +
                          (gMusicEditTrack << 5));
        row += i;
        (s + (i - from))[0x2bdf9] = ((signed char *)row)[7];
      }
  } else {
    for (int i = from; i < to; ++i)
      if (i >= 0 && i < 32)
        for (int j = 0; j < 4; ++j)
          (s + (i - from) + j * 16)[0x2be09] =
              (i +
               (signed char *)(&((Pattern *)gMusicEditSong)[gMusicEditPatternIndex]) +
               (j << 5))[0x87];
  }
}
