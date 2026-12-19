/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCaseTilemap main_02040c48_usa_ghidra
#define SetRomDirectory target_0200136c
#define gCaseTilemapFiles target_020b80c4
#define str_Menu_Shop_020c20f0 target_020c20f0
#define ReleaseTilemapCells target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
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
