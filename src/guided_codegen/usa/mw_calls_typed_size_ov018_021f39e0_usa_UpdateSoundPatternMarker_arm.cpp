/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPatternMarker ov018_021f39e0_usa_UpdateSoundPatternMarker
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define IsArrangementMode5 target_021f7928
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern u8 *gMusicSong;
extern int target_021a2bf4;
int IsArrangementMode5(u8 *);
void SetControlVisibility(u8 *, int);
}
extern "C" void UpdateSoundPatternMarker(u8 *editor) {
  int mode = *(int *)(editor + 0x1c5cc);
  if (mode == 1 || mode == 5 || gMusicSong[2] == 24) {
    SetControlVisibility(editor + 0xd734, 0);
    SetControlVisibility(editor + 0xd8a4, 0);
    return;
  }
  SetControlVisibility(editor + 0xd734, 1);
  SetControlVisibility(editor + 0xd8a4, 0);
  int offset = *(short *)(editor + 0xda28) - 31;
  if (IsArrangementMode5(editor)) {
    *(short *)(editor + 0xd748) =
        32 + 192 * (gMusicSong[2] - target_021a2bf4);
    SetControlVisibility(editor + 0xd8a4, 0);
  } else {
    int scroll = *(int *)(editor + 0x1c600) / 240;
    *(short *)(editor + 0xd748) =
        offset + (gMusicSong[2] * 192 + 32 - ((scroll * 192) >> 12));
  }
}
