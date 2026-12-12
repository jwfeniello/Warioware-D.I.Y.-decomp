/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSelectedNoteRange ov018_021e9b68_usa_ClearSelectedNoteRange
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
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
struct Bar {
  u8 data[0x114];
};
struct Pattern {
  signed char pad[7];
  signed char tracks[4][32];
  signed char drums[4][32];
  signed char tail[13];
};

extern "C" void ClearSelectedNoteRange(u8 *s) {
  if (*(short *)(s + 0x2d7a) != 1)
    return;
  int track = *(int *)(s + 0x2bf18);
  if (track >= 0 && track <= 3) {
    for (int i = *(int *)(s + 0x2bf1c); i < *(int *)(s + 0x2bf20); ++i) {
      int bar = target_021a2bac;
      u8 *song = target_021a2c50;
      int track = *(int *)(s + 0x2bf18);
      long row = (long)(song + bar * 276) + (track << 5);
      ((signed char *)(row + i))[7] = -1;
    }
  } else if (track == 4) {
    for (int i = *(int *)(s + 0x2bf1c); i < *(int *)(s + 0x2bf20); ++i)
      for (int j = 0; j < 4; ++j)
        (*(Pattern *)(target_021a2bac * 0x114 + target_021a2c50)).drums[j][i] =
            -1;
  }
}