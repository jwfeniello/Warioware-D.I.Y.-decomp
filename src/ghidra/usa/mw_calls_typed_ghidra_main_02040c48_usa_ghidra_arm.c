/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCaseTilemap main_02040c48_usa_ghidra
#define LoadTwoResources target_0200136c
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The package tilemap file of each kind (CreationCase.tilemap). */
extern int target_020b80c4[];
/* The case's resource group (LoadTwoResources). */
extern u8 target_020c20f0[];
extern void LoadTwoResources();
extern void ReleaseTileBuffer();
extern void LoadScreenTilemap();

/* Loads the package tilemap of the case's kind, replacing the one loaded. */
void LoadCaseTilemap(CreationCase *box)

{
  LoadTwoResources((u8 *)((u32)target_020c20f0));
  ReleaseTileBuffer(&box->tilemap);
  LoadScreenTilemap(&box->tilemap,target_020b80c4[box->kind],0,0);
  return;
}
