/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSoundColumnPreview ov018_021f2d5c_usa_RefreshSoundColumnPreview
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define HideElementAtD4C target_0203984c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern const short target_0220ad1c[];
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}

extern "C" {
extern u8 *gMusicSong, gMessageBank[];
int GetMessageString(u8 *, int);
void SetPromptTextImmediate(u8 *, int), SaveSongUndoSnapshotFromSource(u8 *);
}

extern "C" void HideElementAtD4C(u8*);

extern "C" void RefreshSoundColumnPreview(u8 *s) {
  
  int same;
  int i;
  u8 *buf;
  int count;
  HideElementAtD4C(s);if(*(int*)(s+0x209ec)!=4)SetPromptTextImmediate(s,GetMessageString(gMessageBank,0x130042));else SetPromptTextImmediate(s,GetMessageString(gMessageBank,0x130043));
  s[0x1c5d0] = 0;
  s[0x1c5d3] = 0;
  SetSpriteAnimationIndex(s + 0xddbc, 174);
  *(short *)(s + 0xdd0a) = 110;
  SetControlVisibility(s + 0xad5c, 0);
  short y = target_0220ad1c[34], x = target_0220ad1c[33];
  MoveWidgetToAbsolutePositionAlt(s + 0xabec, x, y + 32, 8, 4);
  MoveWidgetToAbsolutePositionAlt(s + 0xb114, x, y, 8, 4);
  same = 1;
  buf = gMusicSong;
  count = buf[6];
  i = 0;
  for (; i < count; i++) {
    int col = *(int *)(s + 0x209ec);
    if (*((u8 *)(col + (int)(buf + i * 276)) + 273) != (s + i)[0x20a00]) {
      same = 0;
      break;
    }
  }
  if (!same)
    SaveSongUndoSnapshotFromSource(s);
}

