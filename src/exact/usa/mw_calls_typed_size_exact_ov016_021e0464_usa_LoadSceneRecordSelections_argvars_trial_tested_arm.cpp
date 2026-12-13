/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadShipSettings ov016_021e0464_usa_LoadSceneRecordSelections_v0
#define gSaveManagerHigh target_021cad24
#define gSaveBrand target_021a2d4c
#define MakeShipCode target_021e05c4
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* data_021a2d4c and data_021a2d5f: SaveRecord 0x0028 and 0x003B in
 * gSaveManager, the brand name and the player's name. */
extern "C" {
extern u8 gSaveManagerHigh[], target_021a2d5f[], gSaveBrand[];
extern int gShipKind;
void MakeShipCode(ShipScreen *, char *, const u8 *);
}
#pragma always_inline on
/* Copies a SHIP_NAME_BYTES name when both pointers are set. */
static inline void CopyName(char *out, const u8 *name) {
  if (((int)name | 0) && out)
    for (int i = 0; i < SHIP_NAME_BYTES; i++)
      *out++ = *name++;
}

/* Takes the creation being written (SaveManager.writeRecord, at
 * gSaveManagerHigh + 0xB2C), writes the player's name and brand into it,
 * makes its code from the brand, and loads the package settings from its
 * header, each kept in 0-7 (comics have shape 0). */
extern "C" void LoadShipSettings(ShipScreen *ship) {
  ship->creation = *(ShipHeader **)(gSaveManagerHigh + 0xb2c);
  if (ship->creation) {
    {
      ShipHeader *header = ship->creation;
      header->author[SHIP_NAME_BYTES - 1] = 0;
      CopyName(header->author, target_021a2d5f);
    }
    {
      ShipHeader *header = ship->creation;
      header->brand[SHIP_NAME_BYTES - 1] = 0;
      CopyName(header->brand, gSaveBrand);
    }
    {
      char *code = ship->creation->code;
      MakeShipCode(ship, code, gSaveBrand);
    }
    ship->color = ship->creation->color;
    ship->shape = ship->creation->shape;
    ship->logoColor = ship->creation->logoColor;
    ship->logoStyle = ship->creation->logoStyle;
    ship->lock = ship->creation->lock;
  }
  ship->color %= SHIP_COLORS;
  ship->logoColor %= SHIP_COLORS;
  ship->logoStyle %= SHIP_LOGO_STYLES;
  if (gShipKind == SHIP_KIND_COMIC)
    ship->shape = 0;
  ship->shape %= 8;
}
