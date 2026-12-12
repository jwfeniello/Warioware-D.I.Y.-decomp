/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropArrangementEndMarker ov018_021f0c54_usa_DropArrangementEndMarker
#define gMusicSong target_021a2c1c
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetSoundEditorMode target_021f66a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetArrangementBarX target_021f44b0
#define SetSpriteAnimationIndex target_0200aa2c
#define SelectSoundPattern target_021f6550
#define SaveSongUndoSnapshot target_021f4584
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSoundPatternHighlights target_021f4510
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern const short target_0220b5de[]; /* per widget id, stride 32 shorts; [0] = x */
extern MusicSong *gMusicSong;
void HideEditorPanelWithMotion(u8 *), PlaySoundEffectAlt(void *, int),
    PlaySoundEffect(void *, int), SetSoundEditorMode(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
short GetArrangementBarX(u8 *, int);
}
/* Editor fields by offset. */
#define I(o) (*(int *)(editor + (o)))
#define END_MARKER_COUNT I(0x1c614)    /* pattern count the marker points at */
#define CB(base, o) (*(MemberCallbackRecord *)((base) + (o)))
extern "C" {
void SetSpriteAnimationIndex(void *, int), SelectSoundPattern(u8 *, int),
    SaveSongUndoSnapshot(u8 *), UpdateSongLengthTimeDigits(u8 *), UpdatePlaybackTimeDigits(u8 *),
    UpdateSoundPatternHighlights(u8 *);
}

/* Ends a drag of the song's end marker: clears the drag callbacks on
 * `widget`, restores the controls greyed by GrabArrangementEndMarker, snaps
 * the marker widget to the end of the chosen bar, and if the pattern count
 * changed, saves an undo snapshot, stores the new count in the song and
 * refreshes the length and time displays. */
extern "C" void DropArrangementEndMarker(u8 *editor, u8 *widget) {
  HideEditorPanelWithMotion(editor);
  CB(widget, 0x74) = target_020bfc00;
  CB(widget, 0x5c) = target_020bfc00;
  PlaySoundEffectAlt(editor + 0x25a0, 1);
  PlaySoundEffect(editor + 0x25a0, 51);
  /* Byte 0xde of each bar widget: element slot + 25 of the 368-byte widget
   * array at 0xe66c. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot)
    (editor + (slot + 25) * 368)[0xe74a] = 0;
  editor[0xc5ba] = 0;
  editor[0x12dba] = 0;
  editor[0x12f2a] = 0;
  editor[0xa9ea] = 0;
  editor[0xab5a] = 0;
  editor[0xcbba] = 0;
  editor[0xcd2a] = 0;
  int count = END_MARKER_COUNT;
  short x = target_0220b5de[(count + 24) * 32]; /* x of the last bar used */
  int y = GetArrangementBarX(editor, count - 1) - 9;
  MoveWidgetToAbsolutePositionAlt(editor + 0x108ec, x + 8, y, 8, 4);
  MemberCallbackRecord cb = target_0220a244[51];
  cb.encodedThisAdjustment -= 112;
  CB(editor, 0x109a0) = cb;
  SetSpriteAnimationIndex(editor + 0x109b4, 161);
  editor[0x58] |= 128;
  SetSoundEditorMode(editor, 0);
  SelectSoundPattern(editor, END_MARKER_COUNT - 1);
  /* The (u8) cast matches retail, which reads the count unsigned. */
  if (END_MARKER_COUNT != (u8)gMusicSong->pattern_count) {
    SaveSongUndoSnapshot(editor);
    gMusicSong->pattern_count = END_MARKER_COUNT;
    UpdateSongLengthTimeDigits(editor);
    UpdatePlaybackTimeDigits(editor);
    UpdateSoundPatternHighlights(editor);
  }
}
