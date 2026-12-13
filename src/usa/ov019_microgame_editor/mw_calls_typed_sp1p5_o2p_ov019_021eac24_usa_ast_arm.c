/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationFrameButtonStates ov019_021eac24_usa_ast
#define gSaveManagerHigh target_021cad24
#define GetObjectArtFrameCount target_02031458
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define RefreshAnimationFrameControls target_021f9654
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gSaveManagerHigh[];
/* Byte 0x16 of the art's entry: probably its number of frames. */
s32 GetObjectArtFrameCount(s32 game, s32 object, s32 art);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void RefreshAnimationFrameControls(void *);

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*((s32 *) (gSaveManagerHigh + 0xB2C)))
/* controlsFF00[6]-[9] are the four frame buttons; [5] a marker shown
 * after a change. */
#define FIRST_FRAME_BUTTON 6
#define FRAME_BUTTONS 4
#define CHANGE_MARKER controlsFF00[5]
/* Frame button animations. */
#define FRAME_USED 0
#define FRAME_CURRENT 4
#define FRAME_EMPTY 8

/* Runs while `panel` is shown. While the change marker is shown it waits
 * until the panel's time passes 20 ticks, then refreshes the frame
 * controls and hides the marker. Otherwise it highlights the frame shown
 * by sprite10ED0 among the four frame buttons, marking the frames the
 * chosen art has as used and the rest as empty. The visibility tests keep
 * the shift form: `flags & CONTROL_VISIBLE` compiles differently. */
void UpdateAnimationFrameButtonStates(MicrogameEditor *editor, EditorPanel *panel)
{
  s32 time;
  s32 current;
  s32 frames;
  s32 i;
  s32 animation;
  if ((((u32) (panel->flags << 0x1C)) >> 0x1F) == 0)
  {
    return;
  }
  if ((((u32) (editor->CHANGE_MARKER.flags << 0x1C)) >> 0x1F) != 0)
  {
    time = panel->time;
    if (time / 0x1000 <= 0x14)
    {
      return;
    }
    RefreshAnimationFrameControls(editor);
    SetControlVisibility(&editor->CHANGE_MARKER, 0);
    return;
  }
  current = editor->sprite10ED0.frame;
  frames = GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt);
  i = 0;
  do
  {
    if (i == current)
    {
      animation = FRAME_CURRENT;
    }
    else
      if (i < frames)
    {
      animation = FRAME_USED;
    }
    else
    {
      animation = FRAME_EMPTY;
    }
    SetEntryAnimation(&editor->controlsFF00[i + FIRST_FRAME_BUTTON], 0, animation);
    i += 1;
  }
  while (i < FRAME_BUTTONS);
}
