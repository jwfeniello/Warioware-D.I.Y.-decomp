/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateLobbyZoom ov004_021e45d8_usa_UpdateMenuZoomTransition
#define SetControlVisibility target_0200ea20
#define FX_Inv target_0208f6e8
#define StartLobbyZoom target_021ea290
#define gScreens target_020c94f4
#define gSaveRecord2000 target_021a4d24
#define gSaveManager target_021a2d24
#define SetWidgetListVisibility target_020116a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveRecord2000[];       /* gSaveManager + 0x2000 */
void SetWidgetListVisibility(SceneList *, int), SetControlVisibility(void *, int);
int FX_Inv(int);
void StartLobbyZoom(CompanyScene *, int, short);
}

/* Words of the main screen's settings (gScreens[0] as words) that the
 * zoom changes: 37 and 40 the scale on both axes (20.12, a 2 x 2 matrix
 * with 38 and 39), 41 and 42 the centre (128, 96 at rest). */
#define SCALE_A 37
#define MATRIX_B 38
#define MATRIX_C 39
#define SCALE_D 40
#define CENTER_X 41
#define CENTER_Y 42
#define SCREEN_CENTER_X 128
#define SCREEN_CENTER_Y 96
#define SCALE_ONE 0x1000
/* SaveRecord.progressFlags[7] through gSaveManager + 0x2000. */
#define SAVE_ENTRANCE_FLAG_2000 0xb23

/* Per-frame zoom of the main screen. While zoomFrames is positive the
 * scale and centre move by the zoom steps (in for direction 1, out for
 * 2). When they run out, a zoom in ends at the scale
 * FX_Inv(0x7000) gives, a zoom out at scale 1.0 and
 * the screen centre, showing the zoom list and the lobby cursor (and the
 * extra lobby sprite when the dojo is open); then the zoom is stopped
 * (StartLobbyZoom(scene, 0, 0)). */
extern "C" void UpdateLobbyZoom(CompanyScene *s) {
  if (s->zoomFrames > 0) {
    int *display = (int *)gScreens;
    switch (s->zoomDirection) {
    case 1:
      display[SCALE_A] -= s->zoomStepScale;
      display[SCALE_D] -= s->zoomStepScale;
      display[CENTER_X] -= s->zoomStepX;
      display[CENTER_Y] -= s->zoomStepY;
      break;
    case 2:
      display[SCALE_A] += s->zoomStepScale;
      display[SCALE_D] += s->zoomStepScale;
      display[CENTER_X] += s->zoomStepX;
      display[CENTER_Y] += s->zoomStepY;
      break;
    }
    --s->zoomFrames;
    return;
  }
  if (!s->zoomDirection)
    return;
  int *display = (int *)gScreens;
  int scale = 0;
  switch (s->zoomDirection) {
  case 1:
    scale = FX_Inv(0x7000);
    break;
  case 2:
    display[CENTER_X] = SCREEN_CENTER_X;
    display[CENTER_Y] = SCREEN_CENTER_Y;
    scale = SCALE_ONE;
    SetWidgetListVisibility(&s->lists[COMPANY_GROUP_ZOOM], 1);
    SetControlVisibility(&s->lobbySprites[COMPANY_LOBBY_CURSOR], 1);
    if (gSaveRecord2000[SAVE_ENTRANCE_FLAG_2000])
      SetControlVisibility(&s->lobbySprites[COMPANY_LOBBY_EXTRA], 1);
    break;
  }
  display[SCALE_A] = scale;
  display[MATRIX_B] = 0;
  display[MATRIX_C] = 0;
  display[SCALE_D] = scale;
  StartLobbyZoom(s, 0, 0);
}
