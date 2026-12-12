/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSoundSlotSelection ov018_021dff6c_usa_AnimateSoundSlotSelection
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define StartWidgetMotion target_0200d78c
#define SetControlVisibility target_0200ea20
#define RefreshSongEditorTileStrip target_021dfe80
#define PlaySoundEffect target_02005ba4
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
void SetControlVisibility(u8 *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    StartWidgetMotion(u8 *, int, int, int, int, int, int), RefreshSongEditorTileStrip(u8 *),
    PlaySoundEffect(u8 *, int);
}

/* Instrument picker: switches to the instrument group of the pressed tab
 * (control byte 0xBC). Byte 0x8274 becomes group * 8; the selection cursor
 * (0x36A8 melodic / 0x7B10 rhythm) is shown only if the track's instrument in
 * the current pattern is in that group. Then animates the group marker and
 * the old and new tab buttons (0x170-byte widgets at 0x458, button 6 - group),
 * refreshes the tile strip and plays sound effect 97. */
extern "C" void AnimateSoundSlotSelection(u8 *editor, u8 *control) {
  u8 previous = editor[0x8274];
  editor[0x8274] = control[0xbc] << 3;
  /* (song at 0x8268)->patterns[pattern at 0x826C].instrument[track at 0x8270] */
  SetControlVisibility(*(int *)(editor + 0x8270) != 4 ? editor + 0x36a8 : editor + 0x7b10,
                       ((unsigned)editor[0x8274] >> 3) ==
                           ((unsigned)(u8)(*(MusicSong **)(editor + 0x8268))
                                ->patterns[*(int *)(editor + 0x826c)]
                                .instrument[*(int *)(editor + 0x8270)] >> 3));
  u8 *marker = editor + 0x1148;
  short start = *(short *)(marker + 0x38);
  short end = *(short *)(control + 0x14);
  if (*(short *)(marker + 0x14))
    start = *(short *)(marker + 0x14);
  *(short *)(marker + 0x14) = 0;
  UpdateAnimationTimer(marker + 0x24);
  StartWidgetMotionDefault(marker + 0x24, 0, -1, start, 0, 4);
  StartWidgetMotionDefault(marker + 0x24, 8, -1, end, 0, 0);
  u8 *cursor = editor + 0xfd8;
  short frame = control[0xbc] + 66 + *(short *)(cursor + 0x16e);
  *(short *)(cursor + 0x14) = 0;
  UpdateAnimationTimer(cursor + 0x24);
  StartWidgetMotionDefault(cursor + 0x24, 0, -1, start, 0, 1);
  StartWidgetMotionDefault(cursor + 0x24, 2, -1, start, -6, 0);
  StartWidgetMotionDefault(cursor + 0x24, 5, frame, end, -6, 1);
  StartWidgetMotionDefault(cursor + 0x24, 7, -1, end, 0, 1);
  u8 *buttons = editor + 0x458;
  u8 *oldButton = buttons + (6 - ((unsigned)previous >> 3)) * 0x170;
  u8 *newButton = buttons + (6 - ((unsigned)editor[0x8274] >> 3)) * 0x170;
  UpdateAnimationTimer(oldButton + 0x24);
  StartWidgetMotion(oldButton + 0x24, 0, -1, 0, 0, 0, 0);
  StartWidgetMotion(oldButton + 0x24, 5, -1, 0, 0, 0, 1);
  UpdateAnimationTimer(newButton + 0x24);
  StartWidgetMotion(newButton + 0x24, 0, -1, 0, 0, 0, 1);
  StartWidgetMotion(newButton + 0x24, 5, -1, 0, 0, 0, 0);
  RefreshSongEditorTileStrip(editor);
  PlaySoundEffect(editor + 0xc0, 97);
}
