#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The package tilemap file of each kind (CreationCase.tilemap). */
extern int gCaseTilemapFiles[];
/* The case's resource group (SetRomDirectory). */
extern u8 str_Menu_Shop_020c20f0[];
extern void SetRomDirectory();
extern void ReleaseTilemapCells();
extern void LoadScreenTilemap();

/* Loads the package tilemap of the case's kind, replacing the one loaded. */
void LoadCaseTilemap(CreationCase *box)

{
  SetRomDirectory((u8 *)((u32)str_Menu_Shop_020c20f0));
  ReleaseTilemapCells(&box->tilemap);
  LoadScreenTilemap(&box->tilemap,gCaseTilemapFiles[box->kind],0,0);
  return;
}
