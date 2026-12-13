/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStaffBoard ov011_021e2b54_usa_UpdateScrollingBackground
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define SetControlVisibility target_0200ea20
#define CopyTilemapRectangle target_0200906c
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/staff_roll.h"
typedef unsigned u32;
extern "C" {
void LoadTileResourceAt(...), CopyTilemapRectangle(...), SetControlVisibility(...);
extern MenuLayout gStaffBoardObjectLayout[8];
}

/* An int of gScreens[screen] at a byte offset that ScreenSettings does
 * not name (STAFF_SCREEN_*). */
#define SCREEN_INT(screen, offset) \
  (*(int *)((unsigned char *)&gScreens[screen] + (offset)))
#define BLEND_ON(screen) SCREEN_INT(screen, STAFF_SCREEN_BLEND_ON)
#define BLEND_FIRST(screen) SCREEN_INT(screen, STAFF_SCREEN_BLEND_FIRST)
#define BLEND_SECOND(screen) SCREEN_INT(screen, STAFF_SCREEN_BLEND_SECOND)
#define BLEND_FIRST_WEIGHT(screen) SCREEN_INT(screen, STAFF_SCREEN_BLEND_FIRST_WEIGHT)
#define BLEND_SECOND_WEIGHT(screen) SCREEN_INT(screen, STAFF_SCREEN_BLEND_SECOND_WEIGHT)

/* Blend layers, probably BLDCNT bits: 1 BG0, 2 BG1, 4 BG2, 0x10 OBJ. */
#define BLEND_BG0 0x01
#define BLEND_BG1 0x02
#define BLEND_BG2 0x04
#define BLEND_BG0_OBJ 0x11
#define BLEND_BG2_OBJ 0x14
/* The weights run 0-16. */
#define BLEND_FULL 16
/* The scroll: StaffRoll.speed times 0x1111 / 0x1000 pixels a frame. */
#define SCROLL_STEP 0x1111
/* A board object counts as on screen between these y. */
#define OBJECT_TOP (-32)
#define OBJECT_BOTTOM 224

/* Runs the board behind the staff roll each frame:
 * - scrolls BG0 and BG2 of both screens (the sub screen 192 pixels
 *   above) and the eight board objects with it, wrapping at 512;
 * - takes the next allowed reveal step (revealIndex < revealLimit) if it
 *   shows a pair of board objects, once both are off screen;
 * - while a colour change is pending (color != nextColor): first takes a
 *   pending reveal step that lights up an area in all three colours'
 *   tilemaps and loads the next colour into the back layer, then
 *   crossfades the two layers over 64 frames; at the end the layers swap
 *   roles (frontLayer) and the colour after it goes into the new back
 *   layer;
 * - otherwise blends main BG1 (StaffTitle.NSCR, later the copyright
 *   notices) over the board by the sequence step: in and out during the
 *   intro, in after the last section, out while sub BG3 scrolls, in for
 *   the last line. */
extern "C" void UpdateStaffBoard(StaffRoll *scene) {
  scene->scroll += (int)(((long long)scene->speed * SCROLL_STEP + 2048) >> 12);
  if (scene->scroll > STAFF_FX(STAFF_BOARD_HEIGHT))
    scene->scroll -= STAFF_FX(STAFF_BOARD_HEIGHT);
  {
    int y = 0 - (scene->scroll >> 12);
    gScreens[SCREEN_MAIN].bgScroll[0][1] = y;
    int subY = -192 - (scene->scroll >> 12);
    gScreens[SCREEN_SUB].bgScroll[0][1] = subY;
    gScreens[SCREEN_MAIN].bgScroll[2][1] = y;
    gScreens[SCREEN_SUB].bgScroll[2][1] = subY;
  }
  {
    int i = 0;
    MenuLayout *layout = gStaffBoardObjectLayout;
    do {
      int y = layout[i].y;
      y += scene->scroll >> 12;
      if (y > 256)
        y -= STAFF_BOARD_HEIGHT;
      scene->boardObjects[i].y = y;
      i++;
    } while (i < 8);
  }
  {
    int index = scene->revealIndex;
    if (scene->revealLimit > index && gStaffReveals[index].kind != STAFF_REVEAL_AREA) {
      int offScreen;
      int object = gStaffReveals[index].arg;
      short y0 = scene->boardObjects[object].y;
      short y1 = scene->boardObjects[object + 4].y;
      offScreen = 1;
      if (y0 > OBJECT_TOP && y0 < OBJECT_BOTTOM)
        offScreen = 0;
      if (y1 > OBJECT_TOP && y1 < OBJECT_BOTTOM)
        offScreen = 0;
      if (offScreen) {
        SetControlVisibility(&scene->boardObjects[object], 1);
        SetControlVisibility(&scene->boardObjects[object + 4], 1);
        scene->revealIndex++;
      }
    }
  }
  if (scene->color != scene->nextColor) {
    int index = scene->revealIndex;
    if (scene->revealLimit > index && gStaffReveals[index].kind == STAFF_REVEAL_AREA) {
      int area = gStaffReveals[index].arg;
      int x = gStaffRevealAreas[area].x;
      int y = gStaffRevealAreas[area].y;
      u32 width = gStaffRevealAreas[area].width;
      u32 height = gStaffRevealAreas[area].height;
      int color = 0;
      do {
        CopyTilemapRectangle(scene->boardOff[color], x, y, width, height, scene->boardOn[color], x, y);
        color++;
      } while (color < STAFF_COLORS);
      if (scene->frontLayer == 0) {
        LoadTileResourceAt(&gMainBg2, 0, scene->boardOff[scene->nextColor]);
        LoadTileResourceAt(&gSubBg2, 0, scene->boardOff[scene->nextColor]);
      } else {
        LoadTileResourceAt(gBgLayers, 0, scene->boardOff[scene->nextColor]);
        LoadTileResourceAt(&gSubBg0, 0, scene->boardOff[scene->nextColor]);
      }
      scene->revealIndex++;
    }
    gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ | SCREEN_LAYER_BG2 | SCREEN_LAYER_BG0;
    gScreens[SCREEN_SUB].layers = 0x1F;
    int weight = ++scene->colorFade / 4;
    if (scene->frontLayer == 0) {
      BLEND_FIRST(SCREEN_MAIN) = BLEND_BG0;
      BLEND_SECOND(SCREEN_MAIN) = BLEND_BG2;
      BLEND_FIRST(SCREEN_SUB) = BLEND_BG0;
      BLEND_SECOND(SCREEN_SUB) = BLEND_BG2;
    } else {
      BLEND_FIRST(SCREEN_MAIN) = BLEND_BG2;
      BLEND_SECOND(SCREEN_MAIN) = BLEND_BG0;
      BLEND_FIRST(SCREEN_SUB) = BLEND_BG2;
      BLEND_SECOND(SCREEN_SUB) = BLEND_BG0;
    }
    int front = BLEND_FULL - weight;
    BLEND_FIRST_WEIGHT(SCREEN_MAIN) = front;
    BLEND_SECOND_WEIGHT(SCREEN_MAIN) = weight;
    BLEND_ON(SCREEN_MAIN) = 1;
    BLEND_FIRST_WEIGHT(SCREEN_SUB) = front;
    BLEND_SECOND_WEIGHT(SCREEN_SUB) = weight;
    BLEND_ON(SCREEN_SUB) = 1;
    if (weight >= BLEND_FULL) {
      int next = scene->nextColor;
      scene->color = next;
      next++;
      if (next >= STAFF_COLORS)
        next = 0;
      if (scene->frontLayer == 0) {
        scene->frontLayer = 1;
        LoadTileResourceAt(gBgLayers, 0, scene->boardOff[next]);
        LoadTileResourceAt(&gSubBg0, 0, scene->boardOff[next]);
        SCREEN_INT(SCREEN_MAIN, STAFF_SCREEN_BG2_PRIORITY) = 3;
        SCREEN_INT(SCREEN_MAIN, STAFF_SCREEN_BG0_PRIORITY) = 2;
        SCREEN_INT(SCREEN_SUB, STAFF_SCREEN_BG2_PRIORITY) = 3;
        SCREEN_INT(SCREEN_SUB, STAFF_SCREEN_BG0_PRIORITY) = 2;
        gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ | SCREEN_LAYER_BG2;
        gScreens[SCREEN_SUB].layers = 0x1E;
        return;
      }
      scene->frontLayer = 0;
      LoadTileResourceAt(&gMainBg2, 0, scene->boardOff[next]);
      LoadTileResourceAt(&gSubBg2, 0, scene->boardOff[next]);
      SCREEN_INT(SCREEN_MAIN, STAFF_SCREEN_BG2_PRIORITY) = 2;
      SCREEN_INT(SCREEN_MAIN, STAFF_SCREEN_BG0_PRIORITY) = 3;
      SCREEN_INT(SCREEN_SUB, STAFF_SCREEN_BG2_PRIORITY) = 2;
      SCREEN_INT(SCREEN_SUB, STAFF_SCREEN_BG0_PRIORITY) = 3;
      gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ | SCREEN_LAYER_BG0;
      gScreens[SCREEN_SUB].layers = 0x1B;
    }
  } else {
    u32 step = scene->sequence.step;
    int frames = scene->sequence.time >> 12;
    int weight;
    switch (step) {
    default:
      break;
    case STAFF_ROLL_INTRO:
      if (scene->frontLayer == 0) {
        BLEND_FIRST(SCREEN_MAIN) = BLEND_BG1;
        BLEND_SECOND(SCREEN_MAIN) = BLEND_BG0_OBJ;
        gScreens[SCREEN_MAIN].layers = 0x13;
      } else {
        BLEND_FIRST(SCREEN_MAIN) = BLEND_BG1;
        BLEND_SECOND(SCREEN_MAIN) = BLEND_BG2_OBJ;
        gScreens[SCREEN_MAIN].layers = 0x16;
      }
      if (frames < 60)
        weight = 0;
      else if (frames < 124)
        weight = (frames - 60) / 4;
      else if (frames < 416)
        weight = BLEND_FULL;
      else
        weight = (480 - frames) / 4;
      if (weight > BLEND_FULL)
        weight = BLEND_FULL;
      if (weight < 0)
        weight = 0;
      BLEND_FIRST_WEIGHT(SCREEN_MAIN) = weight;
      BLEND_SECOND_WEIGHT(SCREEN_MAIN) = BLEND_FULL - weight;
      BLEND_ON(SCREEN_MAIN) = 1;
      break;
    case STAFF_ROLL_THANKS:
      if (scene->frontLayer == 0) {
        BLEND_FIRST(SCREEN_MAIN) = BLEND_BG1;
        BLEND_SECOND(SCREEN_MAIN) = BLEND_BG0_OBJ;
        gScreens[SCREEN_MAIN].layers = 0x13;
      } else {
        BLEND_FIRST(SCREEN_MAIN) = BLEND_BG1;
        BLEND_SECOND(SCREEN_MAIN) = BLEND_BG2_OBJ;
        gScreens[SCREEN_MAIN].layers = 0x16;
      }
      weight = frames / 4;
      if (weight > BLEND_FULL)
        weight = BLEND_FULL;
      BLEND_FIRST_WEIGHT(SCREEN_MAIN) = weight;
      BLEND_SECOND_WEIGHT(SCREEN_MAIN) = BLEND_FULL - weight;
      BLEND_ON(SCREEN_MAIN) = 1;
      break;
    case STAFF_ROLL_EARTH:
      if (frames < 176)
        weight = BLEND_FULL;
      else
        weight = (240 - frames) / 4;
      if (weight > BLEND_FULL)
        weight = BLEND_FULL;
      if (weight < 0)
        weight = 0;
      BLEND_FIRST_WEIGHT(SCREEN_MAIN) = weight;
      BLEND_SECOND_WEIGHT(SCREEN_MAIN) = BLEND_FULL - weight;
      BLEND_ON(SCREEN_MAIN) = 1;
      break;
    case STAFF_ROLL_KEEP_PLAYING:
      weight = frames / 4;
      if (weight > BLEND_FULL)
        weight = BLEND_FULL;
      BLEND_FIRST_WEIGHT(SCREEN_MAIN) = weight;
      BLEND_SECOND_WEIGHT(SCREEN_MAIN) = BLEND_FULL - weight;
      BLEND_ON(SCREEN_MAIN) = 1;
      break;
    }
  }
}
