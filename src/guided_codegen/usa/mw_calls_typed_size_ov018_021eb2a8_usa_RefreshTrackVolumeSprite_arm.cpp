/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTrackVolumeSprite ov018_021eb2a8_usa_RefreshTrackVolumeSprite
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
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
struct W {
  u8 bytes[368];
};
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(u8 *, int);
}
extern "C" const short target_02208398[];
struct Score {
  u8 data[276];
};
struct Notes {
  u8 notes[256], vol[5], tail[15];
};

extern "C" void RefreshTrackVolumeSprite(u8 *s) {
  SetControlVisibility(s + 0x205a4, ((target_021a2bac * 276 + target_021a2c50) +
                                target_021a2c48)[263] != 0);
  SetSpriteAnimationIndex(s + 0x204fc, target_02208398[4] +
                                   ((target_021a2bac * 276 + target_021a2c50) +
                                    target_021a2c48)[263]);
  int track = *(volatile int *)&target_021a2c48;
  Notes *notes = (Notes *)(target_021a2c50 + 7);
  int bar = target_021a2bac;
  long row = (long)(notes[bar].vol);
  row += track;
  int v = *(u8 *)row;
  if (v)
    SetSpriteAnimationIndex(s + 0x2066c, target_02208398[36] + v - 1);
}
