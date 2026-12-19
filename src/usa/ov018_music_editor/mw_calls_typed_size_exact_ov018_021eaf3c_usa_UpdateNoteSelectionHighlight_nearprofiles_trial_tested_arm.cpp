/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNoteSelectionHighlight_021eaf3c ov018_021eaf3c_usa_UpdateNoteSelectionHighlight_v0
#define gScreens target_020c94f4
#define gMusicEditTrack target_021a2c48
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIfChanged target_0200aa6c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern int gMusicEditTrack;
void SetSpriteAnimationIfChanged(u8 *, short), SetControlVisibility(MusicWidget *, int);
}
/* Part of the display settings at data_020c94f4: probably a window
 * rectangle of the other screen (0x128 bytes after the block that
 * ConfigureScoreTouchRegion writes), its effect flag and the enabled
 * windows. */
struct DisplaySettings {
  u8 pad[0x1fc];
  int subWindowLeft, subWindowTop, subWindowRight, subWindowBottom; /* 0x1FC */
  u8 pad2[0x220 - 0x20c];
  u8 subWindowEffect;                                               /* 0x220 */
  u8 pad3[0x23c - 0x221];
  int subWindowMask;                                                /* 0x23C */
};
extern "C" {
extern DisplaySettings gScreens;
}

#define SELECTION_ANIMATION 154 /* + the selection's width in steps */
#define OVERVIEW_LEFT 32        /* x of step 0 in the overview, 6 px per step */
#define OVERVIEW_WIDTH 192
#define OVERVIEW_TRACK_HEIGHT 24

/* Shows the selection in the pattern overview: overview[51] gets
 * animation 154 + the selection's width in steps (clipped to the 32 steps,
 * 12 pixels each) and is placed over the selection at half scale, on the
 * edited track's row (24 pixels per track); the window rectangle in
 * data_020c94f4 is set to the same area and enabled. Hides the widget if
 * there is no selection (selectTrack -1). */
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *editor) {
  if (editor->selectTrack != -1) {
    int scrollX = editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH, dx = editor->moveX;
    int left = editor->selectLeft + dx, right = editor->selectRight + dx;
    if (left < -scrollX)
      left = -scrollX;
    if (right > MUSIC_STEPS * NOTE_EDITOR_STEP_WIDTH - scrollX)
      right = MUSIC_STEPS * NOTE_EDITOR_STEP_WIDTH - scrollX;
    int end = right / NOTE_EDITOR_STEP_WIDTH;
    SetSpriteAnimationIfChanged(editor->overview[51].image, end - left / NOTE_EDITOR_STEP_WIDTH + SELECTION_ANIMATION);
    {
      int sum = left + right;
      editor->overview[51].x = editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH / 2 + OVERVIEW_LEFT + sum / 4;
    }
    editor->overview[51].y = gMusicEditTrack * OVERVIEW_TRACK_HEIGHT + 58;
    SetControlVisibility(&editor->overview[51], 1);
    scrollX = editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH;
    dx = editor->moveX;
    int selLeft = editor->selectLeft + dx, selRight = editor->selectRight + dx;
    int x1 = (selLeft + scrollX) / 2, x2 = (selRight + scrollX) / 2;
    if (x1 < 0)
      x1 = 0;
    if (x2 > OVERVIEW_WIDTH)
      x2 = OVERVIEW_WIDTH;
    gScreens.subWindowLeft = x1 + OVERVIEW_LEFT;
    gScreens.subWindowTop = gMusicEditTrack * OVERVIEW_TRACK_HEIGHT + 53;
    gScreens.subWindowRight = x2 + OVERVIEW_LEFT;
    gScreens.subWindowBottom = gMusicEditTrack * OVERVIEW_TRACK_HEIGHT + 63;
    gScreens.subWindowEffect = 1;
    gScreens.subWindowMask = 1;
  } else
    SetControlVisibility(&editor->overview[51], 0);
}
