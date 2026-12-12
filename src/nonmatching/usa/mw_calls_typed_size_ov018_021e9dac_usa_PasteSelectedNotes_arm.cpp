/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PasteSelectedNotes ov018_021e9dac_usa_PasteSelectedNotes
#define BackupSongNoteData target_021e9918
#define ClearSelectedNoteRange target_021e9b68
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
#define _s32_div_f target_020b3f68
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
extern "C" {
void BackupSongNoteData(u8 *), ClearSelectedNoteRange(u8 *);
int _s32_div_f(int, int);
}

extern "C" void PasteSelectedNotes(u8 *s) {
  int mode;
  mode = (*(int *)(s + 0x2b744));
  if (mode != 2 && mode != 3)
    return;
  BackupSongNoteData(s);
  ClearSelectedNoteRange(s);
  int dx = (*(int *)(s + 0x2bf10)), page = (*(int *)(s + 0x2b74c)),
      from = page + ((*(int *)(s + 0x2bf00)) + dx) / 12,
      to = page + ((*(int *)(s + 0x2bf08)) + dx) / 12;
  if (target_021a2c48 != 4) {
    int delta = ((int)(*(int *)(s + 0x2bf04)) + (*(int *)(s + 0x2bf14))) / 6;
    for (int i = from; i < to; ++i)
      if (i >= 0 && i < 32) {
        signed char note = (s + (i - from))[0x2bdf9];
        if (note != -1)
          note -= delta;
        if (note >= -1 && note < 25)
          (((signed char *)target_021a2c50 + target_021a2bac * 276) +
           (target_021a2c48 << 5) + i)[7] = note;
        else
          (((signed char *)target_021a2c50 + target_021a2bac * 276) +
           (target_021a2c48 << 5) + i)[7] = -1;
      }
  } else {
    int delta = ((int)(*(int *)(s + 0x2bf04)) + (*(int *)(s + 0x2bf14))) / 11;
    for (int i = from; i < to; ++i)
      if (i >= 0 && i < 32) {
        mode = 0;
        if (mode < 4) {
          do {
            signed char note = (s + (i - from) + mode * 16)[0x2be09];
            if (note != -1)
              note -= delta;
            if (note >= -1 && note < 14)
              (i + ((signed char *)target_021a2c50 + target_021a2bac * 276) +
               (mode << 5))[135] = note;
            else
              (i + ((signed char *)target_021a2c50 + target_021a2bac * 276) +
               (mode << 5))[135] = -1;
            ++mode;
          } while (mode < 4);
        }
      }
  }
}