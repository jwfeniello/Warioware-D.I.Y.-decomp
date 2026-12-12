/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMovedNotes ov018_021e99a8_usa_ClearMovedNotes
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define MemCopyAsm target_020956d8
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
extern "C" void MemCopyAsm(void *, void *, unsigned);

extern "C" void ClearMovedNotes(u8 *s) {
  if (*(int *)(s + 0x2b744) != 2)
    return;
  if (gMusicEditTrack != 4) {
    MemCopyAsm(s + 0x2bce5 + gMusicEditTrack * 32,
                    (signed char *)gMusicEditSong + 7 + gMusicEditPatternIndex * 276 +
                        gMusicEditTrack * 32,
                    32);
    int dx = *(int *)(s + 0x2bf10), page = *(int *)(s + 0x2b74c);
    int high = page + (*(int *)(s + 0x2bf08) + dx) / 12;
    {
      int i = page + (*(int *)(s + 0x2bf00) + dx) / 12;
      for (; i < high; ++i) {
          if (i >= 0 && i < 32)
            ((signed char (*)[32])((signed char *)gMusicEditSong + gMusicEditPatternIndex * 276 + 7))[gMusicEditTrack][i] = -1;
      }
    }
  } else {
    signed char *row = (signed char *)gMusicEditSong + 7 + gMusicEditPatternIndex * 276;
    MemCopyAsm(s + 0x2bd65, row + 128, 128);
    int dx = *(int *)(s + 0x2bf10), page = *(int *)(s + 0x2b74c);
    int high = page + (*(int *)(s + 0x2bf08) + dx) / 12;
    for (int i = page + (*(int *)(s + 0x2bf00) + dx) / 12; i < high; ++i) {
      if (i >= 0 && i < 32)
        for (int j = 0; j < 4; ++j)
          ((signed char (*)[32])((signed char *)gMusicEditSong + gMusicEditPatternIndex * 276 + 7))[4 + j][i] = -1;
    }
  }
}