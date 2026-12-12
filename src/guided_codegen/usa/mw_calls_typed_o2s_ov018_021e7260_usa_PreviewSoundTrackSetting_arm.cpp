/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewSoundTrackSetting_021e7260 ov018_021e7260_usa_PreviewSoundTrackSetting
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define CopyTrackSettingsFromEditor target_021e973c
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}

/* Sets up the prompt for choosing the edited track's volume (message 0x130054),
 * then previews the choice: if the selection (editor +0x2b76c) differs from
 * the pattern's volume, it is stored, CopyTrackSettingsFromEditor runs, and the
 * old volume is put back. */
extern "C" void PreviewSoundTrackSetting_021e7260(u8 *editor) {
  ConfigureScoreTouchRegion(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x130054));
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
  /* `value` holds the pattern index, then the old volume; one variable for
   * both keeps the retail register use. */
  long value = (long)gMusicEditPatternIndex;
  int selected = *(int *)(editor + 0x2b76c);
  u8 *pattern = (u8 *)&gMusicEditSong->patterns[(int)value];
  /* pattern->volume[track]; the byte offsets and the volatile read keep the
   * retail address arithmetic. */
  if (selected == *(volatile u8 *)((pattern + gMusicEditTrack) + MUSIC_PATTERN_VOLUME_OFFSET))
    return;
  value = (long)(pattern + MUSIC_PATTERN_VOLUME_OFFSET)[gMusicEditTrack];
  (pattern + MUSIC_PATTERN_VOLUME_OFFSET)[gMusicEditTrack] = selected;
  CopyTrackSettingsFromEditor(editor);
  ((u8 *)gMusicEditSong->patterns[gMusicEditPatternIndex].volume)[gMusicEditTrack] = (u8)value;
  PlaySoundEditorOpenCloseSound(editor);
}
