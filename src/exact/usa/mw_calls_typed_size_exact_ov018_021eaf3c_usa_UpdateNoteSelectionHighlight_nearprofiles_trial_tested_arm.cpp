/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNoteSelectionHighlight_021eaf3c ov018_021eaf3c_usa_UpdateNoteSelectionHighlight_v0
#define gMusicEditTrack target_021a2c48
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gMusicEditTrack;
void SetAnimationIfChanged(u8 *, short), SetControlVisibility(u8 *, int);
}
/* Holds a rectangle (fields at 0x1FC) and two enable flags. */
struct Box {
  u8 pad[0x1fc];
  int x1, y1, x2, y2;
  u8 pad2[0x220 - 0x20c];
  u8 on;
  u8 pad3[0x23c - 0x221];
  int on2;
};
extern "C" {
extern Box target_020c94f4;
}

/* Editor fields used here. */
#define FIRST_VISIBLE_STEP(e) (*(int *)((e) + 0x2b74c))
#define SELECT_LEFT(e)        (*(int *)((e) + 0x2bf00)) /* selection rectangle, grid pixels */
#define SELECT_RIGHT(e)       (*(int *)((e) + 0x2bf08))
#define SELECT_OFFSET_X(e)    (*(int *)((e) + 0x2bf10)) /* how far the selection was dragged */
#define SELECT_TRACK(e)       (*(int *)((e) + 0x2bf18)) /* -1: no selection */

/* Shows the selection highlight: the widget at 0xAB64 gets animation
 * 154 + the selection's width in steps (clipped to the 32 steps, 12 pixels
 * each) and is placed over the selection at half horizontal scale, on the
 * edited track's row (24 pixels per track); the rectangle in target_020c94f4
 * is set to the same area and enabled. Hides the widget if there is no
 * selection. */
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(u8 *editor) {
  if (SELECT_TRACK(editor) != -1) {
    int scrollX = FIRST_VISIBLE_STEP(editor) * 12, dx = SELECT_OFFSET_X(editor);
    int left = SELECT_LEFT(editor) + dx, right = SELECT_RIGHT(editor) + dx;
    if (left < -scrollX)
      left = -scrollX;
    if (right > 384 - scrollX)
      right = 384 - scrollX;
    int end = right / 12;
    SetAnimationIfChanged(editor + 0xac2c, end - left / 12 + 154);
    {
      int sum = left + right;
      *(short *)(editor + 0xab78) = FIRST_VISIBLE_STEP(editor) * 12 / 2 + 32 + sum / 4;
    }
    *(short *)(editor + 0xab7a) = gMusicEditTrack * 24 + 58;
    SetControlVisibility(editor + 0xab64, 1);
    scrollX = FIRST_VISIBLE_STEP(editor) * 12;
    dx = SELECT_OFFSET_X(editor);
    int selLeft = SELECT_LEFT(editor) + dx, selRight = SELECT_RIGHT(editor) + dx;
    int x1 = (selLeft + scrollX) / 2, x2 = (selRight + scrollX) / 2;
    if (x1 < 0)
      x1 = 0;
    if (x2 > 192)
      x2 = 192;
    target_020c94f4.x1 = x1 + 32;
    target_020c94f4.y1 = gMusicEditTrack * 24 + 53;
    target_020c94f4.x2 = x2 + 32;
    target_020c94f4.y2 = gMusicEditTrack * 24 + 63;
    target_020c94f4.on = 1;
    target_020c94f4.on2 = 1;
  } else
    SetControlVisibility(editor + 0xab64, 0);
}
