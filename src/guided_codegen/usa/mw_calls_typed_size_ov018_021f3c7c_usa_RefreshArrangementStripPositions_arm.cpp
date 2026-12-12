/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementStripPositions ov018_021f3c7c_usa_RefreshArrangementStripPositions
#define SetControlVisibility target_0200ea20
#define IsArrangementModeAtMost2 target_021f79a0
#define GetArrangementBarX target_021f44b0
#define gMusicSong target_021a2c1c
#define IsArrangementMode5 target_021f7928
#define SetArrangementStripSpritePosition target_021f4464
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicSong;
extern u8 target_0220b5dc[];
int IsArrangementMode5(u8 *), IsArrangementModeAtMost2(u8 *);
short GetArrangementBarX(u8 *, int);
void SetControlVisibility(void *, int), SetArrangementStripSpritePosition(u8 *, int, short, short);
}

/* Shows three controls (the third only when IsArrangementModeAtMost2 is
 * false), or hides them in mode 5. Then, for every slot, sets the short at
 * +0x16 of widget `slot` in the array at 0xe66c from the bar's y position and
 * moves the slot's strip sprite. */
extern "C" void RefreshArrangementStripPositions(u8 *editor) {
  if (IsArrangementMode5(editor)) {
    SetControlVisibility(editor + 0xaecc, 0);
    SetControlVisibility(editor + 0xa834, 0);
    if (!IsArrangementModeAtMost2(editor))
      SetControlVisibility(editor + 0x186d4, 0);
  } else {
    SetControlVisibility(editor + 0xaecc, 1);
    SetControlVisibility(editor + 0xa834, 1);
    if (!IsArrangementModeAtMost2(editor))
      SetControlVisibility(editor + 0x186d4, 1);
  }
  /* (u8): retail reads the slot count unsigned. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    *(short *)(editor + slot * 368 + 0xe682) = GetArrangementBarX(editor, slot) - 20;
    short y = GetArrangementBarX(editor, slot);
    /* x of widget id slot + 25 (the table read as target_0220b5de elsewhere). */
    SetArrangementStripSpritePosition(editor, slot, *(short *)(target_0220b5dc + slot * 64 + 0x642), y);
  }
}
