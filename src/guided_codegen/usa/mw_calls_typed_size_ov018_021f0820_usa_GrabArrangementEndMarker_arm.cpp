/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabArrangementEndMarker ov018_021f0820_usa_GrabArrangementEndMarker
#define gMusicSong target_021a2c1c
#define PlaySoundEffect target_02005ba4
#define GetTouchPosition target_020059b4
#define SetSoundEditorMode target_021f66a4
#define IsArrangementMode5 target_021f7928
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementMode1 target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern MusicSong *gMusicSong;
void PlaySoundEffect(void *, int), SetSoundEditorMode(u8 *, int);
int IsArrangementMode5(u8 *);
short GetAbsoluteX(void *), GetAbsoluteY(void *);
}
/* Editor fields by offset. */
#define I(o) (*(int *)(editor + (o)))
#define GRAB_OFFSET_X I(0x1c618)       /* touch position inside the grabbed widget */
#define GRAB_OFFSET_Y I(0x1c61c)
#define END_MARKER_START I(0x1c610)    /* pattern count when the drag started */
#define END_MARKER_COUNT I(0x1c614)    /* pattern count the marker points at */
#define END_MARKER_WIDGET (editor + 0x108ec)
#define CB(base, o) (*(MemberCallbackRecord *)((base) + (o)))
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
int IsSoundOptionFlag5Clear(u8 *), IsArrangementMode1(u8 *), IsArrangementModeAtMost2(u8 *);
void SetPromptTextImmediate(u8 *, int), SetSpriteAnimationIndex(void *, int);
}

/* Starts dragging the song's end marker, if the touch is close enough to it
 * and the editor is in a mode that allows it: shows a prompt, installs the
 * drag callbacks on `widget`, records the current pattern count, greys the
 * arrangement bars and other controls, and switches the editor to mode 4. */
extern "C" void GrabArrangementEndMarker(u8 *editor, u8 *widget) {
  if (!IsSoundOptionFlag5Clear(editor) || IsArrangementMode5(editor) || IsArrangementMode1(editor) ||
      IsArrangementModeAtMost2(editor))
    return;
  int touchX = GetTouchPosition(target_020c97d8)[0],
      touchY = GetTouchPosition(target_020c97d8)[1];
  int x = GetAbsoluteX(END_MARKER_WIDGET), y = GetAbsoluteY(END_MARKER_WIDGET);
  GRAB_OFFSET_X = touchX - x;
  GRAB_OFFSET_Y = touchY - y;
  if (GRAB_OFFSET_X < -8 || GRAB_OFFSET_X > 24 || GRAB_OFFSET_Y < -24 || GRAB_OFFSET_Y > -4)
    return;
  PlaySoundEffect(editor + 0x25a0, 14);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x170002));
  SetSpriteAnimationIndex(editor + 0x109b4, 162);
  MemberCallbackRecord a = target_0220a244[53];
  a.encodedThisAdjustment -= 112;
  CB(widget, 0x74) = a;
  MemberCallbackRecord b = target_0220a244[52];
  b.encodedThisAdjustment -= 112;
  CB(widget, 0x5c) = b;
  editor[0x22457] = 1; /* end marker drag active */
  PlaySoundEffect(editor + 0x25a0, 50);
  I(0x2244c) = 0;
  I(0x22450) = 0;
  editor[0x22454] = 0;
  /* The (u8) casts match retail, which reads these song bytes unsigned. */
  END_MARKER_COUNT = END_MARKER_START = (u8)gMusicSong->pattern_count;
  /* Byte 0xde of each bar widget: element slot + 25 of the 368-byte widget
   * array at 0xe66c. */
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot)
    (editor + (slot + 25) * 368)[0xe74a] = 3;
  editor[0xc5ba] = 2;
  editor[0x12dba] = 2;
  editor[0x12f2a] = 2;
  editor[0xa9ea] = 1;
  editor[0xab5a] = 1;
  editor[0xcbba] = 1;
  editor[0xcd2a] = 1;
  SetSoundEditorMode(editor, 4);
}
