/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragArrangementPattern_021f0e64 ov018_021f0e64_usa_DragArrangementPattern_v0
#define gMusicSong target_021a2c1c
#define GetArrangementBarY target_021f44b0
#define gArrangementSelectedSlot target_021a2bfc
#define gArrangementLayoutX target_0220b5de
#define gTouchInput target_020c97d8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlVisibility target_0200ea20
#define GetTouchPosition target_020059b4
#define gArrangementLayout target_0220b5dc
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern const ArrangementLayout gArrangementLayout[];
extern MusicSong *gMusicSong;
extern u8 gTouchInput[];
extern int gArrangementSelectedSlot; /* selected slot */
void MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, unsigned short, int),
    SetEntryAnimation(MusicWidget *, int, int), SetControlVisibility(MusicWidget *, int),
    SetControlPositionAndRefresh(MusicWidget *, short, short);
short GetArrangementBarY(ArrangementScene *, int), GetAbsoluteX(MusicWidget *),
    GetAbsoluteY(MusicWidget *);
unsigned short *GetTouchPosition(u8 *);
}

/* widgets[ARRANGE_SLOT_WIDGETS + slot].priority, written as byte
 * arithmetic from the scene: the member form folds the 25 into the offset
 * and compiles differently. */
#define BAR_PRIORITY(scene, slot) \
  ((u8 *)(scene) + ((slot) + ARRANGE_SLOT_WIDGETS) * (int)sizeof(MusicWidget))[0xE66C + 0xDE]
/* Bits 10-11 of the halfword at widget +0x164, cleared on the dragged bar
 * together with its priority. */
#define TILE_PRIORITY_BITS 0xC00

#define BAR(i) (&scene->widgets[(i) + ARRANGE_SLOT_WIDGETS]) /* bar of slot i */
#define DROP_MARKER (&scene->widgets[ARRANGE_DROP_MARKER])

/* Moves the bar of the selected slot (gArrangementSelectedSlot) with the touch,
 * less the grab offset, and finds the drop slot: a slot whose bar
 * position (x from the layout table, y from GetArrangementBarY, which
 * returns the bar's y) is within 10 px, else the position after slot
 * pattern_slots / 2 - 1 or after the last slot. The drop marker moves
 * there (sliding while bit 3 of its flags is set) and is shown. With no
 * slot found but the touch inside 4 < x < 252, 16 < y < 152, the previous
 * drop slot and marker position are kept; otherwise dropSlot becomes -1
 * and the marker is hidden. Sets the priority of the dragged bar to 0 and
 * of the other bars and the slot cells to 3, and stores the position in
 * dragX/dragY. */
extern "C" void DragArrangementPattern_021f0e64(ArrangementScene *scene) {
  int out;
  int x = GetTouchPosition(gTouchInput)[0] - scene->grabX, y = GetTouchPosition(gTouchInput)[1] - scene->grabY;
  MoveWidgetToAbsolutePositionAlt(BAR(gArrangementSelectedSlot), x, y, 0, 4);
  int found = 0, move = 1;
  int cx = GetAbsoluteX(DROP_MARKER);
  int cy = GetAbsoluteY(DROP_MARKER);
  int xx;
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    xx = gArrangementLayout[ARRANGE_SLOT_WIDGETS + i].x - 10;
    int yy = GetArrangementBarY(scene, i);
    SetEntryAnimation(&scene->widgets[i], 0, 0);
    if (x >= xx - 10 && x <= xx + 10 && y >= yy - 10 && y <= yy + 10) {
      cx = xx;
      cy = yy;
      scene->dropSlot = i;
      found = 1;
    }
  }
  if (!found) {
    out = 0;
    int n = ((unsigned)(u8)gMusicSong->pattern_slots >> 1);
    int xx = gArrangementLayoutX[(n + ARRANGE_SLOT_WIDGETS - 1) * ARRANGE_LAYOUT_SHORTS] + 10;
    int yy = GetArrangementBarY(scene, n - 1);
    if (x < xx - 10)
      out = 1;
    if (x > xx + 10)
      out = 1;
    if (y < yy - 10)
      out = 1;
    if (y > yy + 10)
      out = 1;
    if (!out) {
      cx = xx;
      cy = yy;
      found = 1;
      scene->dropSlot = ((unsigned)(u8)gMusicSong->pattern_slots >> 1);
    } else {
      out = 0;
      int n = (u8)gMusicSong->pattern_slots;
      int xx = gArrangementLayoutX[(n + ARRANGE_SLOT_WIDGETS - 1) * ARRANGE_LAYOUT_SHORTS] + 10;
      int yy = GetArrangementBarY(scene, n - 1);
      if (x < xx - 10)
        out = 1;
      if (x > xx + 10)
        out = 1;
      if (y < yy - 10)
        out = 1;
      if (y > yy + 10)
        out = 1;
      if (!out) {
        cx = xx;
        cy = yy;
        found = 1;
        scene->dropSlot = (u8)gMusicSong->pattern_slots;
      }
    }
  }
  if (x > 4 && x < 252 && y > 16 && y < 152) {
    if (!found)
      move = 0;
    found = 1;
  }
  if (!found)
    scene->dropSlot = -1;
  if (scene->dropSlot != -1) {
    if (move) {
      struct MarkerFlags {
        u8 low : 3;
        u8 slide : 1; /* bit 3 */
      };
      if (((MarkerFlags *)&DROP_MARKER->flags)->slide)
        MoveWidgetToAbsolutePositionAlt(DROP_MARKER, cx, cy, 8, 4);
      else
        SetControlPositionAndRefresh(DROP_MARKER, cx, cy);
    }
    SetControlVisibility(DROP_MARKER, 1);
  } else
    SetControlVisibility(DROP_MARKER, 0);
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    if (i == gArrangementSelectedSlot) {
      MusicWidget *w = BAR(i);
      *(unsigned short *)((u8 *)w + 0x164) &= ~TILE_PRIORITY_BITS;
      w->priority = 0;
    } else
      BAR_PRIORITY(scene, i) = 3;
    scene->widgets[i].priority = 3;
  }
  scene->widgetsC1FC[2].priority = 2;
  scene->widgets[ARRANGE_DROP_MARKER].priority = 1;
  scene->dragX = x;
  scene->dragY = y;
}
