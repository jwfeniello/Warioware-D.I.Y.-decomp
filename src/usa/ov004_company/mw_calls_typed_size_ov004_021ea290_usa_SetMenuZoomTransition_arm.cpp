/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLobbyZoom ov004_021ea290_usa_SetMenuZoomTransition
#define FX_Inv target_0208f6e8
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyDoor;
/* A 20.12 fixed-point operation (main 0208f764), probably the reciprocal:
 * the zoomed-out scale is computed from 7.0. */
int FX_Inv(int);
}

/* Words of gScreens[0] (int-sized) the zoom sets: a 2 x 2 scale matrix
 * (37 and 40 the diagonal) and the centre (41, 42), as in
 * UpdateMenuZoomTransition. */
#define SCALE_A 37
#define SCALE_D 40
#define CENTRE_X 41
#define CENTRE_Y 42
#define FX_ONE 4096                /* 1.0 in 20.12 */
#define FX_SEVEN 0x7000
#define ZOOM_SCALE_FRAMES 16
/* enum: CompanyScene.zoomDirection. */
#define ZOOM_NONE 0
#define ZOOM_IN 1
#define ZOOM_OUT 2

/* Starts the lobby's zoom (`direction` ZOOM_IN or ZOOM_OUT, over `frames`
 * frames) for the selected door: sets the main screen's starting centre
 * and scale (ZOOM_IN: the screen centre at scale 1.0; ZOOM_OUT: the door
 * at the scale computed from 7.0, probably magnified) and the per-frame
 * steps UpdateMenuZoomTransition applies (zoomStepX/Y to the centre over
 * `frames`, zoomStepScale over 16 frames). */
extern "C" void StartLobbyZoom(CompanyScene *s, int direction,
                                                         short frames) {
  int *screen = (int *)gScreens;
  s->zoomDirection = direction;
  s->zoomFrames = frames;
  switch (gCompanyDoor) {
  case COMPANY_DOOR_CLASS:
    if (direction == ZOOM_IN) {
      screen[CENTRE_X] = 128;
      screen[CENTRE_Y] = 96;
    } else if (direction == ZOOM_OUT) {
      screen[CENTRE_X] = 60;
      screen[CENTRE_Y] = 104;
    }
    s->zoomStepX = 68 / frames;
    s->zoomStepY = -8 / frames;
    break;
  case COMPANY_DOOR_JOBS:
    if (direction == ZOOM_IN) {
      screen[CENTRE_X] = 128;
      screen[CENTRE_Y] = 96;
    } else if (direction == ZOOM_OUT) {
      screen[CENTRE_X] = 204;
      screen[CENTRE_Y] = 104;
    }
    s->zoomStepX = -76 / frames;
    s->zoomStepY = -8 / frames;
    break;
  case COMPANY_DOOR_DOJO:
    if (direction == ZOOM_IN) {
      screen[CENTRE_X] = 128;
      screen[CENTRE_Y] = 96;
    } else if (direction == ZOOM_OUT) {
      screen[CENTRE_X] = 128;
      screen[CENTRE_Y] = 190;
    }
    s->zoomStepX = 0;
    s->zoomStepY = -94 / frames;
    break;
  }
  switch (direction) {
  case ZOOM_NONE:
    break;
  case ZOOM_IN:
    screen[SCALE_A] = FX_ONE;
    screen[SCALE_D] = FX_ONE;
    break;
  case ZOOM_OUT:
    screen[SCALE_A] = FX_Inv(FX_SEVEN);
    screen[SCALE_D] = FX_Inv(FX_SEVEN);
    break;
  }
  s->zoomStepScale = (FX_ONE - FX_Inv(FX_SEVEN)) / ZOOM_SCALE_FRAMES;
}
