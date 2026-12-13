/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawLobbyDoors ov004_021e42a4_usa_DrawMenuStorageOptions
#define CopyTilemapRectangle target_0200906c
#define StartSpriteSwing target_021ded94
#define gSaveManager target_021a2d24
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveManager[];
void CopyTilemapRectangle(BgLayer *, int, int, int, int, CompanyTilemap *, int, int),
    StartSpriteSwing(CompanySwingSprite *, int, int);
}

/* SaveRecord.progressFlags[7]: the dojo door exists (Entrance1). */
#define SAVE_ENTRANCE_FLAG 0x2b23
/* The doors on main BG3, in tiles: the class and job doors are 9 x 10 at
 * (5, 6) and (18, 6), the dojo door 8 x 4 at (12, 18). The source
 * tilemaps hold each door twice side by side (x 0 and 9; the dojo door
 * at x 0 and 8, y 10). */
#define DOOR_W 9
#define DOOR_H 10
#define DOJO_W 8
#define DOJO_H 4
#define SWING_LENGTH 4
#define SWING_DECAY 8

/* Draws the lobby doors with `selected` (enum CompanyDoor) picked: the
 * door tilemaps come from lobbyTilemaps[4] when the dojo is open (save
 * progressFlags[7]) and [3] otherwise; the picked class or job door's
 * sign (zoomSprites) starts swinging. */
extern "C" void DrawLobbyDoors(CompanyScene *s, int selected) {
  BgLayer *banks = gBgLayers;
  u8 *save = gSaveManager;
  switch (selected) {
  case COMPANY_DOOR_CLASS:
    if (save[SAVE_ENTRANCE_FLAG]) {
      CopyTilemapRectangle(&banks[3], 5, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 9, 0);
      CopyTilemapRectangle(&banks[3], 18, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 0, 0);
      CopyTilemapRectangle(&banks[3], 12, 18, DOJO_W, DOJO_H, &s->lobbyTilemaps[4], 0, 10);
    } else {
      CopyTilemapRectangle(&banks[3], 5, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[3], 9, 0);
      CopyTilemapRectangle(&banks[3], 18, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[3], 0, 0);
    }
    StartSpriteSwing(&s->zoomSprites[0], SWING_LENGTH, SWING_DECAY);
    break;
  case COMPANY_DOOR_JOBS:
    if (save[SAVE_ENTRANCE_FLAG]) {
      CopyTilemapRectangle(&banks[3], 5, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 0, 0);
      CopyTilemapRectangle(&banks[3], 18, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 9, 0);
      CopyTilemapRectangle(&banks[3], 12, 18, DOJO_W, DOJO_H, &s->lobbyTilemaps[4], 0, 10);
    } else {
      CopyTilemapRectangle(&banks[3], 5, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[3], 0, 0);
      CopyTilemapRectangle(&banks[3], 18, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[3], 9, 0);
    }
    StartSpriteSwing(&s->zoomSprites[1], SWING_LENGTH, SWING_DECAY);
    break;
  case COMPANY_DOOR_DOJO:
    CopyTilemapRectangle(&banks[3], 5, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 0, 0);
    CopyTilemapRectangle(&banks[3], 18, 6, DOOR_W, DOOR_H, &s->lobbyTilemaps[4], 0, 0);
    CopyTilemapRectangle(&banks[3], 12, 18, DOJO_W, DOJO_H, &s->lobbyTilemaps[4], 8, 10);
    break;
  }
}
