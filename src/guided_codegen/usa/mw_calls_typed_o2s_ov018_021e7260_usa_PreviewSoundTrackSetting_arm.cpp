/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewSoundTrackSetting_021e7260 ov018_021e7260_usa_PreviewSoundTrackSetting
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
#define SetMusicSettingSpriteFrame10C target_021eaeac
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
struct Track {
  u8 data[0x114];
};

extern "C" void PreviewSoundTrackSetting_021e7260(u8 *s) {
  ConfigureScoreTouchRegion(s);
  SetMusicSettingSpriteFrame107(s, 0);
  SetPromptTextImmediate(s, GetMessageString(gMessageBank, 1245268));
  SetSoundEditorPanelFlags_021e6f48(s, 0);
  long temp = (long)gMusicEditPatternIndex;
  int selected = *(int *)(s + 0x2b76c);
  u8 *p = ((Track *)(gMusicEditSong + 7))[((int)temp)].data;
  if (selected == *(volatile u8 *)((p + gMusicEditTrack) + 256))
    return;
  temp = (long)(p + 256)[gMusicEditTrack];
  (p + 256)[gMusicEditTrack] = selected;
  CopyTrackSettingsFromEditor(s);
  (gMusicEditSong + gMusicEditPatternIndex * 0x114 + gMusicEditTrack)[263] = (u8)temp;
  PlaySoundEditorOpenCloseSound(s);
}
